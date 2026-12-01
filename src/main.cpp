#include <windows.h>
#include "App.h"
#include "D2DRenderer.h"

// エントリーポイント
int WINAPI wWinMain(_In_ HINSTANCE hInstance,
					_In_opt_ HINSTANCE hPrevInstance,
					_In_ LPWSTR lpCmdLine,
					_In_ int nShowCmd)
{
	UNREFERENCED_PARAMETER(hPrevInstance);
	UNREFERENCED_PARAMETER(lpCmdLine);

	App app(hInstance);
	app.Initialize(nShowCmd);
	app.RunMessageLoop();

	return 0;
}