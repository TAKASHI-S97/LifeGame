#pragma once

#include <array>
#include <vector>

// 今後の拡張（アニメーション用タイムスタンプ実装）のため、一旦構造体で定義する
struct Cell
{
	bool isAlive;
};

class LifeGame
{
public:
	LifeGame();
	~LifeGame();

	void Initialize();
	void Update();
	void Clear();

	void SetWrapFlg(bool flag) { isWrap = flag; }
	bool GetWrapFlg() const { return isWrap; }
	
	void UpdateCells(std::vector<std::vector<Cell>> cells, size_t x = -1, size_t y = -1);

	const static size_t GRID_SIZE = 70;								// グリッドのサイズ（セルの数）
	std::array<std::array<Cell, GRID_SIZE>, GRID_SIZE> grid = { };	// グリッドのセルの状態を保持する2次元配列

private:
	bool isWrap = false;
	Cell GetNextGeneration(size_t x, size_t y) const;
};