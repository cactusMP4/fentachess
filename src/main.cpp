#include <iostream>

#include "ChessHandler.h"
#include "UCIEngine.h"


int main() {
	InitWindow(500, 500, "Chess");

	auto* Chess = new ChessHandler({0, 0, 500, 500});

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
