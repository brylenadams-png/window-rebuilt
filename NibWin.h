#pragma once
#include "win.h"
#include "Keyboard.h"
#include "Mouse.h"
#include "Player.h"
#include "Graphics.h"
#include "PipeLine.h"  
#include "texture.h"
#include "BackgroundPipeline.h"
#include <optional>
#include <memory>
#include <string>
#include <locale>
#include <codecvt>
#include <sstream>
#include <vector>
#include "SimpleCulledMesher.h"






class NibWin
{
private:
	class NibWinClass 
	{
	public:
		static LPCWSTR GetName() noexcept;
		static HINSTANCE GetInstance() noexcept;
	private:
		NibWinClass() noexcept;
		~NibWinClass();
		NibWinClass(const NibWinClass&) = delete;
		NibWinClass& operator = (const NibWinClass&) = delete;
		static constexpr LPCWSTR wndClassName = L"nitix Direct3D Engine Window";
		static NibWinClass wndClass;
		HINSTANCE hInst;
	};
	
public:
	NibWin( int w, int h, int x, int y, const LPCWSTR name ) noexcept;
	~NibWin();
	NibWin(const NibWin&) = delete;
	NibWin& operator = (const NibWin&) = delete;
	void Draw();
	void SetTitle(const LPCWSTR title);
	Graphics& Gfx();
	static std::optional<int> ProcessMessages();

private:
	static LRESULT CALLBACK HandleMsgSetup(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
	static LRESULT CALLBACK HandleMsgThunk(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;
	LRESULT HandleMsg(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) noexcept;

public:
	Player player;
	Keyboard keyboard;
	Mouse mouse;
	PipeLine pipeline;
	BackgroundPipeline bgPipeline;
	Texture texture;
	SimpleCulledMesher MesherChunk;
private:


	int width;
	int height;
	HWND hWnd;
	std::unique_ptr<Graphics> pGfx;

};

