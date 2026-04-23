#include "ChessHandler.h"

#include <raymath.h>

ChessHandler::ChessHandler(const Rectangle rec)
	: rectangle(rec) {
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

void ChessHandler::PollInput() {
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		Vector2 pos = GetMousePosition();
		if (CheckCollisionPointRec(pos, rectangle)) {
			Vector2 posOnBoard = Vector2Subtract(pos, {rectangle.x, rectangle.y});
			chess::File file = floor(posOnBoard.x * 8 / rectangle.width);
			chess::Rank rank = 7 - floor(posOnBoard.y * 8 / rectangle.height);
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
	const int posX = static_cast<int>(rectangle.x);
	const int posY = static_cast<int>(rectangle.y);
	const int width = static_cast<int>(rectangle.width/8);
	const int heigh = static_cast<int>(rectangle.height/8);

	for (int y = 0; y < 8; y++) {
		for (int x = 0; x < 8; x++) {
			DrawRectangle(x*width + posX, y*heigh + posY, width, heigh, (x+y)%2 == 0 ? BEIGE : BROWN);

			chess::Piece piece = board.at(chess::Square(static_cast<chess::File>(x),7 - y ));
			if (piece != chess::Piece::NONE) {
				Texture2D pieceTexture = pieceTextures.at(piece);
				pieceTexture.width = static_cast<int>(width * 0.8);
				pieceTexture.height = static_cast<int>(heigh * 0.8);
				DrawTexture(pieceTexture, posX + x*width + static_cast<int>(width * 0.1), posY + y*heigh + static_cast<int>(heigh * 0.1), WHITE);
			}
		}
	}
	if (selectedSquare) {
		DrawRectangle(posX + selectedSquare->file() * width, posY + (7 - selectedSquare->rank()) * heigh, width, heigh, {255, 255, 0, 128});
	}
}
