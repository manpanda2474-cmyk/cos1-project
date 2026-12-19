#include "RenderServer.h"
#include "PopupManager.h"
#include "TestRunner.h"
#include <cmath>
#include <iomanip>
#include <sstream>

//helped by gemini 4 neon
// TODO: support tying beyond test set, optionally. this should be
// managed by our test handler, but we should have the option in case
// we want a zen mode
// currently, we use testWords as our limit for calculating line breaks & whatnot
// will have to replace with another system that changes depending on word counts.
// maybe: extract this out into an API? maybe not, the server should take whatever is thrown at it.
namespace {
	constexpr int kMaxPreferredLineWidth = 36;
	constexpr int kHorizontalPadding = 8;
}

RenderServer::RenderServer(
	HANDLE hOut,
	const TestRunner* testRunner,
	const AppSettings* settings,
	const PopupManager* popupManager)
	: m_hOut(hOut),
	m_pTestRunner(testRunner),
	m_pSettings(settings),
	m_pPopupManager(popupManager) {
	m_shownBufferLines.resize(3);

	if (m_hOut != nullptr && m_hOut != INVALID_HANDLE_VALUE) {
		CONSOLE_SCREEN_BUFFER_INFO csbi{};
		if (GetConsoleScreenBufferInfo(m_hOut, &csbi)) {
			const int cols = csbi.srWindow.Right - csbi.srWindow.Left + 1;
			const int rows = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
			if (cols > 0 && rows > 0) {
				m_cols = cols;
				m_rows = rows;
			}
		}
	}

	updateMaxLineWidth();
}

void RenderServer::updateMaxLineWidth() {
	const int usable = std::max(1, m_cols - kHorizontalPadding);
	const int preferred = m_pSettings ? std::max(10, m_pSettings->maxPreferredLineWidth) : kMaxPreferredLineWidth;
	m_maxLineWidth = static_cast<size_t>(std::min(usable, preferred));
}

size_t RenderServer::totalWordCount() const {
	if (!m_pTestRunner) {
		return 0;
	}
	return std::max(m_pTestRunner->m_testWords.size(), m_pTestRunner->m_typedWords.size());
}

void RenderServer::resizeScreen(int rows, int columns) {
	m_rows = std::max(1, rows);
	m_cols = std::max(1, columns);
	updateMaxLineWidth();
	m_lineBreakIndexes.clear();
	m_lastFrame.clear();
	m_wasLastFrameEnd = false;
	m_needsFullClear = true;
}

size_t RenderServer::wordDisplayWidth(size_t wordIndex) const {
	const auto& testWords = m_pTestRunner->m_testWords;
	const auto& typedWords = m_pTestRunner->m_typedWords;

	const size_t targetLen = (wordIndex < testWords.size()) ? testWords[wordIndex].size() : 0;
	const size_t typedLen = (wordIndex < typedWords.size()) ? typedWords[wordIndex].size() : 0;

	return std::max(targetLen, typedLen);
}

bool RenderServer::computeNextLineBreak() {
	const size_t wordCount = totalWordCount();

	if (!m_pTestRunner || wordCount == 0) {
		return false;
	}

	if (m_lineBreakIndexes.empty()) {
		m_lineBreakIndexes.push_back(0);
	}

	const size_t lineStart = m_lineBreakIndexes.back();
	if (lineStart >= wordCount) {
		return false;
	}

	size_t lineWidth = wordDisplayWidth(lineStart);
	for (size_t w = lineStart + 1; w < wordCount; ++w) {
		const size_t candidateWidth = lineWidth + 1 + wordDisplayWidth(w); // 1 space + word
		if (candidateWidth > m_maxLineWidth) {
			m_lineBreakIndexes.push_back(w);
			return true;
		}
		lineWidth = candidateWidth;
	}

	return false;
}

