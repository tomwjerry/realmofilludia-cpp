#pragma once
#include "Configuration.h"
#include "Filesystem.h"
#include "SDL3/SDL.h"

namespace ROIEngine
{
	class Application
	{
	public:
		Application();
		~Application();
		SDL_AppResult OnIterate();
		SDL_AppResult OnEvent(SDL_Event* event);
		bool ShouldBailOut() const { return this->bailOut; }
	private:
		Filesystem* fileSystem;
		Configuration config;
		Folder installFolder;
		Folder gameFolder;
		bool bailOut = false;
		SDL_GPUDevice* gpu = NULL;
		SDL_Window* window = NULL;
		std::string_view appName = "RealmOfIlludia";
	};
}
