

#include <d3d11.h>
#include <d3dcompiler.h>
#include <wrl.h>
#include "Player.h"
#include "Graphics.h"
#include <DirectXMath.h>
using namespace Microsoft::WRL;

struct IAD
{
    float x, y, z;
};



class BackgroundPipeline
{
public:
    void Initialize(ID3D11Device* device, ID3D11DeviceContext* context, Player* player)
    {
		this->player = player;
        this->context = context;

        // Fullscreen triangle (no need for quad)
        IAD vertices[] =
        {
            { -1.0f, -1.0f, 0.0f },
            { -1.0f,  3.0f, 0.0f },
            {  3.0f, -1.0f, 0.0f },
           
     
        };

        D3D11_BUFFER_DESC bd = {};
        bd.Usage = D3D11_USAGE_DEFAULT;
        bd.ByteWidth = sizeof(vertices);
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;

        D3D11_SUBRESOURCE_DATA initData = {};
        initData.pSysMem = vertices;

        device->CreateBuffer(&bd, &initData, &vertexBuffer);

        // Compile shaders
        ComPtr<ID3DBlob> vsBlob, psBlob, errorBlob;

        HRESULT hr = D3DReadFileToBlob(L"BGVertexShader.cso", vsBlob.GetAddressOf());
        if (hr < 0)
        {
            MessageBoxA(nullptr, "bg vertex shader", "Shader Compilation Error", MB_OK | MB_ICONERROR);
        }

        hr = device->CreateVertexShader(
            vsBlob->GetBufferPointer(),
            vsBlob->GetBufferSize(),
            nullptr,
            &vertexShader);
        if (hr < 0)
        {
            MessageBoxA(nullptr, "bg vertex shader", "Shader Compilation Error", MB_OK | MB_ICONERROR);
        }


        hr = D3DReadFileToBlob(L"BGPixelShader.cso", psBlob.GetAddressOf());
        if (hr < 0)
        {
            MessageBoxA(nullptr, "bg pixel shader", "Shader Compilation Error", MB_OK | MB_ICONERROR);
        }

        hr = device->CreatePixelShader(
            psBlob->GetBufferPointer(),
            psBlob->GetBufferSize(),
            nullptr,
            &pixelShader);
        if (hr < 0)
        {
            MessageBoxA(nullptr, "bg pixel shader", "Shader Compilation Error", MB_OK | MB_ICONERROR);
        }

        // Input layout
        D3D11_INPUT_ELEMENT_DESC layout[] =
        {
            { "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
        };

        device->CreateInputLayout(layout, ARRAYSIZE(layout),
            vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), &inputLayout);
        D3D11_BUFFER_DESC cbd = {};
        cbd.Usage = D3D11_USAGE_DYNAMIC;
        cbd.ByteWidth = sizeof(BGConstantBuffer);
        cbd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cbd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

        hr = device->CreateBuffer(&cbd, nullptr, &pConstantBuffer);
        if (FAILED(hr))
        {
            MessageBoxA(nullptr, "Failed to create background constant buffer", "Error", MB_OK | MB_ICONERROR);
        }
    }

    void Draw()
    {
        context->VSSetShader(nullptr, nullptr, 0);
        context->PSSetShader(nullptr, nullptr, 0);
        context->GSSetShader(nullptr, nullptr, 0);
        context->HSSetShader(nullptr, nullptr, 0);
        context->DSSetShader(nullptr, nullptr, 0);
        context->CSSetShader(nullptr, nullptr, 0);
        UINT stride = sizeof(IAD);
        UINT offset = 0;
        context->IASetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride, &offset);
        context->IASetInputLayout(inputLayout.Get());
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

        context->VSSetShader(vertexShader.Get(), nullptr, 0);
        context->PSSetShader(pixelShader.Get(), nullptr, 0);


        float aspectRatio = static_cast<float>(player->getScreenWidth()) /
            static_cast<float>(player->getScreenHeight());


        DirectX::XMMATRIX proj =
            //DirectX::XMMatrixRotationZ(player->getYaw()) *
           // DirectX::XMMatrixRotationY(0.0f) *
           // DirectX::XMMatrixTranslation(player->getPositionX(), player->getPositionY(), player->getPositionZ()) * 
            DirectX::XMMatrixRotationY(player->getYaw()) * 
            DirectX::XMMatrixRotationX(player->getPitch());
           //;
           // DirectX::XMMatrixPerspectiveFovLH(3.14159265359f / 1.8f, aspectRatio, .1f, 200000.0f);

        Constant = { XMMatrixTranspose(proj) };

        // Upload to GPU
        D3D11_MAPPED_SUBRESOURCE mappedResource;
        if (SUCCEEDED(context->Map(pConstantBuffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedResource)))
        {
            memcpy(mappedResource.pData, &Constant, sizeof(Constant));
            context->Unmap(pConstantBuffer.Get(), 0);
        }

        context->VSSetConstantBuffers(0, 1, pConstantBuffer.GetAddressOf());

        context->Draw(3, 0); // Fullscreen triangle
        //MessageBoxA(nullptr, "bg pixel shader", "Shader Compilation Error", MB_OK | MB_ICONERROR);
    }

private:
    ID3D11DeviceContext* context = nullptr;

    Player* player;
	struct BGConstantBuffer
	{
		DirectX::XMMATRIX projection;
	} Constant;

    ComPtr<ID3D11Buffer> vertexBuffer;
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11PixelShader> pixelShader;
    ComPtr<ID3D11Buffer> pConstantBuffer;
    ComPtr<ID3D11InputLayout> inputLayout;
};
