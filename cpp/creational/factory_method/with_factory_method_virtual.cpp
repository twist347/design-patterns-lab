#include <fstream>
#include <iostream>
#include <memory>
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

class App {
public:
    virtual ~App() = default;

    bool run() const {
        auto logger = create_logger();

        if (!logger->log("app started")) {
            return false;
        }

        // app logic

        return logger->log("app stopped");
    }

protected:
    virtual std::unique_ptr<Logger> create_logger() const = 0;
};

class ConsoleApp final : public App {
protected:
    std::unique_ptr<Logger> create_logger() const override {
        return std::make_unique<ConsoleLogger>();
    }
};

class ServerApp final : public App {
protected:
    std::unique_ptr<Logger> create_logger() const override {
        return std::make_unique<FileLogger>();
    }
};

int main() {
    ConsoleApp console;
    ServerApp server;

    if (!console.run() || !server.run()) {
        std::cerr << "failed to write to log\n";
        return 1;
    }
}