void RenderServer::ensureLineBreaks(size_t currWord, size_t& currLineIndex) {
	currLineIndex = 0;
	const size_t wordCount = totalWordCount();

	if (wordCount == 0) {
		m_lineBreakIndexes.clear();
		return;
	}

	if (!m_lineBreakIndexes.empty() && m_lineBreakIndexes.back() >= wordCount) {
		m_lineBreakIndexes.pop_back();
	}
	if (m_lineBreakIndexes.empty()) {
		m_lineBreakIndexes.push_back(0);
	} else {
		// Recompute breaks from the line before currWord so extra typed characters
		// (or backspaced extra characters) can shift words forward or pull them back
		auto oldIt = std::upper_bound(m_lineBreakIndexes.begin(), m_lineBreakIndexes.end(), currWord);
		const size_t oldCurrLine = (oldIt == m_lineBreakIndexes.begin())
			? 0
			: static_cast<size_t>(std::distance(m_lineBreakIndexes.begin(), oldIt) - 1);
		const size_t recalcStartLine = (oldCurrLine > 0) ? (oldCurrLine - 1) : 0;
		m_lineBreakIndexes.resize(recalcStartLine + 1);
	}

	// Ensure line breaks are computed past currWord before searching for currLineIndex
	while (m_lineBreakIndexes.back() <= currWord) {
		if (!computeNextLineBreak()) {
			break;
		}
	}

	// Find the largest line index whose starting word index is <= currWord
	auto it = std::upper_bound(m_lineBreakIndexes.begin(), m_lineBreakIndexes.end(), currWord);
	currLineIndex = (it == m_lineBreakIndexes.begin())
		? 0
		: static_cast<size_t>(std::distance(m_lineBreakIndexes.begin(), it) - 1);

	// Ensure we know where the current line ends (currLineIndex + 1)
	// and where the next line ends (currLineIndex + 2), if those lines exist
	while (m_lineBreakIndexes.size() <= currLineIndex + 2) {
		if (!computeNextLineBreak()) {
			break;
		}
	}
}

std::vector<cell> RenderServer::buildLineCells(
	size_t startWord,
	size_t endWord,
	size_t currWord,
	size_t activeWord,
	int& cursorColOffset) const
{
	std::vector<cell> cells;
	if (!m_pTestRunner) {
		return cells;
	}
	const auto& testWords = m_pTestRunner->m_testWords;
	const auto& typedWords = m_pTestRunner->m_typedWords;

	endWord = std::min(endWord, totalWordCount());
	const std::string emptyStr;

	for (size_t i = startWord; i < endWord; ++i) {
		const std::string& typed = (i < typedWords.size()) ? typedWords[i] : emptyStr;
		const bool hasTarget = (i < testWords.size());

		if (hasTarget) {
			const std::string& target = testWords[i];
			const bool wordHasError = (i < activeWord) && (typed != target);
			const uint8_t underlineBit = wordHasError ? CELL_ERROR_UNDERLINE : 0;
			for (size_t j = 0; j < target.size(); ++j) {
				
				if (i == currWord && j == typed.size()) {
					cursorColOffset = static_cast<int>(cells.size());
				}

				if (j >= typed.size()) {
					cells.emplace_back(target[j], static_cast<uint8_t>(CELL_TEST | underlineBit));
					continue;
				}

				if (typed[j] == target[j]) {
					cells.emplace_back(target[j], static_cast<uint8_t>(CELL_REAL | underlineBit));
				}
				else {
					cells.emplace_back(target[j], static_cast<uint8_t>(CELL_WRONG | underlineBit));
				}
			}
		

			// Append any extra characters typed past the end of the target word
			for (size_t j = target.size(); j < typed.size(); ++j) {
				cells.emplace_back(typed[j], static_cast<uint8_t>(CELL_WRONG | underlineBit));
			}

			if (i == currWord && typed.size() >= target.size()) {
				cursorColOffset = static_cast<int>(cells.size());
			}
		}
		else {
			for (size_t j = 0; j < typed.size(); ++j) {
				cells.emplace_back(typed[j], static_cast<uint8_t>(CELL_REAL));
			}
			if (i == currWord) {
				cursorColOffset = static_cast<int>(cells.size());
			}
		}

		if (i + 1 < endWord) {
			cells.emplace_back(' ', CELL_SPACE);
		}
	}

	return cells;
}

Color3 RenderServer::colorForCell(uint8_t stateFlag) const {
	const ThemePalette defaultTheme = makeDefaultTheme();
	const ThemePalette& theme = m_pSettings ? m_pSettings->theme : defaultTheme;
	const uint8_t baseFlag = static_cast<uint8_t>(stateFlag & ~CELL_ERROR_UNDERLINE);
	switch (baseFlag) {
	case CELL_REAL:
		return theme.textCorrect; // color for characters that match the test
	case CELL_WRONG:
		return theme.textWrong;   // color for incorrect/mistyped chars
	case CELL_TEST:
	default:
		return theme.textPending; // color for pending characters
	}
}

