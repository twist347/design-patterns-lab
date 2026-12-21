#include <stdio.h>

typedef enum : unsigned int {
    LOG_DEBUG,
    LOG_INFO,
    LOG_WARN,
    LOG_ERROR,
    LOG_LEVEL_COUNT
} LogLevel;

// Demo 1: look up a single string.

const char *log_level_name(LogLevel level) {
    static const char *const names[LOG_LEVEL_COUNT] = {
        [LOG_DEBUG] = "DEBUG",
        [LOG_INFO]  = "INFO",
        [LOG_WARN]  = "WARN",
        [LOG_ERROR] = "ERROR",
    };

    if (level >= LOG_LEVEL_COUNT || names[level] == nullptr) {
        return "UNKNOWN";
    }

    return names[level];
}

void demo_names() {
    puts(log_level_name(LOG_INFO));
    puts(log_level_name(LOG_ERROR));
    puts(log_level_name((LogLevel)99));
}

// Demo 2: look up several properties in one table.

typedef struct {
    const char *name;
    const char *color;
    int priority;
} LogInfo;

void demo_log_info() {
    static const LogInfo log_table[LOG_LEVEL_COUNT] = {
        [LOG_DEBUG] = {"DEBUG", "gray",   0},
        [LOG_INFO]  = {"INFO",  "green",  1},
        [LOG_WARN]  = {"WARN",  "yellow", 2},
        [LOG_ERROR] = {"ERROR", "red",    3},
    };

    const LogInfo *info = &log_table[LOG_WARN];
    printf("%s: color=%s, priority=%d\n", info->name, info->color, info->priority);
}

int main() {
    demo_names();
    demo_log_info();
}
