#include <print>
#include <string_view>

class Logger {
public:
    static Logger &instance() {
        static Logger logger;
        return logger;
    }

    Logger(const Logger &) = delete;
    Logger &operator=(const Logger &) = delete;

    Logger(Logger &&) noexcept = delete;
    Logger &operator=(Logger &&) noexcept = delete;

    void log(std::string_view msg) {
        std::println("[{}] {}", ++seq_, msg);
    }

private:
    Logger() {
        std::println("logger created");
    }

    ~Logger() = default;

    unsigned int seq_ = 0;
};

void handle_request() {
    Logger::instance().log("request received");
}

int main() {
    auto &logger = Logger::instance();

    logger.log("server started");
    handle_request();
    logger.log("server stopped");
}
