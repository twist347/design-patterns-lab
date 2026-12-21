# Factory Method

Factory Method is a creational design pattern that lets subclasses decide
which object to create. Here, `App::run()` creates a logger and uses it to
record when the application starts and stops.

| Example | How the logger is created |
| --- | --- |
| [Without Factory Method](without_factory_method.cpp) | A simple factory checks `AppType` to choose a logger. |
| [Virtual Factory Method](with_factory_method_virtual.cpp) | Each subclass overrides `create_logger()` and returns a `std::unique_ptr<Logger>`. |
| [Lambda as a template argument](with_factory_method_nttp.cpp) | Each `App` specialization takes a captureless lambda as a non-type template parameter (NTTP). |
| [Deducing this](with_factory_method_deducing_this.cpp) | The C++23 explicit object parameter `this const auto &self` lets `run()` call the derived type's `create_logger()` directly. |

The virtual example implements the classic GoF pattern. The two template
variants select the factory at compile time and return the logger by value.

Each example runs both applications. The console app writes to standard
output. The server app appends the same messages to `server.log` in the
current working directory.
