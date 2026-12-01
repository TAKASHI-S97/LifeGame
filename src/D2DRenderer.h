#pragma once
#include <d2d1.h>
#include <wrl/client.h>

class LifeGame;

class D2DRenderer
{
public:
	D2DRenderer(HWND hwnd);
	~D2DRenderer();

	void Initialize();
	void Render(const LifeGame& game);
	void Resize(UINT width, UINT height);

	static constexpr short CELL_SIZE = 10;							// セルのサイズ（ピクセル）

private:
	HWND m_hwnd;

	Microsoft::WRL::ComPtr<ID2D1Factory> m_factory;
	Microsoft::WRL::ComPtr<ID2D1HwndRenderTarget> m_renderTarget;

	Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> m_cellStrokeBrush;	// セルの枠線色
	Microsoft::WRL::ComPtr<ID2D1SolidColorBrush> m_cellFillBrush;	// セルの塗りつぶし色

	HRESULT CreateDeviceResources();
	void DiscardDeviceResources();
};