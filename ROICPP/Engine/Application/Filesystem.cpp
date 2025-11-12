#include "Filesystem.h"
#include "SDL3/SDL_storage.h"
#include "SDL3/SDL_timer.h"

using namespace ROIEngine;

FileRes Filesystem::ReadFile(Folder folder, std::string_view filename, std::string& outContent)
{
	SDL_Storage* path = NULL;
	// Implementation for reading a file from the specified folder
	if (folder.Write)
	{
		// Logic for reading from a writable folder
		path = SDL_OpenTitleStorage(NULL, 0);
	}
	else
	{
		// Logic for reading from a read-only folder
		path = SDL_OpenUserStorage("BuchiApps", "RealmOfIlludia", 0);
	}

	if (path == NULL)
	{
		// Something bad happened!
		return FileRes::FailStorage;
	}
	// I think it is possible to avoid this wait
	// User storage should be done in chunks
	// and Title storage is continous, open once at startup
	while (!SDL_StorageReady(path))
	{
		SDL_Delay(1);
	}

	FileRes success = FileRes::FileMissing;
	Uint64 dstLen = 0;

	if (SDL_GetStorageFileSize(path, filename.data(), &dstLen) && dstLen > 0)
	{
		success = FileRes::OperationFail;
		if (SDL_ReadStorageFile(path, filename.data(), outContent.data(), dstLen))
		{
			success = FileRes::Success;
		}
	}

	// User always need to do this,
	// Title can do this at close
	SDL_CloseStorage(path);
	return success;
}

FileRes Filesystem::WriteFile(Folder folder, std::string_view filename, std::string_view content)
{
	// Implementation for writing a file to the specified folder
	if (!folder.Write)
	{
		return FileRes::CantWrite;
	}
	// Logic for reading from a writable folder
	SDL_Storage* path = SDL_OpenUserStorage("BuchiApps", "RealmOfIlludia", 0);

	if (path == NULL)
	{
		// Something bad happened!
		return FileRes::FailStorage;
	}
	while (!SDL_StorageReady(path))
	{
		SDL_Delay(1);
	}

	bool success = !SDL_WriteStorageFile(path, filename.data(), content.data(), content.size());
	SDL_CloseStorage(path);

	return success ? FileRes::Success : FileRes::OperationFail;
}
