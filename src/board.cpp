#include "board.h"

void Board::generateManMoves(int r, int c, int dir, std::vector<Move>& moves, std::vector<Move>& captures, bool white) const {
    int nr = r + dir;
    if (nr >= 0 && nr < BOARD_SIZE)
        for (int dc = -1; dc <= 1; dc += 2) {
            int nc = c + dc;
            if (nc >= 0 && nc < BOARD_SIZE && cells[nr][nc] == EMPTY)
                moves.push_back(Move(r, c, nr, nc));
        }

    int cr = r + 2 * dir;
    if (cr >= 0 && cr < BOARD_SIZE)
        for (int dc = -1; dc <= 1; dc += 2) {
            int cc = c + 2 * dc;
            if (cc >= 0 && cc < BOARD_SIZE) {
                char mid = cells[r + dir][c + dc];
                if (cells[cr][cc] == EMPTY &&
                    ((white && isBlack(mid)) || (!white && isWhite(mid))))
                    captures.push_back(Move(r, c, cr, cc,
                                            r + dir, c + dc));
            }
        }
}

void Board::generateKingMoves(int r, int c, std::vector<Move>& moves, std::vector<Move>& captures, bool white) const {
    int dirs[4][2] = {{-1,-1},{-1,1},{1,-1},{1,1}};
    for (int d = 0; d < 4; d++) {
        int dr = dirs[d][0];
        int dc = dirs[d][1];

        int nr = r + dr;
        int nc = c + dc;
        while (nr >= 0 && nr < BOARD_SIZE && nc >= 0 && nc < BOARD_SIZE
               && cells[nr][nc] == EMPTY) {
            moves.push_back(Move(r, c, nr, nc));
            nr += dr;
            nc += dc;
        }

        int mr = r + dr;
        int mc = c + dc;
        while (mr >= 0 && mr < BOARD_SIZE && mc >= 0 && mc < BOARD_SIZE
               && cells[mr][mc] == EMPTY) {
            mr += dr;
            mc += dc;
        }

        if (mr >= 0 && mr < BOARD_SIZE && mc >= 0 && mc < BOARD_SIZE) {
            char mid = cells[mr][mc];
            if ((white && isBlack(mid)) || (!white && isWhite(mid))) {
                int tr = mr + dr;
                int tc = mc + dc;
                while (tr >= 0 && tr < BOARD_SIZE && tc >= 0 && tc < BOARD_SIZE
                       && cells[tr][tc] == EMPTY) {
                    captures.push_back(Move(r, c, tr, tc, mr, mc));
                    tr += dr;
                    tc += dc;
                }
            }
        }
    }
}

bool Board::hasAnyCapture() const {
    std::vector<Move> dummyMoves;
    std::vector<Move> nextCaptures;

    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++) {
            char cell = cells[r][c];

            bool belongsToCurrent = false;
            if (whiteTurn && isWhite(cell)) belongsToCurrent = true;
            if (!whiteTurn && isBlack(cell)) belongsToCurrent = true;

            if (belongsToCurrent) {
                if (cell == WHITE_MAN) {
                    generateManMoves(r, c, -1, dummyMoves, nextCaptures, true);
                } else if (cell == WHITE_KING) {
                    generateKingMoves(r, c, dummyMoves, nextCaptures, true);
                } else if (cell == BLACK_MAN) {
                    generateManMoves(r, c, 1, dummyMoves, nextCaptures, false);
                } else if (cell == BLACK_KING) {
                    generateKingMoves(r, c, dummyMoves, nextCaptures, false);
                }
            }
        }
    return !nextCaptures.empty();
}

Board::Board() : whiteTurn(true), chainCaptureActive(false) {
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            cells[r][c] = EMPTY;

    for (int r = 0; r < 3; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            if ((r + c) % 2 == 1)
                cells[r][c] = BLACK_MAN;

    for (int r = 5; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++)
            if ((r + c) % 2 == 1)
                cells[r][c] = WHITE_MAN;
}

char Board::get(int r, int c) const {
    if (r < 0 || r >= BOARD_SIZE || c < 0 || c >= BOARD_SIZE) return EMPTY;
    return cells[r][c];
}

void Board::set(int r, int c, char value) { cells[r][c] = value; }

bool Board::isWhiteTurn() const { return whiteTurn; }
void Board::switchTurn() { whiteTurn = !whiteTurn; }
bool Board::isChainCaptureActive() const { return chainCaptureActive; }

bool Board::isWhite(char c) const {
    return c == WHITE_MAN || c == WHITE_KING;
}
bool Board::isBlack(char c) const {
    return c == BLACK_MAN || c == BLACK_KING;
}
bool Board::isEmpty(char c) const { return c == EMPTY; }

std::vector<Move> Board::generateMoves() const {
    std::vector<Move> moves;
    std::vector<Move> captures;

    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            char cell = cells[r][c];

            bool belongsToCurrent = false;
            if (whiteTurn && isWhite(cell)) belongsToCurrent = true;
            if (!whiteTurn && isBlack(cell)) belongsToCurrent = true;

            if (belongsToCurrent) {
                if (cell == WHITE_MAN) {
                    generateManMoves(r, c, -1, moves, captures, true);
                } else if (cell == WHITE_KING) {
                    generateKingMoves(r, c, moves, captures, true);
                } else if (cell == BLACK_MAN) {
                    generateManMoves(r, c, 1, moves, captures, false);
                } else if (cell == BLACK_KING) {
                    generateKingMoves(r, c, moves, captures, false);
                }
            }
        }
    }

    if (!captures.empty()) return captures;
    return moves;
}

void Board::applyMove(const Move& m) {
    char piece = cells[m.fromRow][m.fromCol];
    cells[m.fromRow][m.fromCol] = EMPTY;

    if (m.isCapture)
        cells[m.capturedRow][m.capturedCol] = EMPTY;

    bool promoted = false;
    if (piece == WHITE_MAN && m.toRow == 0) {
        piece = WHITE_KING;
        promoted = true;
    } else if (piece == BLACK_MAN && m.toRow == BOARD_SIZE - 1) {
        piece = BLACK_KING;
        promoted = true;
    }

    cells[m.toRow][m.toCol] = piece;

    if (m.isCapture && !promoted) {
        if (hasAnyCapture()) {
            chainCaptureActive = true;
            return;
        }
    }

    chainCaptureActive = false;
    switchTurn();
}

bool Board::isGameOver() const {
    Board copy = *this;
    std::vector<Move> moves = copy.generateMoves();
    if (moves.empty()) return true;

    int whiteCount = 0, blackCount = 0;
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++) {
            if (isWhite(cells[r][c])) whiteCount++;
            if (isBlack(cells[r][c])) blackCount++;
        }
    return whiteCount == 0 || blackCount == 0;
}

int Board::evaluate() const {
    int score = 0;
    for (int r = 0; r < BOARD_SIZE; r++)
        for (int c = 0; c < BOARD_SIZE; c++) {
            char cell = cells[r][c];
            if (cell == WHITE_MAN) score += 10 + (BOARD_SIZE - 1 - r);
            else if (cell == WHITE_KING) score += 30;
            else if (cell == BLACK_MAN) score -= 10 + r;
            else if (cell == BLACK_KING) score -= 30;
        }
    return score;
}