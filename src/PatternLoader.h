#pragma once

#include <vector>
#include <filesystem>
#include "Pattern.h"

class PatternLoader
{
public:
	std::vector<Pattern> Load(const std::filesystem::path& directory) const;
};