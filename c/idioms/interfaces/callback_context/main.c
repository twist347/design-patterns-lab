#include <stdio.h>

typedef void (*ClickHandler)(const char *label, void *ctx);

typedef struct {
    ClickHandler fn;
    // The caller owns the context and must keep it alive while the handler is in use.
    void *ctx;
} ClickCallback;

typedef struct {
    const char *label;
    ClickCallback on_click;
} Button;

void button_click(const Button *button) {
    const ClickCallback callback = button->on_click;

    if (callback.fn != nullptr) {
        callback.fn(button->label, callback.ctx);
    }
}

void count_click(const char *label, void *ctx) {
    unsigned *count = ctx;
    ++(*count);
    printf("%s click #%u\n", label, *count);
}

int main() {
    unsigned save_clicks = 0;
    unsigned open_clicks = 0;

    Button save = {
        .label = "Save",
        .on_click = {.fn = count_click, .ctx = &save_clicks},
    };

    Button open = {
        .label = "Open",
        .on_click = {.fn = count_click, .ctx = &open_clicks},
    };

    button_click(&save);
    button_click(&open);
    button_click(&save);
}
