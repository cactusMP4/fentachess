#include "ChessHandler.h"

ChessHandler::ChessHandler(const Vector2 pos, const Vector2 size)
	: pos(pos), size(size) {
	board = chess::Board();
	pieceTextures = {
		{'P', LoadTexture("assets/Piece.png")},
		{'R', LoadTexture("assets/Piece.png")},
		{'N', LoadTexture("assets/Piece.png")},
		{'B', LoadTexture("assets/Piece.png")},
		{'Q', LoadTexture("assets/Piece.png")},
		{'K', LoadTexture("assets/Piece.png")},

		{'p', LoadTexture("assets/Piece.png")},
		{'r', LoadTexture("assets/Piece.png")},
		{'n', LoadTexture("assets/Piece.png")},
		{'b', LoadTexture("assets/Piece.png")},
		{'q', LoadTexture("assets/Piece.png")},
		{'k', LoadTexture("assets/Piece.png")}
	};
}
ChessHandler::~ChessHandler() {

}

std::array<char, 64> boardToArray(const chess::Board& b) {
	std::array<char, 64> arr{};
	int arrIndex = 0;
	for (int i = 0; i < b.getFen().length(); i++) {
		char c = b.getFen()[i];
		if (c == ' ') break;
		if (c == '/') continue;

		if (std::isdigit(c)) {
			int n = c - '0';
			for (int j = 0; j < n; j++) {
				arr[arrIndex + j] = ' ';
			}
			arrIndex += n;
		} else {
			arr[arrIndex] = c;
			arrIndex++;
		}
	}

	return arr;
}

void ChessHandler::DrawCurrentBoard() {
	const int posX = static_cast<int>(pos.x);
	const int posY = static_cast<int>(pos.y);
	const int width = static_cast<int>(size.y/8);
	const int heigh = static_cast<int>(size.y/8);

	const std::array<char, 64> boardArr = boardToArray(board);
	for (int y = 0; y < 8; y++) {
		for (int x = 0; x < 8; x++) {
			DrawRectangle(x*width + posX, y*heigh + posY, width, heigh, (x+y)%2 == 0 ? BEIGE : BROWN);

			char piece = boardArr[y*8 + x];
			if (piece != ' ') {
				Texture2D pieceTexture = pieceTextures.at(piece);
				pieceTexture.width = static_cast<int>(width * 0.8);
				pieceTexture.height = static_cast<int>(heigh * 0.8);
				std::cout << piece << std::endl;
				DrawTexture(pieceTexture, x*width + posX + static_cast<int>(width * 0.1), y*heigh + posY + static_cast<int>(heigh * 0.1), WHITE);
			}
		}
	}
}
