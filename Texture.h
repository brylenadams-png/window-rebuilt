#pragma once

#include "stb_image.h"
#include <d3d11.h>
#include <wrl.h>
#include "Graphics.h"
#include <string>
#include <vector>
#include <stdexcept>
#include <filesystem>
#include <iostream>
#include "Error.h"
#include "BacePipeLine.h"
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <memory>
#include <array>





class Texture {
	friend class PipeLine;

public:
	Texture();
	~Texture();
	void SetGfx(Graphics* gfx) { Gfx = gfx; }
	void Load(char* name, int slot);

	

private:

	Graphics* Gfx;
	int numberOfTextures = 0;
	Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> ResourceView[10];
	Microsoft::WRL::ComPtr<ID3D11SamplerState> Sampler[10];
};