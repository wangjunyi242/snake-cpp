#include "game.hpp"
#include "terminal.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <random>
#include <sstream>
#include <string>

namespace {

using snake::Direction;
using snake::Game;
using snake::Position;
using snake::Status;

bool handleKeys(const std::string& keys, Game& game) {
    for (const char key : keys) {
        switch (key) {
            case 'w': case 'W': game.queueDirection(Direction::up); break;
            case 's': case 'S': game.queueDirection(Direction::down); break;
            case 'a': case 'A': game.queueDirection(Direction::left); break;
            case 'd': case 'D': game.queueDirection(Direction::right); break;
            case 'q': case 'Q': case '\x03': return false;
        }
    }
    return true;
}

void draw(const Game& game) {
    const auto& board = game.board();
    const Position head = game.snake().head();
    const auto food = game.food();
    const std::string border(board.width(), '-');
    std::ostringstream frame;
    frame << "\x1b[H+" << border << "+\n";
    for (int y = 0; y < board.height(); ++y) {
        frame << '|';
        for (int x = 0; x < board.width(); ++x) {
            const Position cell{x, y};
            if (cell == head) {
                frame << '@';
            } else if (board.occupied(cell)) {
                frame << 'o';
            } else if (food == cell) {
                frame << '*';
            } else {
                frame << ' ';
            }
        }
        frame << "|\n";
    }
    frame << '+' << border << "+\n"
          << "Score " << game.score() << "   Length " << game.snake().size()
          << "   Move interval " << game.moveInterval().count() << " ms\n";

    switch (game.status()) {
        case Status::running: frame << "WASD to steer | Q to quit"; break;
        case Status::wallCollision: frame << "Game over. You hit a wall."; break;
        case Status::selfCollision: frame << "Game over. You hit your own body."; break;
        case Status::boardFilled: frame << "You win. The board is full."; break;
    }
    std::cout << frame.str() << "\x1b[J" << std::flush;
}

void run() {
    using Clock = std::chrono::steady_clock;
    using Milliseconds = std::chrono::milliseconds;

    Game game(24, 14, std::random_device{}());
    snake::Terminal terminal;
    draw(game);
    auto nextMove = Clock::now() + game.moveInterval();

    while (game.status() == Status::running) {
        const auto now = Clock::now();
        if (now < nextMove) {
            const auto keys = terminal.readKeys(std::chrono::ceil<Milliseconds>(nextMove - now));
            if (!keys || !handleKeys(*keys, game)) {
                return;
            }
            continue;
        }

        game.step();
        nextMove = Clock::now() + game.moveInterval();
        draw(game);
    }
}

}  // namespace

int main() {
    try {
        run();
    } catch (const std::exception& error) {
        std::cerr << "Snake could not run. " << error.what() << '\n';
        return 1;
    }
}
