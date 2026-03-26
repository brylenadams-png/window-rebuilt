#include "PipeLine.h"
#include "VertexBuffer.h"
#include "Texture.h"

#define ARRAY_SIZE(arr) (sizeof(arr) / sizeof((arr)[0]))



PipeLine::PipeLine(Player& player)
	: player(&player), indicecount(0), G(nullptr)
{
	indicecount = new int[16 * 16 * 16] {};
	VB = new VertexBuffer[16 * 16 * 16];
	IB = new IndexBuffer[16 * 16 * 16];
}
PipeLine::~PipeLine()
{
	delete[] indicecount;
	delete[] VB;
	delete[] IB;
}

void PipeLine::Bind(Texture* texture, int chunk)
{
	if (texture != nullptr) {
		for (int i = 0; i < (*texture).numberOfTextures; i++) {
			Gfx()->pContext->PSSetShaderResources(i, 1, (*texture).ResourceView[i].GetAddressOf());
			Gfx()->pContext->PSSetSamplers(i, 1, (*texture).Sampler[i].GetAddressOf());
		}
	}
	VB[chunk].Bind();
	IB[chunk].Bind();
	CB.chunk = chunk;
	CB.Bind();
	S.Bind();
}

void PipeLine::Draw(int chunk)
{

	//MessageBoxA(nullptr, "hi"+indicecount, "Shader Compilation Error", MB_OK | MB_ICONERROR);
	Gfx()->pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	Gfx()->pContext->DrawIndexed(indicecount[chunk], 0, 0);
}

void PipeLine::SetGFX(Graphics* gfx)
{
	G = gfx;
	VertexBuffer::SetGFX(gfx);
	CB.SetPlayer(player);
	CB.MakeBuffer();
}


