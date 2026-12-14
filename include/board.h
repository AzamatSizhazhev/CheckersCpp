#ifndef CPPPROJECT_BOARD_H
#define CPPPROJECT_BOARD_H

#include <vector>
#include "move.h"

const int BOARD_SIZE = 8;
const int CELL_SIZE = 80;
const int BOARD_PIXELS = BOARD_SIZE * CELL_SIZE;
const int WINDOW_WIDTH = BOARD_PIXELS;
const int WINDOW_HEIGHT = BOARD_PIXELS;

const char EMPTY = '.';
const char WHITE_MAN = 'w';
const char WHITE_KING = 'W';
const char BLACK_MAN = 'b';
const char BLACK_KING = 'B';

class Board {
    char cells[BOARD_SIZE][BOARD_SIZE];
    bool whiteTurn;
    bool chainCaptureActive;

    void generateManMoves(int r, int c, int dir, std::vector<Move>& moves, std::vector<Move>& captures, bool white) const;
    void generateKingMoves(int r, int c, std::vector<Move>& moves, std::vector<Move>& captures, bool white) const;
    bool hasAnyCapture() const;

public:
    Board();

    char get(int r, int c) const;
    void set(int r, int c, char value);

    bool isWhiteTurn() const;
    void switchTurn();
    bool isChainCaptureActive() const;

    bool isWhite(char c) const;
    bool isBlack(char c) const;
    bool isEmpty(char c) const;

    std::vector<Move> generateMoves() const;
    void applyMove(const Move& m);
    bool isGameOver() const;
    int evaluate() const;
};

#endif //CPPPROJECT_BOARD_H
