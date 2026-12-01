#include <Windows.h>
#include <string>
#include <fstream>
#include "PatternLoader.h"

namespace Util
{
    static std::wstring Utf8ToWide(std::string_view utf8)
    {
        // UTF-8 BOM (EF BB BF) があれば除去
        if (utf8.size() >= 3 &&
            static_cast<unsigned char>(utf8[0]) == 0xEF &&
            static_cast<unsigned char>(utf8[1]) == 0xBB &&
            static_cast<unsigned char>(utf8[2]) == 0xBF)
        {
            utf8.remove_prefix(3);
        }

        if (utf8.empty()) return { };

        const int len = MultiByteToWideChar(
            CP_UTF8,
            0,
            utf8.data(),
            static_cast<int>(utf8.size()),
            nullptr,
            0);

        if (len <= 0) return { };

        std::wstring result(static_cast<size_t>(len), L'\0');

        MultiByteToWideChar(
            CP_UTF8,
            0,
            utf8.data(),
            static_cast<int>(utf8.size()),
            result.data(),
            len);

        return result;
    }
}

std::vector<Pattern> PatternLoader::Load(const std::filesystem::path& directory) const
{
	std::vector<Pattern> patterns;

	try
	{
		if (!std::filesystem::exists(directory) || !std::filesystem::is_directory(directory)) return patterns;

		for (const auto& entry : std::filesystem::directory_iterator(directory))
		{
			if (!entry.is_regular_file() || entry.path().extension() != L".pattern") continue;

			std::ifstream file(entry.path(), std::ios::binary);
            if (!file.is_open()) continue;

			std::string line;
            Pattern pattern;
            bool isPatternGrid = false;
            std::vector<std::wstring> grid;

			while (std::getline(file, line))
			{
                if (!line.empty() && line.back() == '\r') line.pop_back();

				std::wstring wline = Util::Utf8ToWide(line);

                if (!isPatternGrid)
                {
                    // パターン名の取得
                    if (wline.starts_with(L"NAME: ")) pattern.Name = wline.substr(6);

                    // パターンタイプの取得
                    if (wline.starts_with(L"TYPE: "))
                    {
                        std::wstring typeStr = wline.substr(6);

                        if      (typeStr == L"StillLife")   pattern.Type = PatternType::StillLife;
                        else if (typeStr == L"Oscillator")  pattern.Type = PatternType::Oscillator;
                        else if (typeStr == L"Spaceship")   pattern.Type = PatternType::Spaceship;
                        else if (typeStr == L"Breeder")     pattern.Type = PatternType::Breeder;
                        else if (typeStr == L"Methuselah")  pattern.Type = PatternType::Methuselah;
                        else                                pattern.Type = PatternType::Other;
                    }

                    // パターン周期の取得
                    if (wline.starts_with(L"CYCLE: ")) pattern.Cycle = std::stoi(wline.substr(7));

                    // パターン開始チェック
                    if (wline.starts_with(L"PATTERN:")) isPatternGrid = true;
                }
                else if (!wline.empty())
                {
                    // パターン取得
                    grid.push_back(wline);
                }
			}

            if (pattern.Name.empty() || grid.empty() || grid[0].empty()) continue;

            // 取得したパターンをチェック
            bool patternNG = false;
            
            // 1. 各行の文字数が同じであり、0 か 1 を使用している必要があります。
            const size_t charCount = grid[0].length();

            for (const auto& row : grid)
            {
                if (row.length() != charCount)
                {
                    patternNG = true;
                    break;
                }

                for (wchar_t ch : row)
                {
                    if (ch != L'0' && ch != L'1')
                    {
                        patternNG = true;
                        break;
                    }
                }

                if (patternNG) break;
            }

            if (patternNG) continue;

            // 2. 外周に生存セルが存在する必要があります
            if (grid.front().find(L'1') == std::wstring::npos) continue;
            if (grid.back().find(L'1') == std::wstring::npos) continue;
            
            patternNG = true;

            for (const auto& row : grid)
            {
                if (row.front() == L'1')
                {
                    patternNG = false;
                    break;
                }
            }

            if (patternNG) continue;

            patternNG = true;

            for (const auto& row : grid)
            {
                if (row.back() == L'1')
                {
                    patternNG = false;
                    break;
                }
            }

            if (patternNG) continue;

            // パターンを登録
            for (size_t y = 0; y < grid.size(); ++y)
            {
                pattern.cells.push_back(std::vector<Cell>());

                for (size_t x = 0; x < grid[y].length(); ++x)
                {
                    pattern.cells.back().push_back(Cell(grid[y][x] == L'1'));
                }
            }

            patterns.push_back(pattern);
		}
	}
	catch (const std::filesystem::filesystem_error& err)
	{
		OutputDebugStringA(err.what());
		OutputDebugStringA("\n");
	}


	return patterns;
}
