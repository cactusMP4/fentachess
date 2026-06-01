#include "ChessHandler.h"

#include <raymath.h>
#include <thread>

std::vector<chess::Move> legals;

ChessHandler::ChessHandler(const Rectangle rec)
	: boardRec(rec) {
	board = chess::Board();
	selectedSquare = nullptr;
	opponent = Engine;
#ifdef _MSC_VER
	engine = new UCIEngine("./uci/stockfish.exe");
#else
	engine = new UCIEngine("./uci/stockfish");
#endif
	playerColor = 0;
	pieceTextures = {
		{chess::Piece::WHITEPAWN,   LoadTexture("assets/wp.png")},
		{chess::Piece::WHITEKNIGHT, LoadTexture("assets/wn.png")},
		{chess::Piece::WHITEBISHOP, LoadTexture("assets/wb.png")},
		{chess::Piece::WHITEROOK,   LoadTexture("assets/wr.png")},
		{chess::Piece::WHITEQUEEN,  LoadTexture("assets/wq.png")},
		{chess::Piece::WHITEKING,   LoadTexture("assets/wk.png")},

		{chess::Piece::BLACKPAWN,   LoadTexture("assets/bp.png")},
		{chess::Piece::BLACKKNIGHT, LoadTexture("assets/bn.png")},
		{chess::Piece::BLACKBISHOP, LoadTexture("assets/bb.png")},
		{chess::Piece::BLACKROOK,   LoadTexture("assets/br.png")},
		{chess::Piece::BLACKQUEEN,  LoadTexture("assets/bq.png")},
		{chess::Piece::BLACKKING,   LoadTexture("assets/bk.png")},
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

	Rectangle rec = { boardRec.x + square.file() * width, boardRec.y + (7 - square.rank()) * heigh, width, heigh };
	return rec;
}

void ChessHandler::SetBoard(const chess::Board &newBoard) {
	board = newBoard;
	engine->NewGame();
}

void ChessHandler::updateLegals() {
	legals.clear();

	if (selectedSquare) {
		if (board.at(*selectedSquare).color() == playerColor || opponent == Offline) {
			chess::Movelist movelist;
			chess::movegen::legalmoves(movelist, board);

			for (chess::Move move : movelist) {
				if (move.from() == *selectedSquare) {
					legals.push_back(move);
				}
			}
		}
	}

}

void ChessHandler::MakeMove(const chess::Move& move) {
	if (!board.isLegal(move)) {
		TraceLog(LOG_ERROR, "tried to play illegal move");
		return;
	}

	board.makeMove(move);
	updateLegals();

	chess::Color side = board.sideToMove();

	if (opponent == Engine || side != playerColor) {
		if (!engine) {
			TraceLog(LOG_ERROR, "opponent is set to Engine but engine is nullptr");
			return;
		}

		std::thread([&]() {
			board.makeMove(engine->BestMove(board));
			updateLegals();
		}).detach();

	}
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
				delete selectedSquare;
				selectedSquare = nullptr;

				//clicked a legal move
				for (chess::Move move : legals) {
					if (move.to() == square) {
						MakeMove(move);
						return;
					}
				}

				updateLegals();
			}

			if (board.at(square) != chess::Piece::NONE) {
				selectedSquare = new chess::Square(square);
				updateLegals();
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

			pieceTexture.width = rec.width;
			pieceTexture.height = rec.height;
			DrawTexture(pieceTexture, rec.x, rec.y, WHITE);
		}
	}

	if (selectedSquare) {
		DrawRectangleRec(getSquareRect(*selectedSquare), {255, 255, 0, 128});
	}

	for (chess::Move move : legals) {
		DrawRectangleRec(getSquareRect(move.to()), {255, 0, 255, 128});
	}
}

void ChessHandler::Update() {
	PollInput();
	DrawCurrentBoard();
}
