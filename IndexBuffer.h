#pragma once

#include "BacePipeLine.h"


class IndexBuffer : public BacePipeLine {


public:
	IndexBuffer();
	void SetBuffer(const unsigned short* Indices, int num);
	void Bind() override;

private:
	Microsoft::WRL::ComPtr<ID3D11Buffer> pIndexBuffer;
};

