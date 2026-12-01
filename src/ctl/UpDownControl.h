#pragma once

#include <Windows.h>
#include <CommCtrl.h>

namespace ctl
{

class UpDownControl
{
public:
	UpDownControl(int initialValue, int minValue, int maxValue, int step);
	~UpDownControl() = default;

	void Create(HWND parent, int x, int y, int width, int height);
	void Enable() const { EnableWindow(m_hCtl, true); EnableWindow(m_hBuddy, true); }
	void Disable() const { EnableWindow(m_hCtl, false); EnableWindow(m_hBuddy, false); }

	void ClampInput();
	int GetValue() const { return m_value; }

	void OnNotify(LPARAM lParam);

private:
	HWND m_hCtl = nullptr;
	HWND m_hBuddy = nullptr;

	int m_value;
	int m_minValue;
	int m_maxValue;
	int m_step;
};

} // namespace ctl