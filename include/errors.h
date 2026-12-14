#ifndef CPPPROJECT_ERRORS_H
#define CPPPROJECT_ERRORS_H

#include <stdexcept>
#include <string>

class GameError : public std::runtime_error {
public:
    explicit GameError(const std::string& message) : std::runtime_error(message) {}
    virtual ~GameError() = default;
};

class FontLoadError : public GameError {
    std::string path_;
public:
    explicit FontLoadError(const std::string& path)
        : GameError("Failed to load font from path: " + path), path_(path) {}
    const std::string& path() const { return path_; }
};

class CompError : public GameError {
public:
    explicit CompError(const std::string& message)
        : GameError("Calculation error: " + message) {}
};

class FutureError : public CompError {
    int fromRow, fromCol;
public:
    FutureError(const std::string& message, int fr, int fc) : CompError("future: " + message + " from " + std::to_string(fr) + ", " + std::to_string(fc)),
          fromRow(fr), fromCol(fc) {}
    int from_row() const { return fromRow; }
    int from_col() const { return fromCol; }
};

#endif //CPPPROJECT_ERRORS_H
