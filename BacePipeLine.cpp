#include "BacePipeLine.h"

Graphics* BacePipeLine::G = nullptr;

void BacePipeLine::Bind()
{
	return;
}

void BacePipeLine::SetGFX(Graphics* graphics)
{
	BacePipeLine::G = graphics;
}

ID3D11DeviceContext* BacePipeLine::GetContext()
{
	return G->pContext.Get();
}

ID3D11Device* BacePipeLine::GetDevice()
{
	return G->pDevice.Get();
}

