#include "Configuration.h"
#include <string>

using namespace ROIEngine;

bool Configuration::Parse(std::string_view configStr)
{
	// Implementation for parsing the configuration string
	// and populating the Configuration object
	size_t arraySize = this->configMap.size();
	size_t stringLength = configStr.length();
	std::string key;
	std::string value;
	bool currentIsKey = true;
	bool foundKey = false;
	for (int i = 0; i < stringLength; ++i)
	{
		if (configStr[i] == ' ' || configStr[i] == '\t' || configStr[i] == '\v' || configStr[i] == '\f')
		{
			continue;
		}
		if (configStr[i] == '\n' || configStr[i] == '\r')
		{
			if (foundKey)
			{
				this->configMap[key] = std::stoi(value);
			}

			key.clear();
			value.clear();
			foundKey = false;
			currentIsKey = true;
			continue;
		}
		if (configStr[i] == '=')
		{
			
			// Search for key in config
			for (i = 0; i < arraySize; ++i)
			{
				if (this->configMap.count(key))
				{
					foundKey = true;
					break;
				}
			}	

			currentIsKey = false;
			continue;
		}

		if (currentIsKey)
		{
			key.append(1, configStr[i]);
		}
		else if (foundKey)
		{
			value.append(1, configStr[i]);
		}
	}

	return true;
}

bool Configuration::MakeString(std::string& outConfigStr)
{
	// Implementation for converting the Configuration object
	// back into a string representation
		for (const auto& [key, value] : this->configMap)
	{
		outConfigStr += key.data();
		outConfigStr += " = ";
		outConfigStr += std::to_string(value);
		outConfigStr += '\n';
	}

	return true;
}

int Configuration::GetInt(std::string_view configStr)
{
	return this->configMap[configStr];
}
