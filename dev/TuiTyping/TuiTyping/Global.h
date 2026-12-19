#pragma once
#include <cstdint>
#include <string>

struct Color3 {
	uint8_t red;
	uint8_t green;
	uint8_t blue;
};

inline std::string toHexByte(uint8_t value) {
	static constexpr char kHex[] = "0123456789abcdef";
	return std::string{ kHex[(value >> 4) & 0x0F], kHex[value & 0x0F] };
}

#define ESCAPE_NO_BRACKET std::string("\x1b")
#define ESCAPE std::string("\x1b[")
#define OSC std::string("\x1b]")
#define ST std::string("\x1b\\")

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
#define SET_CONSOLE_BG_RGB(c) (OSC + std::string("11;rgb:") + toHexByte((c).red) + "/" + toHexByte((c).green) + "/" + toHexByte((c).blue) + ST)
#define RESET_CONSOLE_BG() (OSC + std::string("111") + ST)
#define SET_UNDERLINE(arg) (ESCAPE + std::string((arg) ? "4m" : "24m"))
#define SET_UNDERLINE_RGB(c) (ESCAPE + std::string("58:2::") + std::to_string((c).red) + ":" + std::to_string((c).green) + ":" + std::to_string((c).blue) + "m")
#define RESET_UNDERLINE_COLOR() (ESCAPE + std::string("59m"))
#define RESET_STYLE() (ESCAPE + std::string("0m"))

struct ThemePalette {
	std::string name;
	Color3 textCorrect;
	Color3 textWrong;
	Color3 textPending;
	Color3 consoleBg;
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
		Color3{ 42, 44, 48 },
		Color3{ 30, 32, 36 },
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
		Color3{ 26, 20, 15 },
		Color3{ 38, 30, 22 },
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
		Color3{ 12, 22, 33 },
		Color3{ 20, 34, 48 },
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
		Color3{ 0, 0, 0 },
		Color3{ 16, 16, 16 },
		Color3{ 255, 255, 255 },
		Color3{ 175, 175, 175 },
		Color3{ 255, 255, 255 },
		Color3{ 255, 255, 255 },
		Color3{ 12, 12, 12 },
		Color3{ 255, 230, 0 }
	};
}

inline ThemePalette makeNordTheme() {
	return ThemePalette{
		"Nord",
		Color3{ 236, 239, 244 },
		Color3{ 191, 97, 106 },
		Color3{ 118, 131, 154 },
		Color3{ 46, 52, 64 },
		Color3{ 59, 66, 82 },
		Color3{ 129, 161, 193 },
		Color3{ 140, 154, 178 },
		Color3{ 229, 233, 240 },
		Color3{ 76, 86, 106 },
		Color3{ 236, 239, 244 },
		Color3{ 136, 192, 208 }
	};
}

inline ThemePalette makeGruvboxTheme() {
	return ThemePalette{
		"Gruvbox",
		Color3{ 235, 219, 178 },
		Color3{ 251, 73, 52 },
		Color3{ 146, 131, 116 },
		Color3{ 40, 40, 40 },
		Color3{ 50, 48, 47 },
		Color3{ 168, 153, 132 },
		Color3{ 146, 131, 116 },
		Color3{ 235, 219, 178 },
		Color3{ 80, 73, 69 },
		Color3{ 251, 241, 199 },
		Color3{ 250, 189, 47 }
	};
}

inline ThemePalette makeCatppuccinTheme() {
	return ThemePalette{
		"Catppuccin",
		Color3{ 205, 214, 244 },
		Color3{ 243, 139, 168 },
		Color3{ 127, 132, 156 },
		Color3{ 30, 30, 46 },
		Color3{ 40, 40, 60 },
		Color3{ 137, 180, 250 },
		Color3{ 147, 153, 178 },
		Color3{ 205, 214, 244 },
		Color3{ 69, 71, 90 },
		Color3{ 245, 224, 220 },
		Color3{ 203, 166, 247 }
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
