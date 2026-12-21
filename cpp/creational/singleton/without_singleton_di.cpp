#include "logger.hpp"

void handle_request(Logger &logger) {
    logger.log("request received");
}

int main() {
    Logger logger;

    logger.log("server started");
    handle_request(logger);
    logger.log("server stopped");
}
