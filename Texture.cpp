#include "Texture.h"


Texture::Texture()
	:ResourceView(nullptr), Sampler(nullptr)
{
}

Texture::~Texture()
{
}


void Texture::Load(char* name, int textnum)
{
	stbi_set_flip_vertically_on_load(true);
	int width, height, channels;
	unsigned char* data = stbi_load(name, &width, &height, &channels, 4); // 4 = force RGBA

	if (!data) {
		// handle error
		MessageBoxA(nullptr, "failed to load texture", "texture loading Error", MB_OK | MB_ICONERROR);
	}

	D3D11_TEXTURE2D_DESC desc = {};
	desc.Width = width;
	desc.Height = height;
	desc.MipLevels = 1;
	desc.ArraySize = 1;
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	desc.SampleDesc.Count = 1;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
	desc.CPUAccessFlags = 0;
	desc.MiscFlags = 0;

	D3D11_SUBRESOURCE_DATA initData = {};
	initData.pSysMem = data;
	initData.SysMemPitch = width * 4; // 4 bytes per pixel (RGBA)

	ID3D11Texture2D* texture = nullptr;
	
	HRESULT hr = (*Gfx).pDevice->CreateTexture2D(&desc, &initData, &texture);
	if (FAILED(hr)) {
		MessageBoxA(nullptr, "failed to create texture", "texture creation Error", MB_OK | MB_ICONERROR);
		stbi_image_free(data);
		return;
	}


	ID3D11ShaderResourceView* textureView = nullptr;
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc = {};
	srvDesc.Format = desc.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = desc.MipLevels;

	(*Gfx).pDevice->CreateShaderResourceView(texture, &srvDesc, &textureView);
	texture->Release();
	ResourceView[textnum] = textureView;

	D3D11_SAMPLER_DESC sampDesc = {};
	sampDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
	sampDesc.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampDesc.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampDesc.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
	sampDesc.MinLOD = 0;
	sampDesc.MaxLOD = D3D11_FLOAT32_MAX;

	ID3D11SamplerState* sampler = nullptr;
	(*Gfx).pDevice->CreateSamplerState(&sampDesc, &sampler);
	Sampler[textnum] = sampler;
	stbi_image_free(data);
	numberOfTextures++;
}

