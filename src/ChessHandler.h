#pragma once

#include <chess.hpp>
#include <raylib.h>
#include <map>

#include "UCIEngine.h"

enum Opponent {Engine, Offline};

class ChessHandler {
public:
	ChessHandler(Rectangle rec);
	~ChessHandler();

	void PollInput();
	void DrawCurrentBoard();
	void Update();

	void MakeMove(const chess::Move &move);

	void SetBoard(const chess::Board &newBoard);
	void SetPlayerColor(const chess::Color color) {playerColor = color;}

	chess::Board& GetBoard() {return board;}
private:
	chess::Board board;
	chess::Color playerColor;
	Opponent opponent;

	std::map<chess::Piece, Texture2D> pieceTextures;
	Rectangle boardRec;
	chess::Square* selectedSquare;

	UCIEngine* engine;

	Rectangle getSquareRect(const chess::Square &square);
	void updateLegals();
};
