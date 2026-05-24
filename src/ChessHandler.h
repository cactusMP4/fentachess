#pragma once

#include <chess.hpp>
#include <raylib.h>
#include <map>

#include "UCIEngine.h"

class ChessHandler {
public:
	ChessHandler(Rectangle rec);
	~ChessHandler();

	void PollInput();
	void DrawCurrentBoard();

	void SetBoard(chess::Board* newBoard) {board = *newBoard;}

	chess::Board& GetBoard() {return board;}
private:
	chess::Board board;
	std::map<chess::Piece, Texture2D> pieceTextures;

	Rectangle boardRec;
	chess::Square* selectedSquare;

	UCIEngine* engine;

	Rectangle getSquareRect(const chess::Square &square);
};
