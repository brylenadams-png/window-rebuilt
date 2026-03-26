#include "IndexBuffer.h"


IndexBuffer::IndexBuffer()
{
}

void IndexBuffer::SetBuffer(const unsigned short* Indices, int num)
{
	
	D3D11_BUFFER_DESC ibd = {};
	ibd.BindFlags = D3D11_BIND_INDEX_BUFFER;
	ibd.Usage = D3D11_USAGE_DEFAULT;
	ibd.CPUAccessFlags = 0;
	ibd.MiscFlags = 0;
	ibd.ByteWidth = (size_t)num * sizeof(unsigned short);
	ibd.StructureByteStride = sizeof(unsigned short);

	D3D11_SUBRESOURCE_DATA isd = {};
	isd.pSysMem = Indices;

	GetDevice()->CreateBuffer(&ibd, &isd, &pIndexBuffer);

	
}

void IndexBuffer::Bind()
{
	GetContext()->IASetIndexBuffer(pIndexBuffer.Get(), DXGI_FORMAT_R16_UINT, 0);

}
