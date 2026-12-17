#include "PopupManager.h"
#include <algorithm>
#include <cctype>

namespace {
	// chars genned by gemini
	// some menu options genned by gemini
	// rendering cleanup up/formatting helped by gemini
	constexpr const char* kTopLeft = "\xE2\x95\xAD";  // ╭
	constexpr const char* kTopRight = "\xE2\x95\xAE"; // ╮
	constexpr const char* kBotRight = "\xE2\x95\xAF"; // ╯
	constexpr const char* kBotLeft = "\xE2\x95\xB0";  // ╰
	constexpr const char* kHoriz = "\xE2\x94\x80";    // ─
	constexpr const char* kVert = "\xE2\x94\x82";     // │
	constexpr const char* kTeeLeft = "\xE2\x94\x9C";  // ├
	constexpr const char* kTeeRight = "\xE2\x94\xA4"; // ┤
	constexpr const char* kChevron = "\xE2\x80\xBA";  // ›
	constexpr const char* kArrowUp = "\xE2\x86\x91";  // ↑
	constexpr const char* kArrowDown = "\xE2\x86\x93";// ↓

	std::string repeatUtf8(const char* glyph, int count) {
		std::string out;
		if (count <= 0) {
			return out;
		}
		out.reserve(static_cast<size_t>(count) * 3);
		for (int i = 0; i < count; ++i) {
			out += glyph;
		}
		return out;
	}

	std::string clipAscii(const std::string& text, size_t maxCols) {
		if (text.size() <= maxCols) {
			return text;
		}
		if (maxCols == 0) {
			return "";
		}
		if (maxCols <= 2) {
			return text.substr(0, maxCols);
		}
		return text.substr(0, maxCols - 2) + "..";
	}

	bool containsCaseInsensitive(const std::string& haystack, const std::string& needle) {
		if (needle.empty()) {
			return true;
		}
		auto it = std::search(
			haystack.begin(), haystack.end(),
			needle.begin(), needle.end(),
			[](char a, char b) {
				return std::tolower(static_cast<unsigned char>(a)) ==
					std::tolower(static_cast<unsigned char>(b));
			});
		return it != haystack.end();
	}
}

PopupManager::PopupManager(AppContext& ctx)
	: m_ctx(ctx) {
	registerMenus();
}

