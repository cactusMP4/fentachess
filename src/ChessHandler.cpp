#include "ChessHandler.h"

#include <raymath.h>

ChessHandler::ChessHandler(const Rectangle rec)
	: boardRec(rec) {
	board = chess::Board();
	selectedSquare = nullptr;
	engine = new UCIEngine();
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


std::vector<chess::Move> legals;

void ChessHandler::PollInput() {
	if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
		Vector2 pos = GetMousePosition();
		if (CheckCollisionPointRec(pos, boardRec)) {
			Vector2 posOnBoard = Vector2Subtract(pos, {boardRec.x, boardRec.y});
			chess::File file = floor(posOnBoard.x * 8 / boardRec.width);
			chess::Rank rank = 7 - floor(posOnBoard.y * 8 / boardRec.height);
			chess::Square square = chess::Square(file, rank);

			if (selectedSquare) {
				chess::Square selected = *selectedSquare;
				delete selectedSquare;
				selectedSquare = nullptr;

				//clicked the selected square
				if (square == selected) {
					legals.clear();
					return;
				}

				//clicked a legal move
				for (chess::Move move : legals) {
					if (move.to() == square) {
						board.makeMove(move);
						board.makeMove(engine->BestMove(board, 20));

						legals.clear();
						return;
					}
				}
			}

			if (board.at(square) != chess::Piece::NONE) {
				selectedSquare = new chess::Square(square);

				legals.clear();

				chess::Movelist movelist;
				chess::movegen::legalmoves(movelist, board);

				for (chess::Move move : movelist) {
				if (move.from() == square) {
						legals.push_back(move);
					}
				}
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

			pieceTexture.width = rec.width * 0.8;
			pieceTexture.height = rec.height * 0.8;
			DrawTexture(pieceTexture, rec.x + static_cast<int>(rec.width * 0.1), rec.y + static_cast<int>(rec.height * 0.1), WHITE);
		}
	}

	if (selectedSquare) {
		DrawRectangleRec(getSquareRect(*selectedSquare), {255, 255, 0, 128});
	}

	for (chess::Move move : legals) {
		DrawRectangleRec(getSquareRect(move.to()), {255, 0, 255, 128});
	}
}
