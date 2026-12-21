// - create_logger() depends on every concrete logger.
// - New app types default to FileLogger until the factory is updated.

#include <fstream>
#include <ios>
#include <iostream>
#include <memory>
#include <ostream>
#include <string_view>

struct Logger {
    virtual ~Logger() = default;
    virtual bool log(std::string_view msg) = 0;
};

struct ConsoleLogger final : Logger {
    bool log(std::string_view msg) override {
        std::cout << msg << std::endl;
        return std::cout.good();
    }
};

class FileLogger final : public Logger {
public:
    bool log(std::string_view msg) override {
        file_ << msg << std::endl;
        return file_.good();
    }
private:
    std::ofstream file_{"server.log", std::ios::app};
};

enum class AppType {
    Console,
    Server,
};

std::unique_ptr<Logger> create_logger(AppType type) {
    if (type == AppType::Console) {
        return std::make_unique<ConsoleLogger>();
    }
    return std::make_unique<FileLogger>();
}

class App {
public:
    explicit App(AppType type) : type_{type} {
    }

    bool run() const {
        auto logger = create_logger(type_);

        if (!logger->log("app started")) {
            return false;
        }

        // app logic

        return logger->log("app stopped");
    }

private:
    AppType type_;
};

int main() {
    App console{AppType::Console};
    App server{AppType::Server};

    if (!console.run() || !server.run()) {
        std::cerr << "failed to write to log\n";
        return 1;
    }
}
