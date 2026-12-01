#include "ListViewControl.h"

#include <CommCtrl.h>

void ctl::ListViewControl::Create(HWND parent, int x, int y, int width, int height)
{
	m_hWndListView = CreateWindowEx(
		WS_EX_CLIENTEDGE,
		WC_LISTVIEW, 
		nullptr,
		WS_CHILD | WS_VISIBLE | 
		LVS_REPORT | LVS_SINGLESEL,
		x, y, width, height, parent, 
		nullptr, 
		GetModuleHandle(nullptr), 
		nullptr);

	ListView_SetExtendedListViewStyle(m_hWndListView, LVS_EX_FULLROWSELECT | LVS_EX_TWOCLICKACTIVATE);
}

void ctl::ListViewControl::AddColumn(int index, const std::wstring& text, int width)
{
	LVCOLUMN lvc = {};

	lvc.mask = LVCF_FMT | LVCF_WIDTH | LVCF_TEXT;
	lvc.fmt = LVCFMT_LEFT;
	lvc.cx = width;
	lvc.pszText = const_cast<LPWSTR>(text.c_str());
	ListView_InsertColumn(m_hWndListView, index, &lvc);
}

void ctl::ListViewControl::AddRow(const std::vector<std::wstring>& pattern)
{
	if (pattern.size() == 0) return;

	int rowCount = ListView_GetItemCount(m_hWndListView);
	int colCount = Header_GetItemCount(ListView_GetHeader(m_hWndListView));

	for (int i = 0; i < static_cast<int>(pattern.size()); ++i)
	{
		if (i >= colCount) break;

		if (i == 0) 
		{
			LVITEM lvI = { };

			lvI.mask = LVIF_TEXT;
			lvI.iItem = rowCount;
			lvI.iSubItem = i;
			lvI.pszText = const_cast<LPWSTR>(pattern[i].c_str());

			ListView_InsertItem(m_hWndListView, &lvI);
		}
		else ListView_SetItemText(m_hWndListView, rowCount, i, const_cast<LPWSTR>(pattern[i].c_str()));
	}
}

int ctl::ListViewControl::OnNotify(LPARAM lParam) const
{
	auto* pnmhdr = reinterpret_cast<LPNMHDR>(lParam);

	if (pnmhdr && pnmhdr->hwndFrom == m_hWndListView && pnmhdr->code == LVN_ITEMACTIVATE)
	{
		const auto* itemActivate = reinterpret_cast<const LPNMITEMACTIVATE>(lParam);
		
		return itemActivate->iItem;
	}

	return -1;
}
