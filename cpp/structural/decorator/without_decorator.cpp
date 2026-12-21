// - Each new option requires changes to log_msg().
// - All callers share the same prefix order.

#include "logger.hpp"
#include <string>
#include <string_view>

struct Options {
    std::string_view level;
    bool show_time = false;
    std::string_view app;
};

bool log_msg(Logger &out, std::string_view msg, const Options &opts) {
    std::string line{msg};

    if (!opts.level.empty()) {
        line = prepend(opts.level, line);
    }

    if (opts.show_time) {
        line = prepend(timestamp(), line);
    }

    if (!opts.app.empty()) {
        line = prepend(opts.app, line);
    }

    return out.log(line);
}

int main() {
    ConsoleLogger console;
    FileLogger file;

    Options opts{
        .level = "INFO",
        .show_time = true,
        .app = "server"
    };

    if (!log_msg(console, "app started", opts) || !log_msg(file, "app started", opts)) {
        return 1;
    }
}
