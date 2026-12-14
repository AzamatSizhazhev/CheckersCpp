#include "presenter.h"
#include "calculate.h"
#include "errors.h"
#include <iostream>
#include <chrono>
#include <thread>

sf::Vector2f Presenter::cellCenter(int row, int col) {
    float x = col * CELL_SIZE + CELL_SIZE / 2;
    float y = row * CELL_SIZE + CELL_SIZE / 2;
    return sf::Vector2f(x, y);
}

sf::Vector2i Presenter::mouseToCell(int mx, int my) {
    int col = mx / CELL_SIZE;
    int row = my / CELL_SIZE;
    if (row < 0 || row >= BOARD_SIZE || col < 0 || col >= BOARD_SIZE)
        return sf::Vector2i(-1, -1);
    return sf::Vector2i(row, col);
}

void Presenter::handleEvents() {
    while (const std::optional event = window.pollEvent()) {
        if (event->is<sf::Event::Closed>())
            window.close();

        if (!compThinking)
            if (const sf::Event::MouseButtonPressed* mb = event->getIf<sf::Event::MouseButtonPressed>())
                if (mb->button == sf::Mouse::Button::Left)
                    handleClick(mb->position.x, mb->position.y);
    }
}

void Presenter::handleClick(int mx, int my) {
    sf::Vector2i cell = mouseToCell(mx, my);
    if (cell.x == -1) return;

    int r = cell.x;
    int c = cell.y;
    char ch = board.get(r, c);

    if (board.isWhiteTurn() && board.isWhite(ch)) {
        selectedRow = r;
        selectedCol = c;
        legalMoves = board.generateMoves();
    } else if (selectedRow != -1) {
        tryPlayerMove(r, c);
    }
}

void Presenter::tryPlayerMove(int r, int c) {
    bool moved = false;
    for (size_t i = 0; i < legalMoves.size() && !moved; i++) {
        if (legalMoves[i].fromRow == selectedRow && legalMoves[i].fromCol == selectedCol &&
            legalMoves[i].toRow == r && legalMoves[i].toCol == c) {
            board.applyMove(legalMoves[i]);
            moved = true;
        }
    }

    if (board.isChainCaptureActive() && board.isWhiteTurn()) {
        legalMoves = board.generateMoves();
    } else {
        selectedRow = -1;
        selectedCol = -1;
        legalMoves.clear();
    }
}

void Presenter::process() {
    if (!board.isWhiteTurn() && !board.isGameOver() && !compThinking) {
        compThinking = true;
        compFuture = std::async(std::launch::async,Calculate::chooseComputerMove, std::cref(board), DEPTH, MAX_THREADS);
    }

    if (compThinking &&
        compFuture.wait_for(std::chrono::milliseconds(0)) == std::future_status::ready) {
        try {
            Move compMove = compFuture.get();

            std::cout << "nodes visited: "
                      << nodesVisited.load() << "\n";

            std::this_thread::sleep_for(std::chrono::milliseconds(1000));

            if (compMove.fromRow != -1)
                board.applyMove(compMove);
        } catch (FutureError& e) {
            std::cerr << "Failure on move from (" << e.from_row() << "," << e.from_col() << "): " << e.what() << '\n';
        } catch (std::exception& e) {
            std::cerr << "Unexpected calculation error: " << e.what() << '\n';
        }

        compThinking = false;
    }
}

void Presenter::draw() {
    window.clear(sf::Color(40, 40, 40));
    drawBoard();
    drawHints();
    drawPieces();
    drawGameOver();
}

void Presenter::drawBoard() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            sf::RectangleShape cellShape(sf::Vector2f(CELL_SIZE, CELL_SIZE));
            cellShape.setPosition(sf::Vector2f(c * CELL_SIZE, r * CELL_SIZE));

            bool dark = (r + c) % 2 == 1;
            cellShape.setFillColor(dark
                ? sf::Color(139, 69, 19)
                : sf::Color(245, 222, 179));

            if (r == selectedRow && c == selectedCol)
                cellShape.setFillColor(sf::Color(100, 200, 100));

            window.draw(cellShape);
        }
    }
}

void Presenter::drawHints() {
    if (selectedRow == -1) return;

    for (size_t i = 0; i < legalMoves.size(); i++) {
        if (legalMoves[i].fromRow == selectedRow && legalMoves[i].fromCol == selectedCol) {
            sf::CircleShape hint(CELL_SIZE * 0.15);
            hint.setOrigin(sf::Vector2f(CELL_SIZE * 0.15, CELL_SIZE * 0.15));
            hint.setPosition(cellCenter(legalMoves[i].toRow, legalMoves[i].toCol));
            hint.setFillColor(sf::Color(100, 200, 100, 180));
            window.draw(hint);
        }
    }
}

void Presenter::drawPieces() {
    for (int r = 0; r < BOARD_SIZE; r++) {
        for (int c = 0; c < BOARD_SIZE; c++) {
            char ch = board.get(r, c);

            if (ch != EMPTY) {
                sf::CircleShape piece = pieceShape;
                piece.setPosition(cellCenter(r, c));

                if (ch == WHITE_MAN) {
                    piece.setFillColor(sf::Color(240, 240, 240));
                    piece.setOutlineColor(sf::Color(100, 100, 100));
                    piece.setOutlineThickness(2);
                } else if (ch == WHITE_KING) {
                    piece.setFillColor(sf::Color(240, 240, 240));
                    piece.setOutlineColor(sf::Color(255, 215, 0));
                    piece.setOutlineThickness(4);
                } else if (ch == BLACK_MAN) {
                    piece.setFillColor(sf::Color(40, 40, 40));
                    piece.setOutlineColor(sf::Color(100, 100, 100));
                    piece.setOutlineThickness(2);
                } else if (ch == BLACK_KING) {
                    piece.setFillColor(sf::Color(40, 40, 40));
                    piece.setOutlineColor(sf::Color(255, 215, 0));
                    piece.setOutlineThickness(4);
                }

                window.draw(piece);
            }
        }
    }
}

void Presenter::drawGameOver() {
    if (!board.isGameOver()) return;

    std::string winnerText = board.isWhiteTurn() ? "BLACK WINS" : "WHITE WINS";
    sf::String winnerString = sf::String::fromUtf8(winnerText.begin(), winnerText.end());

    sf::Text gameOver(font);
    gameOver.setString(winnerString);
    gameOver.setCharacterSize(60);
    gameOver.setFillColor(sf::Color::Yellow);

    sf::FloatRect textBounds = gameOver.getLocalBounds();
    gameOver.setOrigin(sf::Vector2f(textBounds.position.x + textBounds.size.x / 2.0, textBounds.position.y + textBounds.size.y / 2.0));
    gameOver.setPosition(sf::Vector2f(BOARD_PIXELS / 2.0, BOARD_PIXELS / 2.0));

    window.draw(gameOver);
}

Presenter::Presenter()
    : window(sf::VideoMode({WINDOW_WIDTH, WINDOW_HEIGHT}), "Checkers: Human vs Computer"),
      pieceShape(CELL_SIZE * 0.35) {
    pieceShape.setOrigin(sf::Vector2f(CELL_SIZE * 0.35, CELL_SIZE * 0.35));

    if (!font.openFromFile("assets/Arial Unicode.ttf")) {
        throw FontLoadError("assets/Arial Unicode.ttf");
    }
}

void Presenter::run() {
    try {
        while (window.isOpen()) {
            handleEvents();
            process();
            draw();
            window.display();
        }
    } catch (std::exception& e) {
        std::cerr << "Unexpected error: " << e.what() << '\n';
    }
}