void PopupManager::registerMenus() {
	m_menus.clear();

	m_menus[MenuId::Root] = MenuPage{
		"Command Palette",
		"Search commands...",
		{
			MenuEntry{
				"Test Type",
				[this]() {
					pushMenu(MenuId::TestType);
				},
				false,
				[this]() {
					return (m_ctx.settings.testType == TestType::Words)
						? std::string("Words >")
						: std::string("Timed >");
				}
			},
			MenuEntry{
				"Test Duration",
				[this]() {
					pushMenu(MenuId::TestDuration);
				},
				false,
				[this]() {
					return std::to_string(m_ctx.settings.testDurationSeconds) + "s >";
				},
				[this]() {
					return m_ctx.settings.testType == TestType::Timed;
				}
			},
			MenuEntry{
				"Word Count",
				[this]() {
					pushMenu(MenuId::WordCount);
				},
				false,
				[this]() {
					return std::to_string(m_ctx.settings.wordCountGoal) + " words >";
				},
				[this]() {
					return m_ctx.settings.testType == TestType::Words;
				}
			},
			MenuEntry{
				"Line Width",
				[this]() {
					pushMenu(MenuId::LineWidth);
				},
				false,
				[this]() {
					return std::to_string(m_ctx.settings.maxPreferredLineWidth) + " cols >";
				}
			},
			MenuEntry{
				"Theme",
				[this]() {
					pushMenu(MenuId::Theme);
				},
				false,
				[this]() {
					return m_ctx.settings.theme.name + " >";
				}
			},
			MenuEntry{
				"Live WPM",
				[this]() {
					m_ctx.settings.liveWPM = !m_ctx.settings.liveWPM;
				},
				true,
				[this](){
					return m_ctx.settings.liveWPM ? "*" : "";
				}
			},
			MenuEntry{
				"Restart Test",
				[this]() {
					m_ctx.actions.restartTest = true;
				},
				true,
				[]() { return std::string("Tab"); }
			},
			MenuEntry{
				"Close Program",
				[this]() {
					m_ctx.actions.exitProgram = true;
				},
				true,
				[]() { return std::string("Ctrl+C"); }
			}
		}
	};

	MenuPage testTypePage{ "Test Type", "Filter test types...", {} };
	testTypePage.options.push_back(MenuEntry{
		"Timed",
		[this]() {
			m_ctx.settings.testType = TestType::Timed;
			m_ctx.actions.switchTestType = true;
		},
		true,
		[this]() {
			return (m_ctx.settings.testType == TestType::Timed) ? std::string("active") : std::string();
		}
	});
	testTypePage.options.push_back(MenuEntry{
		"Words",
		[this]() {
			m_ctx.settings.testType = TestType::Words;
			m_ctx.actions.switchTestType = true;
		},
		true,
		[this]() {
			return (m_ctx.settings.testType == TestType::Words) ? std::string("active") : std::string();
		}
	});
	testTypePage.options.push_back(MenuEntry{
		"Zen",
		[this]() {
			m_ctx.settings.testType = TestType::Zen;
			m_ctx.actions.switchTestType = true;
		},
		true,
		[this]() {
			return (m_ctx.settings.testType == TestType::Zen) ? std::string("active") : std::string();
		}
	});
	m_menus[MenuId::TestType] = std::move(testTypePage);

	const int durations[] = { 5, 15, 30, 60, 120 };
	MenuPage durationPage{ "Test Duration", "Filter durations...", {} };
	for (int sec : durations) {
		durationPage.options.push_back(MenuEntry{
			std::to_string(sec) + " seconds",
			[this, sec]() {
				m_ctx.settings.testDurationSeconds = sec;
				m_ctx.actions.restartTest = true;
			},
			true,
			[this, sec]() {
				return (m_ctx.settings.testDurationSeconds == sec) ? std::string("active") : std::string();
			}
		});
	}
	m_menus[MenuId::TestDuration] = std::move(durationPage);

	const int wordCounts[] = { 10, 25, 50, 100, 200 };
	MenuPage wordCountPage{ "Word Count", "Filter word counts...", {} };
	for (int count : wordCounts) {
		wordCountPage.options.push_back(MenuEntry{
			std::to_string(count) + " words",
			[this, count]() {
				m_ctx.settings.wordCountGoal = count;
				m_ctx.actions.restartTest = true;
			},
			true,
			[this, count]() {
				return (m_ctx.settings.wordCountGoal == count) ? std::string("active") : std::string();
			}
		});
	}
	m_menus[MenuId::WordCount] = std::move(wordCountPage);

	const int widths[] = { 36, 50, 65, 80 };
	MenuPage widthPage{ "Line Width", "Filter widths...", {} };
	for (int width : widths) {
		widthPage.options.push_back(MenuEntry{
			std::to_string(width) + " columns",
			[this, width]() {
				m_ctx.settings.maxPreferredLineWidth = width;
				m_ctx.actions.refreshScreen = true;
			},
			true,
			[this, width]() {
				return (m_ctx.settings.maxPreferredLineWidth == width) ? std::string("active") : std::string();
			}
		});
	}
	m_menus[MenuId::LineWidth] = std::move(widthPage);

	const ThemePalette themes[] = {
		makeDefaultTheme(),
		makeAmberTheme(),
		makeOceanTheme(),
		makeHighContrastTheme(),
		makeNordTheme(),
		makeGruvboxTheme(),
		makeCatppuccinTheme()
	};
	MenuPage themePage{ "Theme", "Filter themes...", {} };
	for (const ThemePalette& palette : themes) {
		themePage.options.push_back(MenuEntry{
			palette.name,
			[this, palette]() {
				m_ctx.settings.theme = palette;
				m_ctx.actions.refreshScreen = true;
			},
			true,
			[this, name = palette.name]() {
				return (m_ctx.settings.theme.name == name) ? std::string("active") : std::string();
			}
		});
	}
	m_menus[MenuId::Theme] = std::move(themePage);
}

const MenuPage& PopupManager::currentMenu() const {
	const MenuId id = m_menuStack.empty() ? MenuId::Root : m_menuStack.back();
	auto it = m_menus.find(id);
	if (it != m_menus.end()) {
		return it->second;
	}
	return m_menus.at(MenuId::Root);
}

