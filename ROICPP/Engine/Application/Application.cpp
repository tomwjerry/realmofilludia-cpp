#include "Application.h"
#include <string>
#include <string_view>

using namespace ROIEngine;

Application::Application()
{
	this->installFolder.Write = false;
	this->gameFolder.Write = true;

	std::string configStr;
	fileSystem = new Filesystem();

	FileRes readRes = fileSystem->ReadFile(this->gameFolder, "game.cfg", configStr);
	if (readRes == FileRes::Success)
	{
		this->config.Parse(configStr);
	}
	else if (readRes == FileRes::FileMissing)
	{
		// Likely not hav file
		// Create default config
		this->config = Configuration();
		std::string defaultConfigStr;
		this->config.MakeString(defaultConfigStr);

		// SDL Autodetect here...

		fileSystem->WriteFile(this->gameFolder, "game.cfg", defaultConfigStr);
	}
	else
	{
		this->bailOut = true;
	}

	// We got some config, proceed with initialization
	// Make an SDL Window here...
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_GAMEPAD))
	{
		SDL_Log("Failed to initialize SDL: %s", SDL_GetError());
		this->bailOut = true;
		return;
	}

	this->gpu = SDL_CreateGPUDevice(
		SDL_GPU_SHADERFORMAT_SPIRV | SDL_GPU_SHADERFORMAT_DXIL | SDL_GPU_SHADERFORMAT_MSL,
		true,
		NULL);

	if (this->gpu == NULL)
	{
		SDL_Log("GPUCreateDevice failed");
		this->bailOut = true;
		return;
	}

	this->window = SDL_CreateWindow(this->appName.data(), config.GetInt("WindowWidth"), config.GetInt("WindowHeight"), 0);
	if (this->window == NULL)
	{
		SDL_Log("CreateWindow failed: %s", SDL_GetError());
		this->bailOut = true;
		return;
	}

	if (!SDL_ClaimWindowForGPUDevice(this->gpu, this->window))
	{
		SDL_Log("GPUClaimWindow failed");
		this->bailOut = true;
		return;
	}
}

SDL_AppResult Application::OnIterate()
{
	return SDL_AppResult::SDL_APP_CONTINUE;
}

SDL_AppResult Application::OnEvent(SDL_Event* event)
{
	return SDL_AppResult::SDL_APP_CONTINUE;
}

Application::~Application()
{
	delete this->fileSystem;
	SDL_ReleaseWindowFromGPUDevice(this->gpu, this->window);
	SDL_DestroyWindow(this->window);
	SDL_DestroyGPUDevice(this->gpu);
}
