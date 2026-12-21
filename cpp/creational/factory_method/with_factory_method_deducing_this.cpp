#include <fstream>
#include <iostream>
#include <string_view>

struct ConsoleLogger {
    bool log(std::string_view msg) {
        std::cout << msg << std::endl;
        return std::cout.good();
    }
};

class FileLogger {
public:
    bool log(std::string_view msg) {
        file_ << msg << std::endl;
        return file_.good();
    }

private:
    std::ofstream file_{"server.log", std::ios::app};
};

struct App {
    bool run(this const auto &self) {
        auto logger = self.create_logger();

        if (!logger.log("app started")) {
            return false;
        }

        // app logic

        return logger.log("app stopped");
    }
};

struct ConsoleApp : App {
    ConsoleLogger create_logger() const {
        return {};
    }
};

struct ServerApp : App {
    FileLogger create_logger() const {
        return {};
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
