#pragma once
#include "SimpleCulledMesher.h"
#include "VertexBuffer.h"  
#include "IndexBuffer.h"  
#include "ConstBuffer.h"  
#include "Shaders.h"  
#include "Graphics.h"
#include <vector>
#include <d3d11.h>
#include <wrl.h>
#include <string>
#include "Texture.h"
#include "Chunk.h"
#include "Player.h"




class PipeLine {

public:
	PipeLine(Player& player);
	~PipeLine();
	void Bind(Texture* texture, int chunk);
	void Draw(int chunk);
	void SetVB(const Vertex* Vertices, int VertexCount,  int chunk) { VB[chunk].SetBuffer(Vertices, VertexCount); }
	void SetIB(const unsigned short* Indices, int IndexCount, int chunk) { IB[chunk].SetBuffer(Indices, IndexCount); indicecount[chunk] = IndexCount; }
	void SetShaders(LPCWSTR VertexShader, LPCWSTR PixelShader, LPCWSTR GeometryShader) { S.MakeShaders(VertexShader, PixelShader, GeometryShader); }
	void SetGFX(Graphics* gfx);
private:
	Graphics* Gfx() { return G; }
	Graphics* G;

	Texture* textures = nullptr;

	int* indicecount = nullptr;
	Player* player;
	VertexBuffer* VB = nullptr;
	IndexBuffer* IB = nullptr;
	ConstBuffer CB;
	Shaders S;
protected:

};