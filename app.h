#pragma once


#include "NibWin.h"
#include "Timer.h"

#include "SimpleCulledMesher.h"

#include <memory>

class App
{
public:
	App();
	// master frame / message loop
	int Go();
	~App();
private:
	void DoFrame();
private:
	NibWin window;
	Timer timer;


};