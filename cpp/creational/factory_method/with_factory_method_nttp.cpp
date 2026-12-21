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

template <auto create_logger>
struct App {
    bool run() const {
        auto logger = create_logger();

        if (!logger.log("app started")) {
            return false;
        }

        // app logic

        return logger.log("app stopped");
    }
};

using ConsoleApp = App<[] { return ConsoleLogger{}; }>;
using ServerApp = App<[] { return FileLogger{}; }>;

int main() {
    ConsoleApp console;
    ServerApp server;

    if (!console.run() || !server.run()) {
        std::cerr << "failed to write to log\n";
        return 1;
    }
}
