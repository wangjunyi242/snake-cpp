#include "board.hpp"

#include <stdexcept>

namespace snake {

Board::Board(int width, int height) : width_(width), height_(height) {
    if (width < 1 || height < 1) {
        throw std::invalid_argument("Board dimensions must be positive.");
    }
    occupied_.resize(static_cast<std::size_t>(width) * height);
}

bool Board::contains(Position cell) const {
    return cell.x >= 0 && cell.x < width_ && cell.y >= 0 && cell.y < height_;
}

std::size_t Board::index(Position cell) const {
    return static_cast<std::size_t>(cell.y) * width_ + cell.x;
}

bool Board::occupied(Position cell) const {
    return occupied_[index(cell)];
}

void Board::setOccupied(Position cell, bool occupied) {
    occupied_[index(cell)] = occupied;
}

std::optional<Position> Board::randomFreeCell(std::mt19937& generator) const {
    std::vector<Position> freeCells;
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            const Position cell{x, y};
            if (!occupied(cell)) {
                freeCells.push_back(cell);
            }
        }
    }

    if (freeCells.empty()) {
        return std::nullopt;
    }
    std::uniform_int_distribution<std::size_t> pick(0, freeCells.size() - 1);
    return freeCells[pick(generator)];
}

}  // namespace snake
