#pragma once

#include "snake.hpp"

#include <optional>
#include <random>
#include <vector>

namespace snake {

class Board {
public:
    Board(int width, int height);

    int width() const { return width_; }
    int height() const { return height_; }
    bool contains(Position cell) const;

    // Occupancy methods expect an in-bounds cell.
    bool occupied(Position cell) const;
    void setOccupied(Position cell, bool occupied);
    std::optional<Position> randomFreeCell(std::mt19937& generator) const;

private:
    std::size_t index(Position cell) const;

    int width_;
    int height_;
    std::vector<bool> occupied_;
};

}  // namespace snake