void PopupManager::rebuildFilter(bool resetIndex) {
	m_filteredIndices.clear();
	const auto& options = currentMenu().options;
	for (size_t i = 0; i < options.size(); ++i) {
		if (options[i].visibleFn && !options[i].visibleFn()) {
			continue;
		}
		if (containsCaseInsensitive(options[i].label, m_searchQuery)) {
			m_filteredIndices.push_back(i);
		}
	}
	if (resetIndex) {
		m_selectedIndex = 0;
		m_scrollOffset = 0;
	}
	else if (m_filteredIndices.empty()) {
		m_selectedIndex = 0;
		m_scrollOffset = 0;
	}
	else {
		m_selectedIndex = std::min(m_selectedIndex, m_filteredIndices.size() - 1);
		setScrollOffset();
	}
}

size_t PopupManager::computeMaxVisibleRows(int screenRows) {
	if (screenRows <= 5) {
		return 1;
	}
	const int available = (screenRows >= 7) ? (screenRows - 6) : (screenRows - 4); // drop margin with little room
	return static_cast<size_t>(std::clamp(available, 1, static_cast<int>(kPreferredMaxVisibleRows)));
}

void PopupManager::resizeScreen(int rows, int /*cols*/) {
	m_maxVisibleRows = computeMaxVisibleRows(rows);
	setScrollOffset();
}

void PopupManager::setScrollOffset() {
	const size_t visible = std::max<size_t>(1, m_maxVisibleRows);
	if (m_filteredIndices.empty()) {
		m_scrollOffset = 0;
		return;
	}
	if (m_selectedIndex < m_scrollOffset) {
		m_scrollOffset = m_selectedIndex;
	}
	else if (m_selectedIndex >= m_scrollOffset + visible) {
		m_scrollOffset = m_selectedIndex - visible + 1;
	}
	const size_t maxOffset = (m_filteredIndices.size() > visible)
		? (m_filteredIndices.size() - visible)
		: 0;
	if (m_scrollOffset > maxOffset) {
		m_scrollOffset = maxOffset;
	}
}

void PopupManager::pushMenu(MenuId id) {
	m_menuStack.push_back(id);
	m_searchQuery.clear();
	rebuildFilter();
}

void PopupManager::open(MenuId startMenu) {
	m_isActive = true;
	m_menuStack.clear();
	m_menuStack.push_back(startMenu);
	m_searchQuery.clear();
	m_subMenuLabel = std::string();
	rebuildFilter();
}

void PopupManager::close() {
	m_isActive = false;
	m_menuStack.clear();
	m_searchQuery.clear();
	m_filteredIndices.clear();
	m_selectedIndex = 0;
	m_scrollOffset = 0;
}

void PopupManager::goBack() {
	if (m_menuStack.size() > 1) {
		m_menuStack.pop_back();
		m_searchQuery.clear();

		bool flag = true;
		if (m_subMenuLabel != std::string()) { // this sucks, but there's no other way to restore position :(
			const std::vector<MenuEntry>& vec = currentMenu().options;
			int valid = 0;
			for (int entry = 0; entry < currentMenu().options.size(); entry++) {
				const MenuEntry& ent = vec[entry];

				if (ent.label == m_subMenuLabel) {
					m_selectedIndex = valid;
					m_subMenuLabel.clear();
					setScrollOffset();
					flag = false;
					break;
				}

				if (!ent.visibleFn || ent.visibleFn()) {
					valid++;
				}
			}
		}
		rebuildFilter(flag);
	}
	else {
		close();
	}
}

bool PopupManager::isMenuActive() const {
	return m_isActive;
}

void PopupManager::moveUp() {
	if (!m_filteredIndices.empty()) {
		if (m_selectedIndex == 0) {
			m_selectedIndex = m_filteredIndices.size() - 1;
		}
		else {
			--m_selectedIndex;
		}
		
		setScrollOffset();
	}
}

void PopupManager::moveDown() {
	if (!m_filteredIndices.empty()) {
		m_selectedIndex = (m_selectedIndex + 1) % m_filteredIndices.size();
		setScrollOffset();
	}
}

void PopupManager::handleKey(const KeyEvent& key) {
	if (!m_isActive) {
		return;
	}

	if (key.vk == VK_TAB) {
		if (key.controlState & SHIFT_PRESSED)
			moveUp();
		else 	
			moveDown();
		
		return;
	}

	if (key.vk == VK_UP) {
		moveUp();
		return;
	}

	if (key.vk == VK_DOWN) {
		moveDown();
		return;
	}

	if (key.vk == VK_RETURN) {
		if (!m_filteredIndices.empty()) {
			const MenuEntry& entry = currentMenu().options[m_filteredIndices[m_selectedIndex]];
			const bool shouldClose = entry.closesMenu;
			const std::function<void()> callback = entry.callback;
			if (callback) {
				m_subMenuLabel = entry.label;
				callback();
			}
			if (shouldClose) {
				close();
			}
		}
		return;
	}

	if (key.vk == VK_BACK) {
		if (!m_searchQuery.empty()) {
			m_searchQuery.pop_back();
			rebuildFilter();
		}
		return;
	}

	if (key.ch >= 32 && key.ch <= 126) {
		if (m_searchQuery.size() < 40) {
			m_searchQuery.push_back(static_cast<char>(key.ch));
			rebuildFilter();
		}
	}
}

