#pragma once

#include <chrono>
#include <optional>
#include <string>
#include <termios.h>

namespace snake {

class Terminal {
public:
    Terminal();
    ~Terminal();

    Terminal(const Terminal&) = delete;
    Terminal& operator=(const Terminal&) = delete;

    // Returns no value when the terminal disconnects, or an empty string on timeout.
    std::optional<std::string> readKeys(std::chrono::milliseconds timeout) const;

private:
    termios savedMode_{};
};

}  // namespace snake
