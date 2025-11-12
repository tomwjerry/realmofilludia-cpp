#pragma once
#include <string_view>
#include <map>

namespace ROIEngine
{
	class Configuration
	{
	private:
		std::map<std::string_view, int> configMap = {
			{"ScreenWidth", 800},
			{"ScreenHeight", 600},
			{"WindowWidth", 800},
			{"WindowHeight", 600},
			{"AutodetectWindowSize", 1},
			{"Fullscreen", 0},
			{"WindowedPositioning", 0},
			{"WindowPosX", 0},
			{"WindowPosY", 0}
		};

	public:
		bool Parse(std::string_view configStr);
		bool MakeString(std::string& outConfigStr);
		int GetInt(std::string_view property);
	};
}

