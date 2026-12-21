# Decorator

Decorator is a structural design pattern that adds behavior by wrapping an
object in another object with the same interface. Both examples use the
console and file loggers from [logger.hpp](logger.hpp).

| Example | How the message is formatted |
| --- | --- |
| [Without Decorator](without_decorator.cpp) | `log_msg()` checks the options and adds prefixes in a fixed order. |
| [Virtual decorator](with_decorator_virtual.cpp) | Each decorator owns the next `Logger` through a `std::unique_ptr` and forwards the modified message to it. |

The outermost decorator runs first. Each step adds its prefix to the
front of the message.

```text
Original message         app started
PrefixLogger("INFO")     [INFO] app started
TimestampLogger          [18:17:52] [INFO] app started
PrefixLogger("server")   [server] [18:17:52] [INFO] app started
```

Each example writes to the console and appends to `server.log` in the
current working directory. Timestamps use UTC.

## Next steps

- Implement decorators with templates that store the next logger by value.
- Build the same chain with lambdas and compare how they capture the next callable.
