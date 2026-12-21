#include "graphics.hpp"

int main() {
    Window window;
    Renderer renderer;
    ShaderManager shaders;
    TextureManager textures;

    window.create();
    renderer.initialize(window);
    shaders.load();
    textures.load();

    renderer.begin_frame();
    renderer.draw(shaders, textures);
    renderer.end_frame();
    window.swap_buffers();
}
