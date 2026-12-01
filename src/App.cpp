#include <Windowsx.h>
#include "App.h"
#include "LifeGame.h"
#include "D2DRenderer.h"
#include "PatternLoader.h"

App::App(HINSTANCE hInstance) :
	m_hInstance(hInstance)
{
	PatternLoader pl;

	m_patterns = pl.Load(L"patterns");
}

App::~App() = default;

void App::Initialize(int nCmdShow)
{
	// ウィンドウクラスの登録
	WNDCLASSW wc = {};

	wc.style = CS_HREDRAW | CS_VREDRAW;
	wc.lpfnWndProc = App::WndProc;
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = m_hInstance;
	wc.hIcon = nullptr;
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
	wc.hbrBackground = nullptr;
	wc.lpszMenuName = nullptr;
	wc.lpszClassName = L"Life Game";

	RegisterClass(&wc);

	// ウィンドウのサイズを調整
	const int clientWidth = 700 + 30 + 12 + 16;
	const int clientHeight = 700 + 30 + 12 + 16;

	RECT rc = { 0, 0, clientWidth, clientHeight };

	AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, FALSE);

	// ウィンドウの作成
	m_hwnd = CreateWindowW(
		L"Life Game",
		L"Life Game",
		(WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN) & ~(WS_THICKFRAME | WS_MAXIMIZEBOX),	// ウィンドウのサイズ変更と最大化を無効化
		CW_USEDEFAULT, CW_USEDEFAULT, rc.right - rc.left, rc.bottom - rc.top,
		nullptr,
		nullptr,
		m_hInstance,
		this
	);

	if (m_hwnd == nullptr) return;

	// 子コントロールの作成
	// 開始/停止ボタン
	m_hBtnToggleRun = CreateWindow(
		L"BUTTON",
		L"開始",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
		16,
		712,
		120,
		30,
		m_hwnd,
		reinterpret_cast<HMENU>(ControlId::kBtnToggleRun),
		m_hInstance,
		nullptr);

	// クリアボタン
	m_hBtnClear = CreateWindow(
		L"BUTTON",
		L"クリア",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
		148,
		712,
		120,
		30,
		m_hwnd,
		reinterpret_cast<HMENU>(ControlId::kBtnClear),
		m_hInstance,
		nullptr);

	// 世代交代間隔のラベル
	HWND m_hLblGenerationInterval = CreateWindow(
		L"STATIC",
		L"世代交代間隔 (ms):",
		WS_VISIBLE | WS_CHILD,
		280,
		717,
		150,
		20,
		m_hwnd,
		nullptr,
		m_hInstance,
		nullptr);

	// コモンコントロールの初期化
	m_icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
	m_icex.dwICC = ICC_UPDOWN_CLASS;
	InitCommonControlsEx(&m_icex);

	// 世代交代間隔のアップダウン
	m_upDnGenInterval.Create(m_hwnd, 430, 712, 80, 30);

	// 上下左右を繋ぐボタン
	m_hChkWrap = CreateWindowEx(
		0,
		L"BUTTON",
		L"上下左右を繋ぐ",
		WS_CHILD | WS_VISIBLE | WS_TABSTOP | BS_AUTOCHECKBOX,
		542,
		717,
		150,
		20,
		m_hwnd,
		reinterpret_cast<HMENU>(ControlId::kChkWrap),
		m_hInstance,
		nullptr);

	// サイドバーボタン
	m_hBtnSidebar = CreateWindow(
		L"BUTTON",
		L"＞",
		WS_TABSTOP | WS_VISIBLE | WS_CHILD | BS_DEFPUSHBUTTON,
		716,
		16,
		30,
		30,
		m_hwnd,
		reinterpret_cast<HMENU>(ControlId::kBtnSidebar),
		m_hInstance,
		nullptr);

	// パターンラベル
	HWND hLblPattern = CreateWindow(
		L"STATIC",
		L"パターン:",
		WS_VISIBLE | WS_CHILD,
		760,
		20,
		100,
		20,
		m_hwnd,
		nullptr,
		m_hInstance,
		nullptr);

	// パターンリストビュー
	m_listViewPattern.Create(m_hwnd, 760, 50, 220, 400);
	m_listViewPattern.AddColumn(0, L"パターン名", 100);
	m_listViewPattern.AddColumn(1, L"タイプ", 70);
	m_listViewPattern.AddColumn(2, L"周期", 50);

	for (auto& pattern : m_patterns)
	{
		m_listViewPattern.AddRow(pattern.ToRowStrings());
	}

	// レンダラーとライフゲームの初期化
	m_renderer = std::make_unique<D2DRenderer>(m_hwnd);
	m_renderer->Initialize();

	m_lifeGame = std::unique_ptr<LifeGame>(new LifeGame());
	m_lifeGame->Initialize();

	// ウィンドウの表示
	ShowWindow(m_hwnd, nCmdShow);
	UpdateWindow(m_hwnd);
}

