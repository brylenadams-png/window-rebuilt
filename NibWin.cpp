#include <windows.h>
#include "NibWin.h"
#include "Player.h"
#include "Texture.h"
#include <chrono>
#include "resource3.h"
#pragma comment(lib, "User32.lib")

NibWin::NibWinClass NibWin::NibWinClass::wndClass;


LPCWSTR NibWin::NibWinClass::GetName() noexcept
{
	return wndClassName;
}

HINSTANCE NibWin::NibWinClass::GetInstance() noexcept
{
	return wndClass.hInst;
}

NibWin::NibWinClass::NibWinClass() noexcept
	:
	hInst( GetModuleHandle(nullptr) )
{
	
	WNDCLASSEX wc = { 0 };
	wc.cbSize = sizeof(wc);
	wc.style = CS_OWNDC; // all windows custon id 
	wc.lpfnWndProc = HandleMsgSetup;// handles MSGs
	wc.cbClsExtra = 0;
	wc.cbWndExtra = 0;
	wc.hInstance = GetInstance();
	wc.hIcon = (HICON)(LoadImage(GetInstance(), MAKEINTRESOURCE(IDI_ICON1), IMAGE_ICON, 32, 32, 0));
	wc.hCursor = nullptr;
	wc.hbrBackground = nullptr;
	wc.lpszMenuName = nullptr;
	wc.lpszClassName = GetName();
	wc.hIconSm = (HICON)(LoadImage(GetInstance(), MAKEINTRESOURCE(IDI_ICON1), IMAGE_ICON, 16, 16, 0));
	RegisterClassEx(&wc);

}
NibWin::NibWinClass::~NibWinClass()
{
	UnregisterClass((LPCWSTR)wndClassName, GetInstance());
}
static int GetScreenWidth() { return GetSystemMetrics(SM_CXSCREEN); }
static int GetScreenHeight() { return GetSystemMetrics(SM_CYSCREEN); }
NibWin::NibWin(int w, int h, int x, int y, const LPCWSTR name) noexcept
	:
	width(w == 0 ? GetScreenWidth() : w),
	height(h == 0 ? GetScreenHeight() : h),
	player(),
	pipeline(player)
{
	player.setScreenHeight(height);
	player.setScreenWidth(width);
	player.setKeyboardMouse(&keyboard, &mouse);
	RECT wr;
	wr.left = x;
	wr.right = width + wr.left;
	wr.top = y;
	wr.bottom = height + wr.top;
	
	AdjustWindowRect(&wr, /*WS_OVERLAPPEDWINDOW*/WS_POPUP | WS_SYSMENU, FALSE);

	hWnd = CreateWindow(
		(LPCWSTR)NibWinClass::GetName(), name,
		/*WS_OVERLAPPEDWINDOW*/WS_POPUP | WS_SYSMENU,
		x, y, wr.right - wr.left, wr.bottom - wr.top,
		nullptr, nullptr, NibWinClass::GetInstance(), this
	);
	
	ShowWindow(hWnd, SW_SHOW);
	SetForegroundWindow(hWnd);
	SetFocus(hWnd);

	pGfx = std::make_unique<Graphics>(hWnd, width, height);
	pipeline.SetGFX(pGfx.get());
	bgPipeline.Initialize(pGfx->pDevice.Get(), pGfx->pContext.Get(), &player);
	texture.SetGfx(pGfx.get());
	char* file = (char*)"D:\\projects\\window - rebuilt\\world.bin";
	
	
	chunkArray C;
	C.Allocate(32767);
	for (int i = 0; i < 2; i++) {
		C.GenChunk(0, 0, i, 0);
		MesherChunk.ChunkToMesh(C.GetPointer(0, 0, i, 0), 0 ,0,i,0);
	
		
		pipeline.SetVB(MesherChunk.Vertices.data(), MesherChunk.Vertices.size(), i);
		pipeline.SetIB(MesherChunk.Indices.data(), MesherChunk.Indices.size(), i);
	}
	

	player.setSensitivity(600.0f);

	pipeline.SetShaders(L"VertexShader.cso", L"PixelShader.cso", L"GeometryShader.cso");
	texture.Load((char*)"textures\\hi.png", 0);
	ShowCursor(FALSE);
}
NibWin::~NibWin()
{
	DestroyWindow(hWnd);
}
void NibWin::Draw(){
	bgPipeline.Draw();
	pGfx->ClearDepthBuffer();
	for (int i = 0; i < 2000; i++) {
		pipeline.Bind(&texture, i);
		pipeline.Draw(i);
	}

	
}


