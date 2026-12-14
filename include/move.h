#ifndef CPPPROJECT_MOVE_H
#define CPPPROJECT_MOVE_H

struct Move {
    int fromRow, fromCol;
    int toRow, toCol;
    bool isCapture;
    int capturedRow, capturedCol;

    Move();
    Move(int fr, int fc, int tr, int tc);
    Move(int fr, int fc, int tr, int tc, int cr, int cc);
};

#endif //CPPPROJECT_MOVE_H
