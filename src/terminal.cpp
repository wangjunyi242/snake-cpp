#include "terminal.hpp"

#include <cerrno>
#include <iostream>
#include <poll.h>
#include <stdexcept>
#include <system_error>
#include <unistd.h>

namespace snake {

Terminal::Terminal() {
    if (!isatty(STDIN_FILENO) || !isatty(STDOUT_FILENO)) {
        throw std::runtime_error("Run Snake in an interactive terminal.");
    }
    if (tcgetattr(STDIN_FILENO, &savedMode_) == -1) {
        throw std::system_error(errno, std::generic_category(), "Reading terminal settings");
    }

    termios inputMode = savedMode_;
    // Read individual keystrokes, including Ctrl+C, without waiting for Enter.
    inputMode.c_lflag &= ~(ICANON | ECHO | ISIG | IEXTEN);
    inputMode.c_iflag &= ~IXON;
    inputMode.c_cc[VMIN] = 0;
    inputMode.c_cc[VTIME] = 0;
    if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &inputMode) == -1) {
        throw std::system_error(errno, std::generic_category(), "Setting terminal input mode");
    }
    std::cout << "\x1b[2J\x1b[H\x1b[?25l" << std::flush;
}

Terminal::~Terminal() {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &savedMode_);
    std::cout << "\x1b[?25h\n" << std::flush;
}

std::optional<std::string> Terminal::readKeys(std::chrono::milliseconds timeout) const {
    pollfd input{STDIN_FILENO, POLLIN, 0};
    const int ready = poll(&input, 1, static_cast<int>(timeout.count()));
    if (ready < 0 && errno != EINTR) {
        throw std::system_error(errno, std::generic_category(), "Polling terminal input");
    }
    if (ready <= 0) {
        return std::string{};
    }
    if (input.revents & (POLLHUP | POLLERR | POLLNVAL)) {
        return std::nullopt;
    }

    char keys[64];
    const ssize_t count = read(STDIN_FILENO, keys, sizeof(keys));
    if (count < 0 && errno != EINTR && errno != EAGAIN) {
        throw std::system_error(errno, std::generic_category(), "Reading keyboard input");
    }
    return count > 0 ? std::string(keys, static_cast<std::size_t>(count)) : std::string{};
}

}  // namespace snake
