#include <chrono>
#include <format>
#include <fstream>
#include <iostream>
#include <string>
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

inline std::string timestamp() {
    using namespace std::chrono;
    return std::format("{:%T}", floor<seconds>(std::chrono::system_clock::now()));
}

inline std::string prepend(std::string_view tag, std::string_view msg) {
    return std::format("[{}] {}", tag, msg);
}
