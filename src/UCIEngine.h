#pragma once

#include <cstdio>

#include "chess.hpp"

class UCIEngine {
public:
	UCIEngine(const char* path, int depth = 20);
	~UCIEngine();

	chess::Move BestMove(const chess::Board &board);

	void NewGame();

	int GetDepth() {return depth;}

	void SetDepth(int d) {depth = d;}

private:
	int depth;

	FILE* engineIn;
	FILE* engineOut;
};

