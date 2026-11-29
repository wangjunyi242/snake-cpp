#include "game.hpp"

#include <algorithm>
#include <stdexcept>

namespace snake {
namespace {

Position offset(Direction direction) {
    switch (direction) {
        case Direction::up: return {0, -1};
        case Direction::down: return {0, 1};
        case Direction::left: return {-1, 0};
        case Direction::right: return {1, 0};
    }
    throw std::invalid_argument("Invalid direction.");
}

}  // namespace

Game::Game(int width, int height, std::mt19937::result_type seed)
    : board_(width, height), snake_({width / 2, height / 2}), generator_(seed) {
    if (width < 4) {
        throw std::invalid_argument("The Snake board needs at least four columns.");
    }
    for (const Position cell : snake_.body()) {
        board_.setOccupied(cell, true);
    }
    food_ = board_.randomFreeCell(generator_);
}

std::chrono::milliseconds Game::moveInterval() const {
    constexpr int startMilliseconds = 180;
    constexpr int fastestMilliseconds = 65;
    constexpr int speedupPerFood = 7;
    return std::chrono::milliseconds{
        std::max(fastestMilliseconds, startMilliseconds - score_ * speedupPerFood)};
}

void Game::queueDirection(Direction direction) {
    if (nextDirection_ || direction == direction_) {
        return;
    }

    const Position current = offset(direction_);
    const Position requested = offset(direction);
    if (requested.x == -current.x && requested.y == -current.y) {
        return;
    }
    nextDirection_ = direction;
}

void Game::step() {
    if (status_ != Status::running) {
        return;
    }
    if (nextDirection_) {
        direction_ = *nextDirection_;
        nextDirection_.reset();
    }

    const Position head = snake_.head();
    const Position movement = offset(direction_);
    const Position nextHead{head.x + movement.x, head.y + movement.y};
    if (!board_.contains(nextHead)) {
        status_ = Status::wallCollision;
        return;
    }

    const bool growing = food_ == nextHead;
    const Position oldTail = snake_.tail();
    // On a non-growing move, the old tail vacates its cell on this tick.
    if (board_.occupied(nextHead) && (growing || nextHead != oldTail)) {
        status_ = Status::selfCollision;
        return;
    }

    snake_.advance(nextHead, growing);
    if (!growing) {
        board_.setOccupied(oldTail, false);
    }
    board_.setOccupied(nextHead, true);

    if (growing) {
        ++score_;
        food_ = board_.randomFreeCell(generator_);
        if (!food_) {
            status_ = Status::boardFilled;
        }
    }
}

}  // namespace snake