void NibWin::SetTitle(const LPCWSTR title)
{
	SetWindowText( hWnd, title);
}

Graphics& NibWin::Gfx()
{
	return *pGfx;
}

std::optional<int> NibWin::ProcessMessages()
{
	MSG msg;
	
	while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE) )
	{

		if (msg.message == WM_QUIT) 
		{
			return (int)msg.wParam;
		}

		TranslateMessage(&msg);
		DispatchMessage(&msg);


	}

	return {};
}


LRESULT WINAPI NibWin::HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{
	if (msg == WM_NCCREATE) 
	{
		const CREATESTRUCTW* const pCreate = reinterpret_cast<CREATESTRUCTW*>(lParam);

		NibWin* const pWnd = static_cast<NibWin*>(pCreate->lpCreateParams);

		SetWindowLongPtr(hWnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pWnd));

		SetWindowLongPtr(hWnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(&NibWin::HandleMsgThunk) );

		return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
	}
	return DefWindowProc(hWnd, msg, wParam, lParam);
}

LRESULT WINAPI NibWin::HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{
	NibWin* const pWnd = reinterpret_cast<NibWin*>(GetWindowLongPtr(hWnd, GWLP_USERDATA));

	return pWnd->HandleMsg(hWnd, msg, wParam, lParam);
}

LRESULT NibWin::HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept
{

	switch (msg)
	{
	case WM_CLOSE:
		PostQuitMessage(0);
		return 0;

		//crear all keys when loss of focus on window
	case WM_KILLFOCUS:
		keyboard.ClearState();
		break;

		//  all keyboard messages
	case WM_KEYDOWN:
	case WM_SYSKEYDOWN:
		if (!(lParam & 0x40000000) || keyboard.AutorepeatIsEnabled())
		{
			keyboard.OnKeyPressed(static_cast<unsigned char>(wParam));
		}
		break;

	case WM_KEYUP:
	case WM_SYSKEYUP:
		keyboard.OnKeyReleased(static_cast<unsigned char>(wParam));
		break;

	case WM_CHAR:
		keyboard.OnChar(static_cast<unsigned char>(wParam));
		break;

		// all mouse messages
	case WM_MOUSEMOVE:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		//mouse.OnMouseMove(pt.x, pt.y);
		if (pt.x >= 0 && pt.x < width && pt.y >= 0 && pt.y < height)
		{
			mouse.OnMouseMove(pt.x, pt.y);
			if (!mouse.IsInWindow())
			{
				SetCapture(hWnd);
				mouse.OnMouseEnter();
			}
		}
		else
		{
			if (wParam & (MK_LBUTTON | MK_RBUTTON))
			{
				mouse.OnMouseMove(pt.x, pt.y);
			}
			else
			{
				ReleaseCapture();
				mouse.OnMouseLeave();
			}
		}
		break;

	}
	case WM_LBUTTONDOWN:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnLeftPressed(pt.x, pt.y);
		break;
	}
	case WM_RBUTTONDOWN:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnRightPressed(pt.x, pt.y);
		break;
	}
	case WM_LBUTTONUP:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnLeftPressed(pt.x, pt.y);
		break;
	}
	case WM_RBUTTONUP:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		mouse.OnRightPressed(pt.x, pt.y);
		break;
	}
	case WM_MOUSEWHEEL:
	{
		const POINTS pt = MAKEPOINTS(lParam);
		if (GET_WHEEL_DELTA_WPARAM(wParam) > 0)
		{
			mouse.OnWheelUp(pt.x, pt.y);
		}
		else if (GET_WHEEL_DELTA_WPARAM(wParam) < 0)
		{
			mouse.OnWheelUp(pt.x, pt.y);
		}
		break;
	}
	}

	return DefWindowProc(hWnd, msg, wParam, lParam);
}

