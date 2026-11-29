#pragma once

#include "board.hpp"
#include "snake.hpp"

#include <chrono>
#include <optional>
#include <random>

namespace snake {

enum class Direction { up, down, left, right };
enum class Status { running, wallCollision, selfCollision, boardFilled };

class Game {
public:
    Game(int width, int height, std::mt19937::result_type seed);

    const Board& board() const { return board_; }
    const Snake& snake() const { return snake_; }
    std::optional<Position> food() const { return food_; }
    Status status() const { return status_; }
    int score() const { return score_; }
    std::chrono::milliseconds moveInterval() const;

    void queueDirection(Direction direction);
    void step();

private:
    Board board_;
    Snake snake_;
    std::mt19937 generator_;
    std::optional<Position> food_;
    Direction direction_ = Direction::right;
    std::optional<Direction> nextDirection_;
    Status status_ = Status::running;
    int score_ = 0;
};

}  // namespace snake
