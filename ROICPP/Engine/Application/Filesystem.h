#pragma once

#include "Folder.h"
#include <string_view>
#include <string>

namespace ROIEngine
{
	enum class FileRes
	{
		Success,
		FailStorage,
		FileMissing,
		OperationFail,
		CantWrite
	};

	class Filesystem
	{
	public:
		FileRes ReadFile(Folder folder, std::string_view filename, std::string& outContent);
		FileRes WriteFile(Folder folder, std::string_view filename, std::string_view content);
	};
}
