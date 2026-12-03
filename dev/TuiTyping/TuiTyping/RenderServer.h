#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>
#include <Windows.h>

#define ESCAPE_NO_BRACKET std::string("\x1b")
#define ESCAPE std::string("\x1b[")

#define SHOW_ALTERNATE_BUFFER(arg) (ESCAPE + std::string("?1049") + std::string((arg) ? "h" : "l"))
#define WRITE_HEAD_AT(row, col) (ESCAPE.append(std::to_string(row)).append(";").append(std::to_string(col)).append("H"))
#define WRITE_HEAD_UP(num) (ESCAPE.append(std::to_string(num)).append("A"))
#define WRITE_HEAD_DOWN(num) (ESCAPE.append(std::to_string(num)).append("B"))
#define WRITE_HEAD_RIGHT(num) (ESCAPE.append(std::to_string(num)).append("C"))
#define WRITE_HEAD_LEFT(num) (ESCAPE.append(std::to_string(num)).append("D"))
#define SHOW_CURSOR(arg) (ESCAPE + std::string("?25") + std::string((arg) ? "h" : "l"))
#define ERASE_SCREEN() (ESCAPE + std::string("2J"))
#define ERASE_LINE() (ESCAPE + std::string("2K"))
#define SET_FG_RGB(c) (ESCAPE + std::string("38;2;") + std::to_string((c).red) + ";" + std::to_string((c).green) + ";" + std::to_string((c).blue) + "m")
#define SET_UNDERLINE(arg) (ESCAPE + std::string((arg) ? "4m" : "24m"))
#define SET_UNDERLINE_RGB(c) (ESCAPE + std::string("58:2::") + std::to_string((c).red) + ":" + std::to_string((c).green) + ":" + std::to_string((c).blue) + "m")
#define RESET_UNDERLINE_COLOR() (ESCAPE + std::string("59m"))
#define RESET_STYLE() (ESCAPE + std::string("0m"))

struct Color3 {
	UINT8 red;
	UINT8 green;
	UINT8 blue;
};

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

class RenderServer
{
private:
	HANDLE m_hOut;
	const TestRunner* m_pTestRunner;
	std::vector<size_t> m_lineBreakIndexes; // contains the indexes of every word that starts a new line.
	std::vector<std::vector<cell>> m_shownBufferLines;
	int m_rows = 24;
	int m_cols = 80;
	size_t m_maxLineWidth = 36;
	bool m_needsFullClear = true;
	std::string m_lastFrame;
	bool m_wasLastFrameEnd = false;

	void updateMaxLineWidth();
	size_t wordDisplayWidth(size_t wordIndex) const;
	bool computeNextLineBreak();
	void ensureLineBreaks(size_t currWord, size_t& currLineIndex);
	std::vector<cell> buildLineCells(size_t startWord, size_t endWord, size_t currWord, size_t activeWord, int& cursorColOffset) const;
	static Color3 colorForCell(uint8_t stateFlag);
	void createTestFrame(std::string& frame);
	void createEndFrame(std::string& frame);

public:
	void writeScreen();
	void resizeScreen(int rows, int columns);
	void setDirtyScreen();
	RenderServer(HANDLE hOut, const TestRunner* testRunner);
};

