#pragma once
#include <windows.h>
#include <commctrl.h>
#include <memory>
#include "ctl/UpDownControl.h"
#include "ctl/ListViewControl.h"
#include "Pattern.h"

class LifeGame;
class D2DRenderer;

/// <summary>
/// コントロールの ID。
/// CreateWindow の第 9 引数（HMENU）に渡すため、64bit（8バイト）に揃えて __int64 を採用。
/// </summary>
namespace ControlId
{
	inline constexpr __int64 kBtnToggleRun	= 1001;
	inline constexpr __int64 kBtnClear		= 1002;
	inline constexpr __int64 kBtnSidebar	= 1003;
	inline constexpr __int64 kChkWrap		= 1004;
}

/// <summary>
/// アプリケーションクラス
/// </summary>
class App
{
public:
	App(HINSTANCE hInstance);
	~App();

	void Initialize(int nCmdShow);
	void RunMessageLoop();

private:
	HINSTANCE m_hInstance;				// アプリのインスタンス
	INITCOMMONCONTROLSEX m_icex = { };

	HWND m_hwnd = nullptr;				// ウィンドウのハンドル

	HWND m_hBtnToggleRun = nullptr;		// 開始/停止ボタンのハンドル
	HWND m_hBtnClear = nullptr;			// クリアボタンのハンドル

	HWND m_hChkWrap = nullptr;			// 上下左右を繋ぐボタンのハンドル
	
	HWND m_hBtnSidebar = nullptr;		// サイドバーボタンのハンドル
	bool m_isSidebarVisible = false;	// サイドバー展開中かどうかのフラグ

	static constexpr UINT_PTR kTimerIdGeneration = 1;								// 世代更新タイマー定数
	ctl::UpDownControl m_upDnGenInterval = ctl::UpDownControl(200, 30, 1000, 10);	// 世代更新速度調節用コントロール

	ctl::ListViewControl m_listViewPattern = ctl::ListViewControl();	// パターンリストビューコントロール
	std::vector<Pattern> m_patterns = std::vector<Pattern>();			// パターンリスト

	bool m_isRunning = false;				// LifeGame が実行中かどうかのフラグ
	std::unique_ptr<LifeGame> m_lifeGame;	// LifeGame 本体への参照

	std::unique_ptr<D2DRenderer> m_renderer;	// Direct2D 描画本体への参照

	void OnRender();
	void OnSize(UINT width, UINT height);
	void OnToggleRun();
	void OnClear();
	void OnSidebarToggle();
	void OnEditGrid(LPARAM lParam, bool aliveFlg);

	int GetInterval() const { return m_upDnGenInterval.GetValue(); }

	static LRESULT CALLBACK WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam); // return 0
};