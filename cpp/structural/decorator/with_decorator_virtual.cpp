#include "logger.hpp"

#include <memory>
#include <cassert>
#include <string_view>
#include <utility>

using LoggerPtr = std::unique_ptr<Logger>;

class LoggerDecorator : public Logger {
public:
    explicit LoggerDecorator(LoggerPtr next) : next_{std::move(next)} {
        assert(next_);
    }

protected:
    LoggerPtr next_;
};

class PrefixLogger final : public LoggerDecorator {
public:
    PrefixLogger(LoggerPtr next, std::string tag)
        : LoggerDecorator{std::move(next)},
          tag_{std::move(tag)} {
    }

    bool log(std::string_view msg) override {
        return next_->log(prepend(tag_, msg));
    }

private:
    std::string tag_;
};

class TimestampLogger final : public LoggerDecorator {
public:
    using LoggerDecorator::LoggerDecorator;

    bool log(std::string_view msg) override {
        return next_->log(prepend(timestamp(), msg));
    }
};

LoggerPtr decorate(LoggerPtr logger) {
    logger = std::make_unique<PrefixLogger>(std::move(logger), "server");
    logger = std::make_unique<TimestampLogger>(std::move(logger));

    return std::make_unique<PrefixLogger>(std::move(logger), "INFO");
}

int main() {
    auto console = decorate(std::make_unique<ConsoleLogger>());
    auto file = decorate(std::make_unique<FileLogger>());

    if (!console->log("app started") || !file->log("app started")) {
        return 1;
    }
}
