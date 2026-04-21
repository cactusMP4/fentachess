#pragma once

#include <chess.hpp>
#include <raylib.h>
#include <map>

class ChessHandler {
public:
	ChessHandler(Vector2 pos, Vector2 size);
	~ChessHandler();

	void DrawCurrentBoard();

	void SetBoard(chess::Board* newBoard) {board = *newBoard;}

	chess::Board& GetBoard() {return board;}
private:
	chess::Board board;
	std::map<char, Texture2D> pieceTextures;

	Vector2 pos;
	Vector2 size;
};