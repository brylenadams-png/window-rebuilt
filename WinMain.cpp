#define _CRTDBG_MAP_ALLOC
#include <cstdlib>
#include <crtdbg.h>

#define STB_IMAGE_IMPLEMENTATION

#include <string>
#include <iostream>
#include "app.h"
#include "NibWin.h"

#include <fstream>
#include <cstdint>




int CALLBACK/*uses stidcall diffrent calling covenction*/ WinMain(
	HINSTANCE hInstance     /*use get handle fun*/, 
	HINSTANCE hPrevInstance /*null*/, 
	LPSTR     lpCmdLine     /*all terminal inputs to exe*/, 
	int       nCmdShow      /*nothing*/)
{	
	_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	
	//std::ofstream out("D:\\projects\\window - rebuilt\\world.bin", std::ios::binary);
	
	//const char data[] = "nope";
	//out.write(data, 4);
	//out.close();
	return App{}.Go();
	
}