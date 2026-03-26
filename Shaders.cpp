#include "Shaders.h"
#include "shadererror.h"
Shaders::Shaders()
{

}

void Shaders::MakeShaders(LPCWSTR VertexShader, LPCWSTR PixelShader, LPCWSTR GeometryShader)
{
	
	if (VertexShader != nullptr) {
		D3DReadFileToBlob(VertexShader, &VBlob);
		GetDevice()->CreateVertexShader(VBlob->GetBufferPointer(), VBlob->GetBufferSize(), nullptr, &pVertexShader);
		//VBlob->Release();
	}
	if (PixelShader != nullptr) {
		D3DReadFileToBlob(PixelShader, &PBlob);
		GetDevice()->CreatePixelShader(PBlob->GetBufferPointer(), PBlob->GetBufferSize(), nullptr, &pPixelShader);
		PBlob->Release();
	}
	if (GeometryShader != nullptr) {
		D3DReadFileToBlob(GeometryShader, &GBlob);
		GetDevice()->CreateGeometryShader(GBlob->GetBufferPointer(), GBlob->GetBufferSize(), nullptr, &pGeometryShader);
		GBlob->Release();
	}

	std::string error = HLSLErrorChecker::CheckShader(L"VertexShader.hlsl", "main", "vs_5_0");
	if (!error.empty())
	{
		MessageBoxA(nullptr, error.c_str(), "Shader Compilation Error", MB_OK | MB_ICONERROR);
	}
	error = HLSLErrorChecker::CheckShader(L"PixelShader.hlsl", "main", "ps_5_0");
	if (!error.empty())
	{
		MessageBoxA(nullptr, error.c_str(), "Shader Compilation Error", MB_OK | MB_ICONERROR);
	}
	error = HLSLErrorChecker::CheckShader(L"GeometryShader.hlsl", "main", "gs_5_0");
	if (!error.empty())
	{
		MessageBoxA(nullptr, error.c_str(), "Shader Compilation Error", MB_OK | MB_ICONERROR);
	}

	
	
	// Fix for E0146: too many initializer values
	// Use an array instead of a braced initializer list for `ied`
	ied[0] = { "Position", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 };
	ied[1] = { "Type", 0, DXGI_FORMAT_R32_FLOAT, 0, D3D11_APPEND_ALIGNED_ELEMENT, D3D11_INPUT_PER_VERTEX_DATA, 0 };
	GetDevice()->CreateInputLayout(ied, 2, (VBlob)->GetBufferPointer(), (VBlob)->GetBufferSize(), &pInputLayout);
}

void Shaders::Bind()
{
   GetContext()->VSSetShader(pVertexShader.Get(), nullptr, 0);
   GetContext()->PSSetShader(pPixelShader.Get(), nullptr, 0);
   GetContext()->GSSetShader(pGeometryShader.Get(), nullptr, 0);
   GetContext()->IASetInputLayout(pInputLayout.Get());
   GetContext()->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY::D3D10_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
}