void RenderServer::createTestFrame(std::string& frame) {
	m_shownBufferLines.assign(3, {});

	int cursorColOffset = 0;
	int unusedCursor = 0;

	const size_t wordCount = totalWordCount();

	if (m_pTestRunner && wordCount > 0) {
		const auto& testWords = m_pTestRunner->m_testWords;
		const auto& typedWords = m_pTestRunner->m_typedWords;

		// Current cursor word is typedWords.size() - 1 (clamped to valid testWords range)
		// This word determines the center line
		const size_t activeWord = typedWords.empty() ? 0 : (typedWords.size() - 1);
		size_t currWord = activeWord;
		if (currWord >= wordCount) {
			currWord = testWords.size() - 1;
		}

		size_t currLineIndex = 0;
		ensureLineBreaks(currWord, currLineIndex);

		auto lineEnd = [&](size_t lineIdx) -> size_t {
			if (lineIdx + 1 < m_lineBreakIndexes.size()) {
				return m_lineBreakIndexes[lineIdx + 1];
			}
			return wordCount;
			};

		// Top row: previous line (empty when on line 0)
		if (currLineIndex > 0) {
			m_shownBufferLines[0] = buildLineCells(
				m_lineBreakIndexes[currLineIndex - 1],
				lineEnd(currLineIndex - 1),
				currWord,
				activeWord,
				unusedCursor);
		}

		// Center row: current line
		m_shownBufferLines[1] = buildLineCells(
			m_lineBreakIndexes[currLineIndex],
			lineEnd(currLineIndex),
			currWord,
			activeWord,
			cursorColOffset);

			// Bottom row: next line (empty when on the last line)
			if (currLineIndex + 1 < m_lineBreakIndexes.size()) {
				m_shownBufferLines[2] = buildLineCells(
					m_lineBreakIndexes[currLineIndex + 1],
					lineEnd(currLineIndex + 1),
					currWord,
					activeWord,
					unusedCursor);
			}
	}
	else {
		m_lineBreakIndexes.clear();
	}

	const int centerRow = std::max(2, m_rows / 2);
	const int topRow = std::max(1, centerRow - 1);
	const int startCol = std::max(1, (m_cols - static_cast<int>(m_maxLineWidth)) / 2 + 1);
	const size_t maxColsForRow = (startCol <= m_cols) ? static_cast<size_t>(m_cols - startCol + 1) : 0;
	const Color3 errorUnderlineColor = colorForCell(CELL_WRONG);

	frame += SHOW_CURSOR(false);

	for (int r = 0; r < 3; ++r) {
		const int termRow = topRow + r;
		if (termRow > m_rows) {
			break;
		}

		frame += WRITE_HEAD_AT(termRow, 1);
		frame += ERASE_LINE();
		frame += WRITE_HEAD_AT(termRow, startCol);

		uint8_t activeBaseFlag = 0;
		bool activeUnderline = false;
		const auto& rowCells = m_shownBufferLines[r];
		const size_t count = std::min(rowCells.size(), maxColsForRow);

		for (size_t c = 0; c < count; ++c) {
			const cell& ch = rowCells[c];
			const uint8_t baseFlag = static_cast<uint8_t>(ch.m_stateFlag & ~CELL_ERROR_UNDERLINE);
			const bool underline = (ch.m_stateFlag & CELL_ERROR_UNDERLINE) != 0;

			if (baseFlag == CELL_SPACE) {
				if (activeBaseFlag != CELL_SPACE || activeUnderline) {
					frame += RESET_STYLE();
					activeBaseFlag = CELL_SPACE;
					activeUnderline = false;
				}
			}
			else {
				if (baseFlag != activeBaseFlag) {
					frame += SET_FG_RGB(colorForCell(baseFlag));
					activeBaseFlag = baseFlag;
				}
				if (underline != activeUnderline) {
					if (underline) {
						frame += SET_UNDERLINE(true);
						frame += SET_UNDERLINE_RGB(errorUnderlineColor);
					}
					else {
						frame += SET_UNDERLINE(false);
						frame += RESET_UNDERLINE_COLOR();
					}
					activeUnderline = underline;
				}
			}
			frame.push_back(ch.m_char);
		}

		frame += RESET_STYLE();
	}

	//above (mode)
	if (m_pSettings) {
		const TestType& tt = m_pSettings->testType;
		const int goal = m_pSettings->activeTestGoal();

		std::string line;
		switch (tt) {
		case(TestType::Timed):
			line.append("time");
			break;
		case(TestType::Words):
			line.append("words");
			break;
		case(TestType::Zen):
			line.append("zen");
			break;
		default:
			line.append("tui typing");
			break;
		}

		if (tt != TestType::Zen) {
			line.append(" " + std::to_string(goal));
		}
		frame += WRITE_HEAD_AT(topRow - 1, (m_cols - static_cast<int>(line.length())) / 2 + 1);
		frame += ERASE_LINE();
		frame += line;
	}

	//below (wpm and goal remaining)
	static int wpm = 0;
	static int goal = 0;
	if (m_pTestRunner != nullptr) {
		if (std::chrono::duration_cast<std::chrono::seconds>(Clock::now() - m_lastUpdate).count() >= 1) {
			m_lastUpdate = Clock::now();
			goal = m_pTestRunner->getGoalRemaining();
			wpm = m_pTestRunner->getCurrentWPM();
		}

		
		frame += WRITE_HEAD_AT(topRow + 4, startCol);
		frame += ERASE_LINE();
		frame += std::to_string(goal);
		if (m_pSettings && m_pSettings->liveWPM) {
			frame += " ";
			frame += std::to_string(wpm);
		}
	}

	const int cursorRow = std::min(m_rows, topRow + 1);
	const int cursorCol = std::clamp(startCol + cursorColOffset, 1, m_cols);
	frame += WRITE_HEAD_AT(cursorRow, cursorCol);
	frame += SHOW_CURSOR(true);
}

