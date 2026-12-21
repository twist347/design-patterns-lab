#include "graphics.hpp"

struct GraphicsFacade {
    Window &window;
    Renderer &renderer;
    ShaderManager &shaders;
    TextureManager &textures;

    void render_frame() {
        renderer.begin_frame();
        renderer.draw(shaders, textures);
        renderer.end_frame();
        window.swap_buffers();
    }
};

int main() {
    Window window;
    Renderer renderer;
    ShaderManager shaders;
    TextureManager textures;

    window.create();
    renderer.initialize(window);
    shaders.load();
    textures.load();

    GraphicsFacade graphics{window, renderer, shaders, textures};
    graphics.render_frame();
}
