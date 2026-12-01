#include "LifeGame.h"

LifeGame::LifeGame() = default;
LifeGame::~LifeGame() = default;

void LifeGame::Initialize()
{
	for (auto& cellRow : grid)
	{
		for (auto& cell : cellRow)
		{
			cell.isAlive = false;
		}
	}

	// 以下 AI による生成
	// 上段：LIFE（縦 10..33、2マス太さ）
	// L（横 13..20）
	for (int i = 10; i <= 33; ++i) {
		grid[i][13].isAlive = true;
		grid[i][14].isAlive = true;
	}
	for (int j = 15; j <= 20; ++j) {
		grid[32][j].isAlive = true;
		grid[33][j].isAlive = true;
	}

	// I（横 25..32）
	for (int j = 25; j <= 32; ++j) {
		grid[10][j].isAlive = true;
		grid[11][j].isAlive = true;
		grid[32][j].isAlive = true;
		grid[33][j].isAlive = true;
	}
	for (int i = 12; i <= 31; ++i) {
		grid[i][28].isAlive = true;
		grid[i][29].isAlive = true;
	}

	// F（横 37..44）
	for (int i = 10; i <= 33; ++i) {
		grid[i][37].isAlive = true;
		grid[i][38].isAlive = true;
	}
	for (int j = 39; j <= 44; ++j) {
		grid[10][j].isAlive = true;
		grid[11][j].isAlive = true;
	}
	for (int j = 39; j <= 43; ++j) {
		grid[21][j].isAlive = true;
		grid[22][j].isAlive = true;
	}

	// E（横 49..56）
	for (int i = 10; i <= 33; ++i) {
		grid[i][49].isAlive = true;
		grid[i][50].isAlive = true;
	}
	for (int j = 51; j <= 56; ++j) {
		grid[10][j].isAlive = true;
		grid[11][j].isAlive = true;
		grid[32][j].isAlive = true;
		grid[33][j].isAlive = true;
	}
	for (int j = 51; j <= 55; ++j) {
		grid[21][j].isAlive = true;
		grid[22][j].isAlive = true;
	}

	// （縦 34..35 は LIFE と GAME の 2 マス間隔）

	// 下段：GAME（縦 36..59、2マス太さ）
	// G（横 13..20）
	for (int j = 13; j <= 20; ++j) {
		grid[36][j].isAlive = true;
		grid[37][j].isAlive = true;
		grid[58][j].isAlive = true;
		grid[59][j].isAlive = true;
	}
	for (int i = 38; i <= 57; ++i) {
		grid[i][13].isAlive = true;
		grid[i][14].isAlive = true;
	}
	for (int i = 47; i <= 57; ++i) {
		grid[i][19].isAlive = true;
		grid[i][20].isAlive = true;
	}
	for (int j = 17; j <= 20; ++j) {
		grid[47][j].isAlive = true;
		grid[48][j].isAlive = true;
	}

	// A（横 25..32）
	for (int j = 25; j <= 32; ++j) {
		grid[36][j].isAlive = true;
		grid[37][j].isAlive = true;
		grid[47][j].isAlive = true;
		grid[48][j].isAlive = true;
	}
	for (int i = 38; i <= 59; ++i) {
		grid[i][25].isAlive = true;
		grid[i][26].isAlive = true;
		grid[i][31].isAlive = true;
		grid[i][32].isAlive = true;
	}

	// M（横 37..44）
	for (int i = 36; i <= 59; ++i) {
		grid[i][37].isAlive = true;
		grid[i][38].isAlive = true;
		grid[i][43].isAlive = true;
		grid[i][44].isAlive = true;
	}
	for (int i = 38; i <= 41; ++i) {
		grid[i][39].isAlive = true;
		grid[i][42].isAlive = true;
	}
	for (int i = 40; i <= 43; ++i) {
		grid[i][40].isAlive = true;
		grid[i][41].isAlive = true;
	}

	// E（横 49..56）
	for (int i = 36; i <= 59; ++i) {
		grid[i][49].isAlive = true;
		grid[i][50].isAlive = true;
	}
	for (int j = 51; j <= 56; ++j) {
		grid[36][j].isAlive = true;
		grid[37][j].isAlive = true;
		grid[58][j].isAlive = true;
		grid[59][j].isAlive = true;
	}
	for (int j = 51; j <= 55; ++j) {
		grid[47][j].isAlive = true;
		grid[48][j].isAlive = true;
	}
}

void LifeGame::Update()
{
	Cell next[GRID_SIZE][GRID_SIZE] = { };

	for (size_t y = 0; y < GRID_SIZE; ++y)
	{
		for (size_t x = 0; x < GRID_SIZE; ++x)
		{
			next[y][x] = GetNextGeneration(x, y);
		}
	}

	std::copy(&next[0][0], &next[0][0] + GRID_SIZE * GRID_SIZE, &grid[0][0]);
}

void LifeGame::Clear()
{
	for (auto& cellRow : grid)
	{
		for (auto& cell : cellRow)
		{
			cell.isAlive = false;
		}
	}
}

void LifeGame::UpdateCells(std::vector<std::vector<Cell>> cells, size_t x, size_t y)
{
	// 配置開始位置を計算
	if (x == -1 && y == -1)
	{
		size_t aw = cells[0].size();

		x = static_cast<size_t>((GRID_SIZE - aw) / 2);

		size_t ah = cells.size();

		y = static_cast<size_t>((GRID_SIZE - ah) / 2);
	}

	for (size_t i = 0; i < cells.size(); ++i)
	{
		for (size_t j = 0; j < cells[0].size(); ++j)
		{
			if (y + i < 0 || y + i >= GRID_SIZE || x + j < 0 || x + j >= GRID_SIZE) return;

			grid[y + i][x + j].isAlive = cells[i][j].isAlive;
		}
	}
}

Cell LifeGame::GetNextGeneration(size_t x, size_t y) const
{
	// 隣接セル座標差の配列
	constexpr int dx[] = { -1, -1, -1, 0, 0, 1, 1, 1 };
	constexpr int dy[] = { -1, 0, 1, -1, 1, -1, 0, 1 };

	// 隣接している生存セルのカウント
	int count = 0;

	for (size_t i = 0; i < 8; ++i)
	{
		size_t nx = x + dx[i];
		size_t ny = y + dy[i];

		// トーラス状の時（上下左右を繋ぐ設定がオン）、隣接セルを（端から端へも含めて）確認
		if (isWrap)
		{
			nx = (nx + GRID_SIZE) % GRID_SIZE;
			ny = (ny + GRID_SIZE) % GRID_SIZE;
		}
		// グリッド内にあるか確認
		else if (nx < 0 || nx >= GRID_SIZE || ny < 0 || ny >= GRID_SIZE)
		{
			continue;
		}

		if (grid[ny][nx].isAlive)
		{
			++count;
		}
	}

	// 誕生：死んでいるセルに隣接する生きたセルがちょうど3つあれば、次の世代が誕生する。
	if (!grid[y][x].isAlive && count == 3)
	{
		return Cell(true);
	}

	// 生存：生きているセルに隣接する生きたセルが2つか3つならば、次の世代でも生存する。
	if (grid[y][x].isAlive && (count == 2 || count == 3))
	{
		return Cell(true);
	}

	// 過疎：生きているセルに隣接する生きたセルが1つ以下ならば、過疎により死滅する。
	// 過密：生きているセルに隣接する生きたセルが4つ以上ならば、過密により死滅する。
	return Cell(false);
}
