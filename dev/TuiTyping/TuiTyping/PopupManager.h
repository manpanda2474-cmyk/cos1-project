#pragma once
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>
#include "Global.h"
#include "InputBuffer.h"

enum class MenuId {
	Root,
	TestType,
	TestDuration,
	WordCount,
	LineWidth,
	Theme
};

struct MenuEntry {
	std::string label;
	std::function<void()> callback;
	bool closesMenu = true;
	std::function<std::string()> detailFn = nullptr; // used to calculate a string to show right-aligned on entry
	std::function<bool()> visibleFn = nullptr;
};

struct MenuPage {
	std::string title;
	std::string placeholderText;
	std::vector<MenuEntry> options;
};

class PopupManager
{
private:
	AppContext& m_ctx;
	bool m_isActive = false;
	std::unordered_map<MenuId, MenuPage> m_menus;
	std::vector<MenuId> m_menuStack;
	std::string m_searchQuery;
	std::vector<size_t> m_filteredIndices;
	size_t m_selectedIndex = 0;
	size_t m_scrollOffset = 0;
	std::string m_subMenuLabel;

	static constexpr size_t kPreferredMaxVisibleRows = 7;
	size_t m_maxVisibleRows = kPreferredMaxVisibleRows;

	static size_t computeMaxVisibleRows(int screenRows);
	void registerMenus();
	const MenuPage& currentMenu() const;
	void rebuildFilter(bool resetIndex = true);
	void pushMenu(MenuId id);
	void moveUp();
	void moveDown();
	void setScrollOffset();

public:
	explicit PopupManager(AppContext& ctx);

	void open(MenuId startMenu = MenuId::Root);
	void close();
	void goBack();
	bool isMenuActive() const;

	void handleKey(const KeyEvent& key);
	void resizeScreen(int rows, int cols);
	std::string drawMenu(int screenRows, int screenCols) const;
};
