#pragma once

#include "Graphics.h"



class BacePipeLine {
public:
	virtual void Bind();
	virtual ~BacePipeLine() = default;
	static void SetGFX(Graphics* graphics);
protected:
	static ID3D11DeviceContext* GetContext();
	static ID3D11Device* GetDevice();
private:
	static Graphics* G;

	
};
