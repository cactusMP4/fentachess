#include "ChessHandler.h"

#include <raymath.h>

ChessHandler::ChessHandler(const Rectangle rec)
	: boardRec(rec) {
	board = chess::Board();
	selectedSquare = nullptr;
	pieceTextures = {
		{chess::Piece::WHITEPAWN,   LoadTexture("assets/Piece.png")},
		{chess::Piece::WHITEKNIGHT, LoadTexture("assets/Piece.png")},
		{chess::Piece::WHITEBISHOP, LoadTexture("assets/Piece.png")},
		{chess::Piece::WHITEROOK,   LoadTexture("assets/Piece.png")},
		{chess::Piece::WHITEQUEEN,  LoadTexture("assets/Piece.png")},
		{chess::Piece::WHITEKING,   LoadTexture("assets/Neco.png")},

		{chess::Piece::BLACKPAWN,   LoadTexture("assets/PieceB.png")},
		{chess::Piece::BLACKKNIGHT, LoadTexture("assets/PieceB.png")},
		{chess::Piece::BLACKBISHOP, LoadTexture("assets/PieceB.png")},
		{chess::Piece::BLACKROOK,   LoadTexture("assets/PieceB.png")},
		{chess::Piece::BLACKQUEEN,  LoadTexture("assets/PieceB.png")},
		{chess::Piece::BLACKKING,   LoadTexture("assets/NecoB.png")},
	};
}
ChessHandler::~ChessHandler() {
	for (std::pair<chess::Piece, Texture2D> texture : pieceTextures) {
		UnloadTexture(texture.second);
	}
}

Rectangle ChessHandler::getSquareRect(const chess::Square &square) {
	const float width = boardRec.width/8;
	const float heigh = boardRec.height/8;

	return Rectangle(boardRec.x + square.file() * width, boardRec.y + (7 - square.rank()) * heigh, width, heigh);
}


void ChessHandler::PollInput() {
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		Vector2 pos = GetMousePosition();
		if (CheckCollisionPointRec(pos, boardRec)) {
			Vector2 posOnBoard = Vector2Subtract(pos, {boardRec.x, boardRec.y});
			chess::File file = floor(posOnBoard.x * 8 / boardRec.width);
			chess::Rank rank = 7 - floor(posOnBoard.y * 8 / boardRec.height);
			chess::Square square = chess::Square(file, rank);

			if (selectedSquare) {
				if (square == *selectedSquare) {
					delete selectedSquare;
					selectedSquare = nullptr;
					return;
				}
				delete selectedSquare;
				selectedSquare = nullptr;
			}

			if (board.at(square) != chess::Piece::NONE) {
				selectedSquare = new chess::Square(square);
			}
		}
	}
}


void ChessHandler::DrawCurrentBoard() {

	for (chess::Square square = 0; square < 64; ++square) {
		Rectangle rec = getSquareRect(square);
		
		DrawRectangleRec(rec, square.is_light()? BEIGE : BROWN);

		if (chess::Piece piece = board.at(square); piece != chess::Piece::NONE) {
			Texture2D pieceTexture = pieceTextures.at(piece);
			
			pieceTexture.width = static_cast<int>(rec.width * 0.8);
			pieceTexture.height = static_cast<int>(rec.height * 0.8);
			DrawTexture(pieceTexture, rec.x + static_cast<int>(rec.width * 0.1), rec.y + static_cast<int>(rec.height * 0.1), WHITE);
		}
	}

	if (selectedSquare) {
		DrawRectangleRec(getSquareRect(*selectedSquare), {255, 255, 0, 128});

		chess::Movelist legals;
		chess::movegen::legalmoves(legals, board);

		for (chess::Move move : legals) {
			if (move.from() == *selectedSquare) {
				DrawRectangleRec(getSquareRect(move.to()), {255, 0, 255, 128});
			}
		}
	}
}
