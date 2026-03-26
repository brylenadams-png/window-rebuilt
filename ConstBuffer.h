#pragma once

#include "BacePipeLine.h"
#include <DirectXMath.h>
#include <wrl.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include "Graphics.h"
#include "Player.h"


struct ConstantBuffer {
	DirectX::XMMATRIX transform;
};

class ConstBuffer : public BacePipeLine {


public:
	ConstBuffer();
	void MakeBuffer();
	void SetPlayer(Player* play) { player = play; }
	void Bind() override;
	int chunk = 0;
private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> pConstantBuffer;
	ConstantBuffer Constant;
	Player* player;
};

