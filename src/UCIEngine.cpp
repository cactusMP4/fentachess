#include "UCIEngine.h"

#include <string>



#ifdef _MSC_VER

#include <windows.h>
#include <fcntl.h>
#include <io.h>

#else

#include <unistd.h>

#endif

UCIEngine::UCIEngine(const char* path, int depth) :
	depth(depth) {

#ifdef _MSC_VER
	HANDLE childStdInRead;
	HANDLE childStdInWrite;

	HANDLE childStdOutRead;
	HANDLE childStdOutWrite;

	SECURITY_ATTRIBUTES sa{};
	sa.nLength = sizeof(sa);
	sa.bInheritHandle = TRUE;

	CreatePipe(
		&childStdOutRead,
		&childStdOutWrite,
		&sa,
		0
	);

	CreatePipe(
		&childStdInRead,
		&childStdInWrite,
		&sa,
		0
	);

	STARTUPINFOA si{};
	si.cb = sizeof(si);

	si.dwFlags |= STARTF_USESTDHANDLES;

	si.hStdInput = childStdInRead;
	si.hStdOutput = childStdOutWrite;

	PROCESS_INFORMATION pi{};

	CreateProcessA(nullptr, (LPSTR)path, nullptr, nullptr, TRUE, 0, nullptr, nullptr, &si, &pi);

	CloseHandle(childStdInRead);
	CloseHandle(childStdOutWrite);

	engineOut = _fdopen(_open_osfhandle((intptr_t)childStdOutRead, _O_RDONLY), "r");
	engineIn = _fdopen(_open_osfhandle((intptr_t)childStdInWrite, _O_WRONLY), "w");
#else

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
#endif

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
	std::string fen = board.getFen();
	fprintf(engineIn, "position fen rnbqkbnr/pppppppp/8/8/4P3/8/PPPP1PPP/RNBQKBNR b KQkq - 0 1\n");
	fflush(engineIn);

	fprintf(engineIn, "go depth %d\n", depth);
	fflush(engineIn);

	char buffer[4096];
	while (fgets(buffer, sizeof(buffer), engineOut)) {
		std::cout << buffer;

		std::string line(buffer);

		if (line.rfind("bestmove", 0) == 0) {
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