void RenderServer::createEndFrame(std::string& frame) {
	const testResults res = m_pTestRunner->getResults();

	auto formatDouble = [](double value, int precision) -> std::string {
		if (!std::isfinite(value)) {
			value = 0.0;
		}
		std::ostringstream oss;
		oss << std::fixed << std::setprecision(precision) << value;
		return oss.str();
	};

	struct ResultRow {
		std::string label;
		std::string value;
		Color3 valueColor;
	};

	const Color3 labelColor = colorForCell(CELL_TEST);
	const Color3 normalValueColor = colorForCell(CELL_REAL);
	const Color3 errorValueColor = colorForCell(CELL_WRONG);

	const std::vector<ResultRow> rows = {
		{ "WPM:        ", formatDouble(res.wpm, 1), normalValueColor },
		{ "Raw WPM:    ", formatDouble(res.wpmRaw, 1), normalValueColor },
		{ "Accuracy:   ", formatDouble(res.acc * 100.0, 1) + "%", normalValueColor },
		{ "Time:       ", formatDouble(res.time, 1) + "s", normalValueColor },
		{ "Correct:    ", std::to_string(res.char_correct), normalValueColor },
		{ "Incorrect:  ", std::to_string(res.char_incorrect), res.char_incorrect > 0 ? errorValueColor : normalValueColor },
		{ "Extra:      ", std::to_string(res.char_extra), res.char_extra > 0 ? errorValueColor : normalValueColor },
		{ "Missed:     ", std::to_string(res.char_missed), res.char_missed > 0 ? errorValueColor : normalValueColor },
	};

	const int totalRows = static_cast<int>(rows.size());
	const int startRow = std::max(1, (m_rows - totalRows) / 2 + 1);
	const int startCol = std::max(1, (m_cols - 22) / 2 + 1);

	frame += SHOW_CURSOR(false);

	for (int i = 0; i < totalRows; ++i) {
		const int termRow = startRow + i;
		if (termRow > m_rows) {
			break;
		}

		frame += WRITE_HEAD_AT(termRow, startCol);
		frame += SET_FG_RGB(labelColor);
		frame += rows[i].label;
		frame += SET_FG_RGB(rows[i].valueColor);
		frame += rows[i].value;
		frame += RESET_STYLE();
	}
}

void RenderServer::writeScreen() {
	if (!m_pTestRunner) {
		std::cout << "Currently no test runner. This is a bug.";
		return;
	}

	const bool popupActive = (m_pPopupManager != nullptr && m_pPopupManager->isMenuActive());
	if (m_wasPopupActive && !popupActive) {
		m_needsFullClear = true;
	}

	const bool testOver = m_pTestRunner->isTestOver();
	if (testOver && m_wasLastFrameEnd && !m_needsFullClear && !popupActive && !m_wasPopupActive) {
		return;
	}

	std::string frame;
	frame.reserve(512);

	if (testOver) {
		if (!m_wasLastFrameEnd) {
			m_needsFullClear = true;
		}
		this->createEndFrame(frame);
		m_wasLastFrameEnd = true;
	}
	else {
		if (m_wasLastFrameEnd) {
			m_needsFullClear = true;
			m_wasLastFrameEnd = false;
		}
		this->createTestFrame(frame);
	}

	if (popupActive) {
		frame += m_pPopupManager->drawMenu(m_rows, m_cols);
	}

	m_wasPopupActive = popupActive;

	if (!m_needsFullClear && frame == m_lastFrame) {
		return;
	}

	if (m_needsFullClear) {
		std::cout << ERASE_SCREEN();
		m_needsFullClear = false;
	}

	std::cout << frame << std::flush;
	m_lastFrame = std::move(frame);
}

void RenderServer::setDirtyScreen() {
	m_needsFullClear = true;
	m_wasLastFrameEnd = false;
	m_lastUpdate = Clock::time_point{};
	m_lastFrame.clear();
}

void RenderServer::applySettings() {
	updateMaxLineWidth();
	m_lineBreakIndexes.clear();
	setDirtyScreen();
}

void RenderServer::setTestRunner(const TestRunner* testRunner) {
	m_pTestRunner = testRunner;
	m_lineBreakIndexes.clear();
	setDirtyScreen();
}