#pragma once

#include <cstdio>

#include "chess.hpp"

class UCIEngine {
public:
	UCIEngine();
	~UCIEngine();

	chess::Move BestMove(const chess::Board &board, int depth);
private:
	FILE* engineIn;
	FILE* engineOut;
};

