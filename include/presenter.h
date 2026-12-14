#ifndef CPPPROJECT_PRESENTER_H
#define CPPPROJECT_PRESENTER_H

#include <SFML/Graphics.hpp>
#include <future>
#include <vector>
#include "board.h"

class Presenter {
    sf::RenderWindow window;
    sf::Font font;
    sf::CircleShape pieceShape;

    Board board;
    static constexpr int DEPTH = 4;
    static constexpr int MAX_THREADS = 4;

    int selectedRow = -1;
    int selectedCol = -1;
    std::vector<Move> legalMoves;

    bool compThinking = false;
    std::future<Move> compFuture;

    sf::Vector2f cellCenter(int row, int col);
    sf::Vector2i mouseToCell(int mx, int my);

    void handleEvents();
    void handleClick(int mx, int my);
    void tryPlayerMove(int r, int c);
    void process();
    void draw();
    void drawBoard();
    void drawHints();
    void drawPieces();
    void drawGameOver();

public:
    Presenter();
    void run();
};

#endif //CPPPROJECT_PRESENTER_H
