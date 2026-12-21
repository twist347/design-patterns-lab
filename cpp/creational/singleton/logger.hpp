#pragma once

#include <print>
#include <string_view>

class Logger {
public:
    Logger() {
        std::println("logger created");
    }

    void log(std::string_view msg) {
        std::println("[{}] {}", ++seq_, msg);
    }

private:
    unsigned int seq_ = 0;
};
