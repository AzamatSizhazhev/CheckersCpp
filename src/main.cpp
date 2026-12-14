#include "presenter.h"
#include "calculate.h"
#include "errors.h"
#include <iostream>
#include <string>

void runBenchmark(int depth, int maxThreads, int runs) {
    Board board;
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            board.set(r, c, EMPTY);

    board.set(0, 2, WHITE_KING);
    board.set(0, 4, WHITE_KING);
    board.set(4, 2, WHITE_MAN);
    board.set(4, 4, WHITE_MAN);

    board.set(6, 0, BLACK_MAN);
    board.set(6, 2, BLACK_MAN);
    board.set(6, 4, BLACK_MAN);
    board.set(6, 6, BLACK_MAN);
    board.set(5, 3, BLACK_MAN);

    // std::vector<Move> m = board.generateMoves();
    // std::cout << m.size() << std::endl;

    Calculate::chooseComputerMove(board, depth, maxThreads);

    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    for (int i = 0; i < runs; i++) {
        Board copy = board;
        Calculate::chooseComputerMove(copy, depth, maxThreads);
    }
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();

    long long ms = std::chrono::duration_cast<std::chrono::microseconds>(end - start).count();

    std::cout << "threads=" << maxThreads << "  depth=" << depth << "  avg=" << (ms / runs) << " mcs"
                << "  nodes=" << nodesVisited.load() << '\n';
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--bench") {
        const int depth = 10;
        const int runs = 5;
        for (int t = 1; t <= 16; t ++)
            runBenchmark(depth, t, runs);
        return 0;
    }

    try {
        Presenter presenter;
        presenter.run();
    } catch (const FontLoadError& e) {
        std::cerr << e.what() << '\n';
        return 1;
    } catch (const GameError& e) {
        std::cerr << "Game error: " << e.what() << '\n';
        return 1;
    }

    std::cout << std::thread::hardware_concurrency();
    return 0;
}