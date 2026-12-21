#include "graphics.hpp"

class GraphicsEngine {
public:
    GraphicsEngine() {
        window_.create();
        renderer_.initialize(window_);
        shaders_.load();
        textures_.load();
    }

    void render_frame() {
        renderer_.begin_frame();
        renderer_.draw(shaders_, textures_);
        renderer_.end_frame();
        window_.swap_buffers();
    }

private:
    Window window_;
    Renderer renderer_;
    ShaderManager shaders_;
    TextureManager textures_;
};

int main() {
    GraphicsEngine engine;
    engine.render_frame();
}
