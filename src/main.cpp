#include <iostream>

#include "ChessHandler.h"


int main() {
	std::cout << "Hello, World!" << std::endl;

	InitWindow(500, 500, "Chess");

	auto* Chess = new ChessHandler({0, 0, 500, 500});
	Chess->GetBoard().makeMove(chess::Move::make<chess::Move::NORMAL>(chess::Square::SQ_E2, chess::Square::SQ_E3));

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);
		Chess->PollInput();
		Chess->DrawCurrentBoard();
		EndDrawing();
	}

	delete Chess;
	CloseWindow();

	return 0;
}
