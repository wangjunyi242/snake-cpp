#include "game.hpp"

#include <exception>
#include <iostream>
#include <random>
#include <stdexcept>

namespace {

using snake::Board;
using snake::Direction;
using snake::Game;
using snake::Position;
using snake::Status;

void expect(bool condition, const char* message) {
    if (!condition) {
        throw std::runtime_error(message);
    }
}

void testMovementAndDirectionInput() {
    Game game(5, 3, 0);
    const Position initialHead = game.snake().head();
    const Position initialTail = game.snake().tail();
    const bool goUp = game.food() != Position{initialHead.x, initialHead.y - 1};
    const Position expectedHead{initialHead.x, initialHead.y + (goUp ? -1 : 1)};

    game.queueDirection(Direction::left);
    game.queueDirection(goUp ? Direction::up : Direction::down);
    game.queueDirection(goUp ? Direction::down : Direction::up);
    game.step();

    expect(game.snake().head() == expectedHead, "Only the first legal turn should apply.");
    expect(game.snake().size() == 3, "A move without food should preserve length.");
    expect(!game.board().occupied(initialTail), "A normal move should clear the old tail.");
    expect(game.board().occupied(expectedHead), "The new head should be occupied.");
    expect(game.score() == 0, "A move without food should preserve score.");
}

void testWallCollision() {
    Game game(4, 1, 0);
    const Position initialHead = game.snake().head();
    game.queueDirection(Direction::up);
    game.step();
    expect(game.status() == Status::wallCollision, "Moving out of bounds should end the game.");
    game.step();
    expect(game.snake().head() == initialHead, "Movement should stop at a wall collision.");
}

void testFoodPlacement() {
    Board board(3, 2);
    const Position freeCell{2, 1};
    for (int y = 0; y < board.height(); ++y) {
        for (int x = 0; x < board.width(); ++x) {
            const Position cell{x, y};
            board.setOccupied(cell, cell != freeCell);
        }
    }

    std::mt19937 generator(0);
    expect(board.randomFreeCell(generator) == freeCell, "Food must spawn in the free cell.");
    board.setOccupied(freeCell, true);
    expect(!board.randomFreeCell(generator), "A full board must have no food placement.");
}

void testGrowthAndFullBoard() {
    Game game(4, 1, 0);
    const Position initialTail = game.snake().tail();
    const auto initialInterval = game.moveInterval();
    expect(game.food() == Position{3, 0}, "The only free cell should contain food.");

    game.step();

    expect(game.snake().size() == 4, "Eating food should add one segment.");
    expect(game.snake().tail() == initialTail, "Growth should keep the old tail.");
    expect(game.score() == 1, "Eating food should add one point.");
    expect(game.moveInterval() < initialInterval, "Growth should shorten the move interval.");
    expect(game.status() == Status::boardFilled && !game.food(), "A full board should end in a win.");
}

Game afterTurningDown(bool eatOnDownMove) {
    // Find a deterministic layout without depending on a library's exact distribution output.
    for (unsigned seed = 0; seed < 10000; ++seed) {
        Game game(6, 5, seed);
        if (game.food() != Position{4, 2}) {
            continue;
        }
        game.step();
        game.queueDirection(Direction::down);
        game.step();
        const int expectedScore = eatOnDownMove ? 2 : 1;
        if (game.score() == expectedScore && game.food() != Position{3, 3}) {
            return game;
        }
    }
    throw std::runtime_error("Could not find the required food placement for collision tests.");
}

void turnBackTowardBody(Game& game) {
    game.queueDirection(Direction::left);
    game.step();
    game.queueDirection(Direction::up);
    game.step();
}

void testSelfCollision() {
    Game game = afterTurningDown(true);
    turnBackTowardBody(game);
    expect(game.score() == 2, "The collision setup should have two growth moves.");
    expect(game.status() == Status::selfCollision, "Moving into the body should end the game.");
    expect(game.snake().head() == Position{3, 3}, "A self-collision should preserve the last valid head.");
}

void testEnteringVacatedTail() {
    Game game = afterTurningDown(false);
    turnBackTowardBody(game);
    expect(game.status() == Status::running, "Moving into the vacating tail cell should be legal.");
    expect(game.snake().head() == Position{3, 2}, "The new head should enter the old tail cell.");
    expect(game.board().occupied({3, 2}), "The cell reused by the head should remain occupied.");
}

}  // namespace

int main() {
    try {
        testMovementAndDirectionInput();
        testWallCollision();
        testFoodPlacement();
        testGrowthAndFullBoard();
        testSelfCollision();
        testEnteringVacatedTail();
        std::cout << "All six Snake tests passed.\n";
    } catch (const std::exception& error) {
        std::cerr << "Test failed. " << error.what() << '\n';
        return 1;
    }
}
