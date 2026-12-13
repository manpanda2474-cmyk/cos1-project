#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <Windows.h>
#include "Global.h"

#define CELL_REAL static_cast<uint8_t>(1u << 1)
#define CELL_WRONG static_cast<uint8_t>(1u << 2)
#define CELL_SPACE static_cast<uint8_t>(1u << 3)
#define CELL_TEST static_cast<uint8_t>(1u << 4)
#define CELL_ERROR_UNDERLINE static_cast<uint8_t>(1u << 5)
struct cell {
	char m_char;
	uint8_t m_stateFlag;

	cell(char c, uint8_t stateFlag) : m_char(c), m_stateFlag(stateFlag) {}
};

class TestRunner;
class PopupManager;

class RenderServer
{
private:
	HANDLE m_hOut;
	const TestRunner* m_pTestRunner;
	const AppSettings* m_pSettings = nullptr;
	const PopupManager* m_pPopupManager = nullptr;
	std::vector<size_t> m_lineBreakIndexes; // contains the indexes of every word that starts a new line.
	std::vector<std::vector<cell>> m_shownBufferLines;
	int m_rows = 24;
	int m_cols = 80;
	size_t m_maxLineWidth = 36;
	bool m_needsFullClear = true;
	std::string m_lastFrame;
	bool m_wasLastFrameEnd = false;
	bool m_wasPopupActive = false;
	using Clock = std::chrono::steady_clock;
	Clock::time_point m_lastUpdate = Clock::time_point{};

	void updateMaxLineWidth();
	size_t totalWordCount() const;
	size_t wordDisplayWidth(size_t wordIndex) const;
	bool computeNextLineBreak();
	void ensureLineBreaks(size_t currWord, size_t& currLineIndex);
	std::vector<cell> buildLineCells(size_t startWord, size_t endWord, size_t currWord, size_t activeWord, int& cursorColOffset) const;
	Color3 colorForCell(uint8_t stateFlag) const;
	void createTestFrame(std::string& frame);
	void createEndFrame(std::string& frame);

public:
	void writeScreen();
	void resizeScreen(int rows, int columns);
	int getRows() const { return m_rows; }
	int getCols() const { return m_cols; }
	void setDirtyScreen();
	void applySettings();
	void setTestRunner(const TestRunner* testRunner);
	RenderServer(
		HANDLE hOut,
		const TestRunner* testRunner,
		const AppSettings* settings = nullptr,
		const PopupManager* popupManager = nullptr);
};

