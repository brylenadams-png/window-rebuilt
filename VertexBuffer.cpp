#include "VertexBuffer.h"


VertexBuffer::VertexBuffer()
	:offset(0),stride(0)
{
	
}

VertexBuffer::VertexBuffer(Graphics* G)
{
	VertexBuffer::SetGFX(G);
	offset = 0;
	stride = 0;
}

void VertexBuffer::SetBuffer(const Vertex* Vertices, int num)
{
	D3D11_BUFFER_DESC bd = {};
	bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	bd.Usage = D3D11_USAGE_DEFAULT;
	bd.CPUAccessFlags = 0;
	bd.MiscFlags = 0;
	bd.ByteWidth = UINT(sizeof(Vertex) * num);
	bd.StructureByteStride = sizeof(Vertex);

	D3D11_SUBRESOURCE_DATA sd = {};
	sd.pSysMem = Vertices;

	
	GetDevice()->CreateBuffer(&bd, &sd, pVertexBuffer.GetAddressOf());

	VertexBuffer::stride = sizeof(Vertex);
	VertexBuffer::offset = 0;

}

void VertexBuffer::Bind()
{
	GetContext()->IASetVertexBuffers(0, 1, pVertexBuffer.GetAddressOf(), &stride, &offset);
	
}
