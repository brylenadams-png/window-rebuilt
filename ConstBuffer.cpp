#include "ConstBuffer.h"

ConstBuffer::ConstBuffer()

{

	
}

void ConstBuffer::MakeBuffer()
{
	D3D11_BUFFER_DESC cbd = {};
	cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	cbd.Usage = D3D11_USAGE_DYNAMIC;
	cbd.CPUAccessFlags = D3D10_CPU_ACCESS_WRITE;
	cbd.MiscFlags = 0;
	cbd.ByteWidth = sizeof(Constant);
	cbd.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA csd = {};
	csd.pSysMem = &Constant;

	GetDevice()->CreateBuffer(&cbd, &csd, &pConstantBuffer);
}

void ConstBuffer::Bind()
{
    using namespace DirectX;

    // Build matrices
    //XMMATRIX world =
   //     XMMatrixTranslation(player->getPositionX(), player->getPositionY(), player->getPositionZ());

   // XMMATRIX view =

   //     XMMatrixRotationY(player->getYaw()) *
    //    XMMatrixRotationX(player->getPitch());
        //XMMatrixRotationY(12.0f) *
        //XMMatrixRotationX(2.0f)*
        //XMMatrixRotationZ(9.0f);

    float aspectRatio = static_cast<float>(player->getScreenWidth()) /
        static_cast<float>(player->getScreenHeight());

    XMMATRIX proj =
        XMMatrixRotationZ(0.0f) *
        XMMatrixRotationY(0.0f) *
        XMMatrixTranslation(player->getPositionX()  , player->getPositionY() , player->getPositionZ() )*
        XMMatrixRotationY(player->getYaw()) *
        XMMatrixRotationX(player->getPitch())*
        XMMatrixPerspectiveFovLH(3.14159265359f / 1.8f, aspectRatio, .0001f, 20000000.0f);

    Constant = { XMMatrixTranspose(proj) };

    // Upload to GPU
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    if (SUCCEEDED(GetContext()->Map(pConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
    {
        memcpy(mappedResource.pData, &Constant, sizeof(Constant));
        GetContext()->Unmap(pConstantBuffer.Get(), 0);
    }

    GetContext()->VSSetConstantBuffers(0, 1, pConstantBuffer.GetAddressOf());
}

