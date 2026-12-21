#include <stdio.h>

// Positional arguments

void create_window_bad(
    const char *title,
    int width,
    int height,
    bool fullscreen,
    bool resizable,
    bool vsync
) {
    printf("%s %dx%d fullscreen=%d resizable=%d vsync=%d\n",
           title, width, height, fullscreen, resizable, vsync);
}

void demo_bad() {
    create_window_bad("Game", 1920, 1080, false, true, true);
}

// Named options

typedef struct {
    int width, height;
    bool fullscreen;
    bool resizable;
    bool vsync;
} WindowOptions;

void create_window(const char *name, WindowOptions opts) {
    create_window_bad(name, opts.width, opts.height, opts.fullscreen, opts.resizable, opts.vsync);
}

void demo_named_args() {
    create_window(
        "Game",
        (WindowOptions){.width = 1920, .height = 1080, .vsync = true, .resizable = true}
    );
}

int main() {
    demo_bad();
    demo_named_args();
}
