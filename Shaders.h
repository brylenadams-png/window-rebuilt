#pragma once
#include "BacePipeLine.h"



class Shaders : public BacePipeLine {

public:
	Shaders();

	void MakeShaders(LPCWSTR VertexShader, LPCWSTR PixelShader, LPCWSTR GeometryShader);

	void Bind() override;
	ID3DBlob* VBlob;
	ID3DBlob* PBlob;
	ID3DBlob* GBlob;
private:

	D3D11_INPUT_ELEMENT_DESC ied[2];
	Microsoft::WRL::ComPtr<ID3D11PixelShader> pPixelShader;
	Microsoft::WRL::ComPtr<ID3D11VertexShader> pVertexShader;
	Microsoft::WRL::ComPtr<ID3D11GeometryShader> pGeometryShader;
	Microsoft::WRL::ComPtr<ID3D11InputLayout> pInputLayout;
};