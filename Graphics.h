#pragma once
#include "win.h"
#include <d3d11.h>
#include <wrl.h>
#include <d3dcompiler.h>
#include <iterator>
#include <cmath>
#include <DirectXMath.h>
#include <memory>
#include <random>
#include "Error.h"



class Graphics
{
	friend class BacePipeLine;
	friend class NibWin;
	friend class Texture;
	friend class PipeLine;
	friend class Texture;
	friend class FaceCulling;

public:
	Graphics(HWND hWnd, int width, int height);
	~Graphics() = default;
	void EndFrame();
	void SetCBufferColor(float r, float g, float b, float a) noexcept;
	void ClearDepthBuffer();
	
protected:
	
	
	DirectX::XMMATRIX projection;
	Microsoft::WRL::ComPtr<ID3D11Device> pDevice = nullptr;
	Microsoft::WRL::ComPtr<IDXGISwapChain> pSwap = nullptr;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> pContext = nullptr;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> pTarget = nullptr;
	Microsoft::WRL::ComPtr<ID3D11DepthStencilView> pDSV = nullptr;
};