void App::RunMessageLoop()
{
	MSG msg = {};

	while (GetMessage(&msg, nullptr, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessage(&msg);
	}
}

void App::OnRender()
{
	if (!m_renderer || !m_lifeGame) return;

	m_renderer->Render(*m_lifeGame);
}

void App::OnSize(UINT width, UINT height)
{
	if (!m_renderer) return;

	m_renderer->Resize(width, height);
}

void App::OnToggleRun()
{
	if (!m_lifeGame) return;

	if (m_isRunning)
	{
		// タイマー停止
		KillTimer(m_hwnd, kTimerIdGeneration);

		// 世代更新 UI をアクティブ
		m_upDnGenInterval.Enable();

		// 上下左右を繋ぐボタンをアクティブ
		EnableWindow(m_hChkWrap, true);

		// パターン UI をアクティブ
		m_listViewPattern.Enable();

		// ボタンテキスト変更
		SetWindowText(m_hBtnToggleRun, L"開始");
	}
	else
	{
		// 世代更新 UI をインアクティブ（同時に入力内容を確定）
		m_upDnGenInterval.Disable();
		m_upDnGenInterval.ClampInput();

		// 上下左右を繋ぐボタンをインアクティブ
		EnableWindow(m_hChkWrap, false);

		// パターン UI をインアクティブ
		m_listViewPattern.Disable();

		// ボタンテキスト変更
		SetWindowText(m_hBtnToggleRun, L"停止");

		// タイマー開始
		SetTimer(m_hwnd, kTimerIdGeneration, GetInterval(), nullptr);
	}

	m_isRunning = !m_isRunning;
}

void App::OnClear()
{
	if (!m_lifeGame) return;

	// ゲーム停止
	m_isRunning = false;

	// 世代更新 UI をアクティブ
	m_upDnGenInterval.Enable();

	// 上下左右を繋ぐボタンをアクティブ
	EnableWindow(m_hChkWrap, true);

	// パターン UI をアクティブ
	m_listViewPattern.Enable();

	// ボタンテキスト変更
	SetWindowText(m_hBtnToggleRun, L"開始");

	// 盤面クリア
	m_lifeGame->Clear();
}

void App::OnSidebarToggle()
{
	if (!m_hwnd) return;

	m_isSidebarVisible = !m_isSidebarVisible;
	SetWindowText(m_hBtnSidebar, m_isSidebarVisible ? L"＜" : L"＞");

	// ウィンドウのサイズを調整
	constexpr int sidebarWidth = 250;

	const int baseClientWidth = 700 /* 盤面幅 */ + 30 + 12 + 16;
	const int baseClientHeight = 700 /* 盤面幅 */ + 30 + 12 + 16;
	const int targetClientWidth = baseClientWidth + (m_isSidebarVisible ? sidebarWidth : 0);

	RECT clientRect = { 0, 0, targetClientWidth, baseClientHeight };
	AdjustWindowRect(&clientRect, WS_OVERLAPPEDWINDOW, FALSE);

	RECT currentWindowRect = {};
	GetWindowRect(m_hwnd, &currentWindowRect);

	SetWindowPos(
		m_hwnd,
		nullptr,
		currentWindowRect.left, currentWindowRect.top,
		clientRect.right - clientRect.left, clientRect.bottom - clientRect.top,
		SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE
	);
}

void App::OnEditGrid(LPARAM lParam, bool aliveFlg)
{
	const size_t x = static_cast<size_t>(GET_X_LPARAM(lParam) / D2DRenderer::CELL_SIZE);
	const size_t y = static_cast<size_t>(GET_Y_LPARAM(lParam) / D2DRenderer::CELL_SIZE);
	Cell cell = { aliveFlg };
	auto cells = std::vector<std::vector<Cell>>({ { cell } });

	m_lifeGame->UpdateCells(cells, x, y);
}

LRESULT CALLBACK App::WndProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	if (uMsg == WM_CREATE)
	{
		auto* pcs = reinterpret_cast<LPCREATESTRUCTW>(lParam);
		auto* app = static_cast<App*>(pcs->lpCreateParams);

		SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(app));

		return 0;
	}

	auto* pApp = reinterpret_cast<App*>(static_cast<LONG_PTR>(GetWindowLongPtr(hwnd, GWLP_USERDATA)));

	switch (uMsg)
	{
	case WM_TIMER:
	{
		if (wParam == kTimerIdGeneration && pApp && pApp->m_lifeGame)
		{
			pApp->m_lifeGame->Update();
			InvalidateRect(hwnd, nullptr, FALSE);
		}
	}
		return 0;

	case WM_PAINT:
		if (pApp) pApp->OnRender();
		ValidateRect(hwnd, nullptr);

		return 0;

	case WM_SIZE:
	{
		UINT width = LOWORD(lParam);
		UINT height = HIWORD(lParam);

		if (pApp) pApp->OnSize(width, height);
	}
		return 0;

	case WM_DISPLAYCHANGE:
		InvalidateRect(hwnd, nullptr, FALSE);

		return 0;

	case WM_COMMAND:
		if (pApp)
		{
			int controlId = LOWORD(wParam);

			switch (controlId)
			{
			case ControlId::kBtnToggleRun:
				pApp->OnToggleRun();
				break;

			case ControlId::kBtnClear:
				pApp->OnClear();
				break;

			case ControlId::kBtnSidebar:
				pApp->OnSidebarToggle();
				break;

			case ControlId::kChkWrap:
				if (HIWORD(wParam) == BN_CLICKED)
				{
					pApp->m_lifeGame->SetWrapFlg(
						SendMessage(pApp->m_hChkWrap, BM_GETCHECK, 0, 0) == BST_CHECKED
					);
				}
				break;

			default:
				break;
			}
		}

		InvalidateRect(hwnd, nullptr, FALSE);

		return 0;

	case WM_NOTIFY:
		if (pApp)
		{
			// アップダウンコントロールの処理
			pApp->m_upDnGenInterval.OnNotify(lParam);

			// パターンリストコントロールの処理
			int patternIndex = pApp->m_listViewPattern.OnNotify(lParam);

			if (patternIndex >= 0 && patternIndex < static_cast<int>(pApp->m_patterns.size()))
			{
				pApp->OnClear();
				pApp->m_lifeGame->UpdateCells(
					pApp->m_patterns[static_cast<size_t>(patternIndex)].cells
				);
				InvalidateRect(hwnd, nullptr, FALSE);
			}
		}
		return 0;

	case WM_LBUTTONDOWN:
	case WM_RBUTTONDOWN:
	{
		if (!pApp || pApp->m_isRunning) break;

		pApp->OnEditGrid(lParam, uMsg == WM_LBUTTONDOWN);
		InvalidateRect(hwnd, nullptr, FALSE);
	}
		return 0;

	case WM_MOUSEMOVE:
	{
		if (!pApp || pApp->m_isRunning) break;

		if ((wParam & MK_LBUTTON) != 0) pApp->OnEditGrid(lParam, true);
		else if ((wParam & MK_RBUTTON) != 0) pApp->OnEditGrid(lParam, false);
		InvalidateRect(hwnd, nullptr, FALSE);
	}
		return 0;

	case WM_DESTROY:
		KillTimer(hwnd, kTimerIdGeneration);
		PostQuitMessage(0);

		return 0;

	default:
		return DefWindowProc(hwnd, uMsg, wParam, lParam);
	}
}
