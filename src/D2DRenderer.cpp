#include "D2DRenderer.h"
#include "LifeGame.h"

D2DRenderer::D2DRenderer(HWND hwnd) : 
	m_hwnd(hwnd)
{}

D2DRenderer::~D2DRenderer() = default;

void D2DRenderer::Initialize()
{
	HRESULT hr = S_OK;

	// Direct2D ファクトリーを作成する
#if defined(_DEBUG) || defined(DEBUG)
	D2D1_FACTORY_OPTIONS options{ };
	options.debugLevel = D2D1_DEBUG_LEVEL_INFORMATION;

	hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, options, m_factory.GetAddressOf());
#else
	hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, m_factory.GetAddressOf());
#endif

	if (FAILED(hr))
	{
		return;
	}

	CreateDeviceResources();
}

void D2DRenderer::Render(const LifeGame& game)
{
	HRESULT hr = S_OK;

	hr = CreateDeviceResources();

	if (FAILED(hr))
	{
		return;
	}

	// 描画を開始する（画面クリア）
	m_renderTarget->BeginDraw();
	m_renderTarget->SetTransform(D2D1::Matrix3x2F::Identity());
	m_renderTarget->Clear(D2D1::ColorF(D2D1::ColorF::White));

	// 描画領域のサイズを取得する
	D2D1_SIZE_F rtSize = m_renderTarget->GetSize();

	// 全セルを描画する
	for (size_t y = 0; y < LifeGame::GRID_SIZE; ++y)
	{
		for (size_t x = 0; x < LifeGame::GRID_SIZE; ++x)
		{
			D2D1_RECT_F cellRect = D2D1::RectF(
				static_cast<FLOAT>(x * CELL_SIZE),
				static_cast<FLOAT>(y * CELL_SIZE),
				static_cast<FLOAT>((x + 1) * CELL_SIZE),
				static_cast<FLOAT>((y + 1) * CELL_SIZE)
			);

			m_renderTarget->DrawRectangle(&cellRect, m_cellStrokeBrush.Get());

			// セルが生きている場合は塗りつぶす
			if (game.grid[y][x].isAlive)
			{
				m_renderTarget->FillRectangle(&cellRect, m_cellFillBrush.Get());
			}
		}
	}

	// 描画を終了する
	hr = m_renderTarget->EndDraw();

	// デバイスが失われた場合、レンダーターゲットを破棄する
	if (hr == D2DERR_RECREATE_TARGET)
	{
		hr = S_OK;
		DiscardDeviceResources();
	}
}

void D2DRenderer::Resize(UINT width, UINT height)
{
	if (m_renderTarget) m_renderTarget->Resize(D2D1::SizeU(width, height));
}

HRESULT D2DRenderer::CreateDeviceResources()
{
	HRESULT hr = S_OK;

	if (!m_renderTarget)
	{
		RECT rc;
		GetClientRect(m_hwnd, &rc);

		// Direct2D レンダーターゲットを作成する
		hr = m_factory->CreateHwndRenderTarget(
			D2D1::RenderTargetProperties(),
			D2D1::HwndRenderTargetProperties(
				m_hwnd,
				D2D1::SizeU(
					rc.right - rc.left,
					rc.bottom - rc.top)
			),
			m_renderTarget.GetAddressOf()
		);

		if (FAILED(hr))
		{
			return hr;
		}

		// セルのストロークブラシを作成する
		hr = m_renderTarget.Get()->CreateSolidColorBrush(
			D2D1::ColorF(D2D1::ColorF::DarkGray),
			m_cellStrokeBrush.GetAddressOf()
		);

		if (FAILED(hr))
		{
			return hr;
		}

		// セルの塗りつぶしブラシを作成する
		hr = m_renderTarget.Get()->CreateSolidColorBrush(
			D2D1::ColorF(D2D1::ColorF::Black),
			m_cellFillBrush.GetAddressOf()
		);

		if (FAILED(hr))
		{
			return hr;
		}
	}

	return hr;
}

void D2DRenderer::DiscardDeviceResources()
{
	m_cellFillBrush.Reset();
	m_cellStrokeBrush.Reset();
	m_renderTarget.Reset();
}
