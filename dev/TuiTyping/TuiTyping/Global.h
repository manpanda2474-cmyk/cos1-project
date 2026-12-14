#pragma once
#include <cstdint>
#include <string>

struct Color3 {
	uint8_t red;
	uint8_t green;
	uint8_t blue;
};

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
#define SET_BG_RGB(c) (ESCAPE + std::string("48;2;") + std::to_string((c).red) + ";" + std::to_string((c).green) + ";" + std::to_string((c).blue) + "m")
#define SET_UNDERLINE(arg) (ESCAPE + std::string((arg) ? "4m" : "24m"))
#define SET_UNDERLINE_RGB(c) (ESCAPE + std::string("58:2::") + std::to_string((c).red) + ":" + std::to_string((c).green) + ":" + std::to_string((c).blue) + "m")
#define RESET_UNDERLINE_COLOR() (ESCAPE + std::string("59m"))
#define RESET_STYLE() (ESCAPE + std::string("0m"))

struct ThemePalette {
	std::string name;
	Color3 textCorrect;
	Color3 textWrong;
	Color3 textPending;
	Color3 popupBg;
	Color3 popupBorder;
	Color3 popupMuted;
	Color3 popupText;
	Color3 popupHighlightBg;
	Color3 popupHighlightFg;
	Color3 popupAccent;
};

inline ThemePalette makeDefaultTheme() {
	return ThemePalette{
		"Default",
		Color3{ 235, 235, 235 },
		Color3{ 235, 87, 87 },
		Color3{ 115, 115, 125 },
		Color3{ 0, 0, 0 },
		Color3{ 110, 120, 145 },
		Color3{ 130, 136, 155 },
		Color3{ 230, 234, 244 },
		Color3{ 62, 78, 114 },
		Color3{ 255, 255, 255 },
		Color3{ 130, 180, 255 }
	};
}

inline ThemePalette makeAmberTheme() {
	return ThemePalette{
		"Amber",
		Color3{ 255, 214, 130 },
		Color3{ 235, 87, 87 },
		Color3{ 135, 108, 74 },
		Color3{ 34, 27, 20 },
		Color3{ 170, 125, 65 },
		Color3{ 150, 122, 85 },
		Color3{ 250, 228, 185 },
		Color3{ 115, 80, 35 },
		Color3{ 255, 245, 220 },
		Color3{ 255, 184, 77 }
	};
}

inline ThemePalette makeOceanTheme() {
	return ThemePalette{
		"Ocean",
		Color3{ 210, 242, 250 },
		Color3{ 255, 107, 129 },
		Color3{ 90, 130, 150 },
		Color3{ 18, 30, 42 },
		Color3{ 72, 145, 175 },
		Color3{ 105, 150, 175 },
		Color3{ 215, 240, 250 },
		Color3{ 36, 92, 124 },
		Color3{ 245, 252, 255 },
		Color3{ 88, 214, 224 }
	};
}

inline ThemePalette makeHighContrastTheme() {
	return ThemePalette{
		"High Contrast",
		Color3{ 255, 255, 255 },
		Color3{ 255, 68, 68 },
		Color3{ 150, 150, 150 },
		Color3{ 12, 12, 12 },
		Color3{ 255, 255, 255 },
		Color3{ 175, 175, 175 },
		Color3{ 255, 255, 255 },
		Color3{ 255, 255, 255 },
		Color3{ 12, 12, 12 },
		Color3{ 255, 230, 0 }
	};
}

enum class TestType {
	Timed,
	Words,
	Zen
};

// Passive configuration shared across RenderServer, TestRunner, and PopupManager
struct AppSettings {
	TestType testType = TestType::Timed;
	int testDurationSeconds = 30;
	int wordCountGoal = 25;
	int maxPreferredLineWidth = 36;
	ThemePalette theme = makeDefaultTheme();

	bool liveWPM = true;

	int activeTestGoal() const {
		if (testType == TestType::Zen) {
			return -1;
		}

		return (testType == TestType::Words) ? wordCountGoal : testDurationSeconds;
	}
};

// One-shot imperative commands processed once per frame by main()
struct AppActions {
	bool exitProgram = false;
	bool restartTest = false;
	bool refreshScreen = false;
	bool switchTestType = false;
};

struct AppContext {
	AppSettings settings;
	AppActions actions;
};
