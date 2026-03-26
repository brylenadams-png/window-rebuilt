#include "app.h"
#include "Player.h"


Player* player;
App::App()
	:
	window(0, 0, 0, 0, L"nibtix")
	
{
	//std::srand(static_cast<unsigned>(std::time(0)));
	int i = 0;

	player = &window.player;
	//W.WrightToFile();
	
	//char* textureFile = (char*)"textures\\hi.png";

	//MessageBoxA(nullptr, std::to_string(*((unsigned char*)W.world)).c_str(), "Shader Compilation Error", MB_OK | MB_ICONERROR);
}

int App::Go()
{
	
	while (true)
	{
		// process all messages pending, but to not block for new messages
		if (const auto ecode = NibWin::ProcessMessages())
		{
			// if return optional has value, means we're quitting so return exit code
			return *ecode;
		}
		DoFrame();
	}
}
App::~App()
{

}

void App::DoFrame()
{
	
	//window.Gfx().SetCBufferColor(0.1f, 0.0f, 0.0f, 1.0f);
	window.Draw();
	(*player).ApplyMotion();
	window.Gfx().EndFrame();
	

}
