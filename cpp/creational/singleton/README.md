# Singleton

The server logs three events. Each logger numbers its own messages, so the
sequence shows whether the request handler shares the server's logger.

| Example | Who creates the logger? | Message numbers |
| --- | --- | --- |
| [Without Singleton](without_singleton.cpp) | Both `main()` and `handle_request()` create a local logger. | 1, 1, 2 |
| [Meyers Singleton](with_singleton.cpp) | `Logger::instance()` creates a function-local static logger on first use. | 1, 2, 3 |
| [Dependency injection](without_singleton_di.cpp) | `main()` creates one logger and passes it to `handle_request()` by reference. | 1, 2, 3 |

The first and third examples share [logger.hpp](logger.hpp). Passing a
reference lets the caller share a logger while keeping the option to
create a separate one for another server or test.

Both the Singleton and dependency injection examples print the same log.

```text
logger created
[1] server started
[2] request received
[3] server stopped
```

These demos run on one thread. C++ guarantees thread-safe initialization
of the local static. Concurrent calls to `log()` would still need to
synchronize access to the counter.
