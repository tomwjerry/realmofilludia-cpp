#include "Engine/Application/Application.h"
#include "WinSock2.h"
#define SDL_MAIN_USE_CALLBACKS 1
#include "SDL3/SDL_main.h"

SDL_AppResult SDL_AppInit(void** appstate, int argc, char** argv)
{
	ROIEngine::Application* app = new ROIEngine::Application();
	*appstate = app;
	// Check if we need to bail out
	// (In a real implementation, you would have a method to check this)
	// For now, we assume initialization is always successful
	return app->ShouldBailOut() ? SDL_AppResult::SDL_APP_FAILURE : SDL_AppResult::SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppIterate(void* appstate)
{
	ROIEngine::Application* app = static_cast<ROIEngine::Application*>(appstate);
	app->OnIterate();
	// Here you would typically run one iteration of your application's main loop
	return SDL_AppResult::SDL_APP_CONTINUE;
}
SDL_AppResult SDL_AppEvent(void* appstate, SDL_Event* event)
{
	ROIEngine::Application* app = static_cast<ROIEngine::Application*>(appstate);
	app->OnEvent(event);
	// Handle SDL events here
	return SDL_AppResult::SDL_APP_CONTINUE;
}
void SDL_AppQuit(void* appstate, SDL_AppResult result)
{
	ROIEngine::Application* app = static_cast<ROIEngine::Application*>(appstate);
	delete app;
}