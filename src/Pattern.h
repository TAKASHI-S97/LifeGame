#pragma once

#include <string>
#include <vector>

#include "LifeGame.h"

enum class PatternType
{
	StillLife,		// 固定物体
	Oscillator,		// 振動子
	Spaceship,		// 移動物体
	Breeder,		// 繁殖
	Methuselah,		// 長寿
	Other,			// その他
};

struct Pattern
{
	std::wstring Name = L"";
	PatternType Type = PatternType::Other;
	int Cycle = 0;
	std::vector<std::vector<Cell>> cells;

	Pattern() = default;
	Pattern(std::wstring name, PatternType type, int cycle) :
		Name(name),
		Type(type),
		Cycle(cycle)
	{ }

	std::vector<std::wstring> ToRowStrings()
	{
		std::wstring type = std::wstring();

		switch (Type)
		{
		case PatternType::StillLife:	type = L"固定物体"; break;
		case PatternType::Oscillator:	type = L"振動子";	break;
		case PatternType::Spaceship:	type = L"移動物体";	break;
		case PatternType::Breeder:		type = L"繁殖型";	break;
		case PatternType::Methuselah:	type = L"長寿型";	break;
		case PatternType::Other:		type = L"その他";	break;
		}
		
		return { Name, type, Cycle < 0 ? std::wstring(L"∞") : std::to_wstring(Cycle)};
	}
};
