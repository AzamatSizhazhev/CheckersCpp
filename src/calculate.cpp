#include "calculate.h"
#include "errors.h"
#include <future>
#include <chrono>
#include <iostream>
#include <algorithm>

std::atomic<uint64_t> nodesVisited{0};
std::mutex alphaMutex;

int Calculate::minimax(Board board, int depth, int alpha, int beta, bool maximizing) {
    nodesVisited.fetch_add(1, std::memory_order_relaxed);

    if (depth == 0 || board.isGameOver())
        return board.evaluate();

    std::vector<Move> moves = board.generateMoves();

    if (maximizing) {
        int best = -1000000;
        bool pruned = false;
        for (size_t i = 0; i < moves.size() && !pruned; i++) {
            Board copy = board;
            copy.applyMove(moves[i]);
            int score = minimax(copy, depth - 1, alpha, beta, false);
            if (score > best) best = score;
            if (best > alpha) alpha = best;
            if (beta <= alpha) pruned = true;
        }
        return best;
    }
    int best = 1000000;
    bool pruned = false;
    for (size_t i = 0; i < moves.size() && !pruned; i++) {
        Board copy = board;
        copy.applyMove(moves[i]);
        int score = minimax(copy, depth - 1, alpha, beta, true);
        if (score < best) best = score;
        if (best < beta) beta = best;
        if (beta <= alpha) pruned = true;
    }
    return best;
}

std::pair<int, Move> Calculate::evaluateMove(const Board& board, Move m, int depth, int& sharedAlpha, std::mutex& alphaMutex) {
    try {
        int localAlpha;
        {
            std::lock_guard<std::mutex> lock(alphaMutex);
            localAlpha = sharedAlpha;
        }

        Board copy = board;
        copy.applyMove(m);
        int score = minimax(copy, depth - 1, localAlpha, 1000000, true);

        {
            std::lock_guard<std::mutex> lock(alphaMutex);
            if (score > sharedAlpha) sharedAlpha = score;
        }
        return std::make_pair(score, m);
    } catch (std::exception& e) {
        throw FutureError(e.what(), m.fromRow, m.fromCol);
    }
}

Move Calculate::chooseComputerMove(const Board& board, int depth, int maxThreads) {
    std::vector<Move> moves = board.generateMoves();
    if (moves.empty()) return Move();

    nodesVisited.store(0, std::memory_order_relaxed);

    int sharedAlpha = -1000000;
    std::vector<std::pair<int, Move>> results;
    results.reserve(moves.size());

    size_t launched = 0;
    while (launched < moves.size()) {
        size_t batch = std::min<size_t>(maxThreads, moves.size() - launched);

        std::vector<std::future<std::pair<int, Move>>> futures;
        futures.reserve(batch);

        for (size_t i = 0; i < batch; i++) {
            futures.push_back(std::async(std::launch::async,Calculate::evaluateMove, std::cref(board),
                    moves[launched + i], depth, std::ref(sharedAlpha), std::ref(alphaMutex)));
        }

        for (size_t i = 0; i < batch; i++)
            results.push_back(futures[i].get());

        launched += batch;
    }

    Move bestMove = moves[0];
    int bestScore = 1000000;
    for (size_t i = 0; i < results.size(); i++) {
        int score = results[i].first;
        Move m = results[i].second;
        if (score < bestScore) {
            bestScore = score;
            bestMove = m;
        }
    }
    return bestMove;
}