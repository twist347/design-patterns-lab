# Facade

Facade gives the client a single operation for a task that involves several
subsystems. Here, `render_frame()` coordinates the renderer, shaders, textures
and window. The subsystems in [graphics.hpp](graphics.hpp) print each step
so you can follow the call order without a graphics library.

| Example | Who owns and initializes the subsystems? | Who draws a frame? |
| --- | --- | --- |
| [Without Facade](without_facade.cpp) | The client | The client calls all four operations. |
| [Owning facade](with_facade.cpp) | `GraphicsEngine` | `GraphicsEngine::render_frame()` |
| [Dependency injection](with_facade_di.cpp) | The client | `GraphicsFacade::render_frame()` |

The injected facade holds references. The client must keep all four
subsystems alive while the facade uses them.

All three programs produce the same output for one frame.

```text
Create window
Initialize renderer
Load shaders
Load textures
Begin frame
Draw scene
End frame
Swap buffers
```

Try adding a second frame. The first example repeats the four drawing calls.
Both facades let the client call `render_frame()` again without repeating
initialization.
