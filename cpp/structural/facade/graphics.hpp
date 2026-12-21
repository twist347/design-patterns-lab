#pragma once

#include <print>

struct Window {
    void create() {
        std::println("Create window");
    }

    void swap_buffers() {
        std::println("Swap buffers");
    }
};

struct ShaderManager {
    void load() {
        std::println("Load shaders");
    }
};

struct TextureManager {
    void load() {
        std::println("Load textures");
    }
};

struct Renderer {
    void initialize(Window &) {
        std::println("Initialize renderer");
    }

    void begin_frame() {
        std::println("Begin frame");
    }

    void draw(const ShaderManager &, const TextureManager &) {
        std::println("Draw scene");
    }

    void end_frame() {
        std::println("End frame");
    }
};
