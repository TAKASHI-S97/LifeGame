#pragma once

#include <windows.h>
#include <vector>
#include <string>

namespace ctl
{
class ListViewControl
{
public:
	ListViewControl() = default;
	~ListViewControl() = default;

	void Create(HWND parent, int x, int y, int width, int height);
	void AddColumn(int index, const std::wstring& text, int width);
	void AddRow(const std::vector<std::wstring>& pattern);
	void Enable() const { EnableWindow(m_hWndListView, true); }
	void Disable() const { EnableWindow(m_hWndListView, false); }

	int OnNotify(LPARAM lParam) const;

private:
	HWND m_hWndListView = nullptr;
};

} // namespace ctl