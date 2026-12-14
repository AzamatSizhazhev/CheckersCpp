#ifndef CPPPROJECT_CALCULATE_H
#define CPPPROJECT_CALCULATE_H

#include <atomic>
#include <mutex>
#include <utility>
#include "board.h"

extern std::atomic<uint64_t> nodesVisited;
extern std::mutex alphaMutex;

class Calculate {
public:
    static int minimax(Board board, int depth, int alpha, int beta, bool maximizing);
    static std::pair<int, Move> evaluateMove(const Board& board, Move m, int depth, int& sharedAlpha, std::mutex& alphaMutex);
    static Move chooseComputerMove(const Board& board, int depth, int maxThreads);
};

#endif //CPPPROJECT_CALCULATE_H