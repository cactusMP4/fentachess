#include <iostream>

#include "ChessHandler.h"
#include "UCIEngine.h"


int main() {
	InitWindow(750, 750, "Chess");

	auto* Chess = new ChessHandler({0, 0, 750, 750});

	while (!WindowShouldClose()) {
		BeginDrawing();
		ClearBackground(BLACK);
		Chess->Update();
		EndDrawing();
	}

	delete Chess;
	CloseWindow();

	return 0;
}