std::string PopupManager::drawMenu(int screenRows, int screenCols) const {
	if (!m_isActive || screenCols < 16 || screenRows < 5) {
		return "";
	}

	const ThemePalette& theme = m_ctx.settings.theme;
	const int boxWidth = std::min(screenCols, std::clamp(screenCols - 6, 26, 54));
	const int innerWidth = boxWidth - 2;
	const int visibleRows = static_cast<int>(computeMaxVisibleRows(screenRows));
	const int boxHeight = 4 + visibleRows;

	const int startRow = std::max(1, (screenRows - boxHeight) / 2 + 1);
	const int startCol = std::max(1, (screenCols - boxWidth) / 2 + 1);

	std::string out;
	out.reserve(1024);
	out += SHOW_CURSOR(false);

	std::string title;
	for (size_t i = 0; i < m_menuStack.size(); ++i) {
		if (i > 0) {
			title += " > ";
		}
		auto it = m_menus.find(m_menuStack[i]);
		if (it != m_menus.end()) {
			title += it->second.title;
		}
	}
	if (title.empty()) {
		title = currentMenu().title;
	}

	// Row 0: Top border ╭─ Title ──────╮
	{
		const int maxTitleCols = std::max(0, innerWidth - 4);
		const std::string clippedTitle = clipAscii(title, static_cast<size_t>(maxTitleCols));
		out += WRITE_HEAD_AT(startRow, startCol);
		out += SET_BG_RGB(theme.popupBg);
		out += SET_FG_RGB(theme.popupBorder);
		out += kTopLeft;
		if (!clippedTitle.empty() && innerWidth >= 5) {
			out += kHoriz;
			out += ' ';
			out += SET_FG_RGB(theme.popupAccent);
			out += clippedTitle;
			out += ' ';
			out += SET_FG_RGB(theme.popupBorder);
			const int remaining = innerWidth - 3 - static_cast<int>(clippedTitle.size());
			out += repeatUtf8(kHoriz, remaining);
		}
		else {
			out += repeatUtf8(kHoriz, innerWidth);
		}
		out += kTopRight;
		out += RESET_STYLE();
	}

	// Row 1: Search bar │ › query       │
	const int searchRow = startRow + 1;
	int cursorCol = startCol + 4;
	{
		const size_t contentWidth = static_cast<size_t>(std::max(1, innerWidth - 4));
		out += WRITE_HEAD_AT(searchRow, startCol);
		out += SET_BG_RGB(theme.popupBg);
		out += SET_FG_RGB(theme.popupBorder);
		out += kVert;
		out += ' ';
		out += SET_FG_RGB(theme.popupAccent);
		out += kChevron;
		out += ' ';

		if (m_searchQuery.empty()) {
			const std::string placeholder = clipAscii(currentMenu().placeholderText, contentWidth);
			out += SET_FG_RGB(theme.popupMuted);
			out += placeholder;
			out += std::string(contentWidth - placeholder.size(), ' ');
			cursorCol = startCol + 4;
		}
		else {
			std::string shownQuery = m_searchQuery;
			if (shownQuery.size() > contentWidth) {
				shownQuery = shownQuery.substr(shownQuery.size() - contentWidth);
			}
			out += SET_FG_RGB(theme.popupText);
			out += shownQuery;
			out += std::string(contentWidth - shownQuery.size(), ' ');
			cursorCol = startCol + 4 + static_cast<int>(shownQuery.size());
		}

		out += ' ';
		out += SET_FG_RGB(theme.popupBorder);
		out += kVert;
		out += RESET_STYLE();
	}

	// Row 2: Divider ├──────────────┤
	{
		out += WRITE_HEAD_AT(startRow + 2, startCol);
		out += SET_BG_RGB(theme.popupBg);
		out += SET_FG_RGB(theme.popupBorder);
		out += kTeeLeft;
		out += repeatUtf8(kHoriz, innerWidth);
		out += kTeeRight;
		out += RESET_STYLE();
	}

	// Rows 3 .. 3 + visibleRows - 1: Option list
	const auto& options = currentMenu().options;
	for (int r = 0; r < visibleRows; ++r) {
		const int termRow = startRow + 3 + r;
		out += WRITE_HEAD_AT(termRow, startCol);
		out += SET_BG_RGB(theme.popupBg);
		out += SET_FG_RGB(theme.popupBorder);
		out += kVert;

		if (m_filteredIndices.empty()) {
			if (r == 0) {
				const size_t avail = static_cast<size_t>(std::max(0, innerWidth - 2));
				const std::string emptyMsg = clipAscii("No matching commands", avail);
				out += ' ';
				out += SET_FG_RGB(theme.popupMuted);
				out += emptyMsg;
				out += std::string(static_cast<size_t>(innerWidth) - 1 - emptyMsg.size(), ' ');
			}
			else {
				out += std::string(static_cast<size_t>(innerWidth), ' ');
			}
		}
		else {
			const size_t filteredPos = m_scrollOffset + static_cast<size_t>(r);
			if (filteredPos < m_filteredIndices.size()) {
				const MenuEntry& entry = options[m_filteredIndices[filteredPos]];
				const bool selected = (filteredPos == m_selectedIndex);
				const size_t avail = static_cast<size_t>(std::max(0, innerWidth - 2));
				const std::string detail = entry.detailFn ? entry.detailFn() : std::string();

				out += SET_BG_RGB(selected ? theme.popupHighlightBg : theme.popupBg);
				out += ' ';

				if (!detail.empty() && avail > detail.size() + 3) {
					const size_t labelMax = avail - detail.size() - 1;
					const std::string label = clipAscii(entry.label, labelMax);
					const size_t gap = avail - label.size() - detail.size();
					out += SET_FG_RGB(selected ? theme.popupHighlightFg : theme.popupText);
					out += label;
					out += std::string(gap, ' ');
					out += SET_FG_RGB(selected ? theme.popupHighlightFg : theme.popupAccent);
					out += detail;
				}
				else {
					const std::string label = clipAscii(entry.label, avail);
					const size_t gap = avail - label.size();
					out += SET_FG_RGB(selected ? theme.popupHighlightFg : theme.popupText);
					out += label;
					out += std::string(gap, ' ');
				}

				out += ' ';
			}
			else {
				out += std::string(static_cast<size_t>(innerWidth), ' ');
			}
		}

		out += SET_BG_RGB(theme.popupBg);
		out += SET_FG_RGB(theme.popupBorder);
		out += kVert;
		out += RESET_STYLE();
	}

	// Bottom border ╰─ ↑↓ Move  Enter Select  Esc Back ─╯
	{
		const int bottomRow = startRow + 3 + visibleRows;
		out += WRITE_HEAD_AT(bottomRow, startCol);
		out += SET_BG_RGB(theme.popupBg);
		out += SET_FG_RGB(theme.popupBorder);
		out += kBotLeft;

		// Display widths: " Move  Enter Select  Esc Back" = 29 + 2 arrows = 31
		// Total with "─ " (2) + " " (1) = 34 cols
		if (innerWidth >= 35) {
			out += kHoriz;
			out += ' ';
			out += SET_FG_RGB(theme.popupMuted);
			out += kArrowUp;
			out += kArrowDown;
			out += " Move  Enter Select  Esc Back";
			out += ' ';
			out += SET_FG_RGB(theme.popupBorder);
			out += repeatUtf8(kHoriz, innerWidth - 34);
		}
		else if (innerWidth >= 18) {
			// "↑↓  Enter  Esc" = 14 cols; with "─ " (2) + " " (1) = 17 cols
			out += kHoriz;
			out += ' ';
			out += SET_FG_RGB(theme.popupMuted);
			out += kArrowUp;
			out += kArrowDown;
			out += "  Enter  Esc";
			out += ' ';
			out += SET_FG_RGB(theme.popupBorder);
			out += repeatUtf8(kHoriz, innerWidth - 17);
		}
		else {
			out += repeatUtf8(kHoriz, innerWidth);
		}

		out += kBotRight;
		out += RESET_STYLE();
	}

	const int clampedCursorCol = std::clamp(cursorCol, startCol + 1, startCol + boxWidth - 2);
	out += WRITE_HEAD_AT(searchRow, clampedCursorCol);
	out += SHOW_CURSOR(true);

	return out;
}
