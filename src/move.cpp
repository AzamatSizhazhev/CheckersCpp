#include "move.h"

Move::Move()
    : fromRow(-1), fromCol(-1),
      toRow(-1), toCol(-1),
      isCapture(false),
      capturedRow(-1), capturedCol(-1) {}

Move::Move(int fr, int fc, int tr, int tc)
    : fromRow(fr), fromCol(fc),
      toRow(tr), toCol(tc),
      isCapture(false),
      capturedRow(-1), capturedCol(-1) {}

Move::Move(int fr, int fc, int tr, int tc, int cr, int cc)
    : fromRow(fr), fromCol(fc),
      toRow(tr), toCol(tc),
      isCapture(true),
      capturedRow(cr), capturedCol(cc) {}