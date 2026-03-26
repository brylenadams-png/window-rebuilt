#pragma once
#include "BacePipeLine.h"

struct Vertex
{
	float x;
	float y;
	float z;

	float type;

};
class VertexBuffer : public BacePipeLine {


public:
	VertexBuffer();
	VertexBuffer(Graphics* G);
	void SetBuffer(const Vertex* Vertices, int num);
	void Bind() override;

private:
	UINT stride;
	UINT offset;
	Microsoft::WRL::ComPtr<ID3D11Buffer> pVertexBuffer;
};

