#include "UCIEngine.h"

#include <string>
#include <thread>
#include <unistd.h>

UCIEngine::UCIEngine(const char* path, int depth):
	depth(depth) {
	int pipeTo[2];
	int pipeFrom[2];

	pipe(pipeTo);
	pipe(pipeFrom);

	if (fork() == 0) {
		dup2(pipeTo[0], STDIN_FILENO);
		dup2(pipeFrom[1], STDOUT_FILENO);

		close(pipeTo[1]);
		close(pipeFrom[0]);

		execl(path, path, nullptr);

		perror("execl failed");
	}

	close(pipeTo[0]);
	close(pipeFrom[1]);

	engineIn = fdopen(pipeTo[1], "w");
	engineOut = fdopen(pipeFrom[0], "r");

	fprintf(engineIn, "uci\n");
	fflush(engineIn);

	char buffer[6];
	while (fgets(buffer, sizeof(buffer), engineOut)) {
		if (std::string(buffer).find("uciok") != std::string::npos)
			break;
	}
}

UCIEngine::~UCIEngine() {
	fprintf(engineIn, "quit\n");
	fflush(engineIn);
	fclose(engineIn);
	fclose(engineOut);
}

chess::Move UCIEngine::BestMove(const chess::Board& board) {
	fprintf(engineIn, ("position fen " + board.getFen() + "\n").c_str());
	fflush(engineIn);

	fprintf(engineIn, "go depth %d\n", depth);
	fflush(engineIn);

	char buffer[4096];
	while (fgets(buffer, sizeof(buffer), engineOut)) {
		std::cout << buffer;

		std::string line(buffer);

		if (line.starts_with("bestmove")) {
			std::string uci = line.substr(9, line.find(' ', 9) - 9);
			chess::Move bestMove = chess::uci::uciToMove(board, uci);
			return bestMove;
		}
	}

	return chess::Move::NO_MOVE;
}



void UCIEngine::NewGame() {
	fprintf(engineIn, "ucinewgamee");
	fflush(engineIn);
}
