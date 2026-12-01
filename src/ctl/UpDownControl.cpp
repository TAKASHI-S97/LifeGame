#include "UpDownControl.h"

namespace ctl
{

UpDownControl::UpDownControl(int initialValue, int minValue, int maxValue, int step)
	: m_value(initialValue)
	, m_minValue(minValue)
	, m_maxValue(maxValue)
	, m_step(step)
{}

void UpDownControl::Create(HWND parent, int x, int y, int width, int height)
{
	m_hBuddy = CreateWindowEx(
		WS_EX_LEFT | WS_EX_CLIENTEDGE,
		WC_EDIT,
		nullptr,
		WS_CHILDWINDOW | WS_VISIBLE | WS_BORDER| 
		ES_NUMBER | ES_LEFT,
		x,
		y,
		width,
		height,
		parent,
		nullptr,
		GetModuleHandle(nullptr),
		nullptr);

	m_hCtl = CreateWindowEx(
		0,
		UPDOWN_CLASS,
		nullptr,
		WS_CHILD | WS_VISIBLE | 
		UDS_ALIGNRIGHT | UDS_SETBUDDYINT | UDS_NOTHOUSANDS | UDS_ARROWKEYS,
		0,
		0,
		0,
		0,
		parent,
		nullptr,
		GetModuleHandle(nullptr),
		nullptr);

	if (m_hCtl && m_hBuddy)
	{
		SendMessage(m_hCtl, UDM_SETBUDDY, reinterpret_cast<WPARAM>(m_hBuddy), 0);
		SendMessage(m_hCtl, UDM_SETRANGE32, m_minValue, m_maxValue);
		SendMessage(m_hCtl, UDM_SETPOS32, 0, m_value);
	}
}

void UpDownControl::ClampInput()
{
	int pos = static_cast<int>(SendMessage(m_hCtl, UDM_GETPOS32, 0, 0));

	if (pos < m_minValue) pos = m_minValue;
	else if (pos > m_maxValue) pos = m_maxValue;

	m_value = pos;
	SendMessage(m_hCtl, UDM_SETPOS32, 0, pos);
}

void UpDownControl::OnNotify(LPARAM lParam)
{
	auto* pnmhdr = reinterpret_cast<LPNMHDR>(lParam);

	if (pnmhdr && pnmhdr->hwndFrom == m_hCtl && pnmhdr->code == UDN_DELTAPOS)
	{
		auto* pnmUpDown = reinterpret_cast<LPNMUPDOWN>(lParam);
		const int delta = (pnmUpDown->iDelta) * m_step;

		SendMessage(m_hCtl, UDM_SETPOS32, 0, static_cast<LPARAM>(pnmUpDown->iPos + delta));
		m_value = pnmUpDown->iPos + delta;
		pnmUpDown->iDelta = 0;
	}
}

} // namespace ctl