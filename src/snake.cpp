#include "snake.hpp"

namespace snake {

Snake::Snake(Position head)
    : body_{head, {head.x - 1, head.y}, {head.x - 2, head.y}} {}

void Snake::advance(Position nextHead, bool grow) {
    body_.push_front(nextHead);
    if (!grow) {
        body_.pop_back();
    }
}

}  // namespace snake
