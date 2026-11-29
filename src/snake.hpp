#pragma once

#include <cstddef>
#include <deque>

namespace snake {

struct Position {
    int x;
    int y;

    bool operator==(Position other) const {
        return x == other.x && y == other.y;
    }

    bool operator!=(Position other) const {
        return !(*this == other);
    }
};

class Snake {
public:
    explicit Snake(Position head);

    Position head() const { return body_.front(); }
    Position tail() const { return body_.back(); }
    std::size_t size() const { return body_.size(); }
    const std::deque<Position>& body() const { return body_; }

    void advance(Position nextHead, bool grow);

private:
    std::deque<Position> body_;
};

}  // namespace snake
