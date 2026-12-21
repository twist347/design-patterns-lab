# Design Patterns Lab

## GoF Design Patterns in C++23

| # | Pattern | Category | Difficulty | Status |
|---:|---|---|---|---|
| 01 | [Strategy](cpp/behavioral/strategy/) | Behavioral | Easy | Done |
| 02 | [Adapter](cpp/structural/adapter/) | Structural | Easy | Done |
| 03 | [Factory Method](cpp/creational/factory_method/) | Creational | Easy | Done |
| 04 | [Decorator](cpp/structural/decorator/) | Structural | Medium | In progress |
| 05 | Observer | Behavioral | Medium | |
| 06 | State | Behavioral | Medium | |
| 07 | Command | Behavioral | Medium | |
| 08 | [Template Method](cpp/behavioral/template_method/) | Behavioral | Easy | Done |
| 09 | [Facade](cpp/structural/facade/) | Structural | Easy | Done |
| 10 | [Singleton](cpp/creational/singleton/) | Creational | Easy | Done |
| 11 | Builder | Creational | Medium | |
| 12 | Prototype | Creational | Medium | |
| 13 | Abstract Factory | Creational | Medium | |
| 14 | Composite | Structural | Medium | |
| 15 | Iterator | Behavioral | Medium | |
| 16 | Chain of Responsibility | Behavioral | Medium | |
| 17 | Proxy | Structural | Medium | |
| 18 | Bridge | Structural | Medium | |
| 19 | Memento | Behavioral | Medium | |
| 20 | Mediator | Behavioral | Medium | |
| 21 | Flyweight | Structural | Hard | |
| 22 | Visitor | Behavioral | Hard | |
| 23 | Interpreter | Behavioral | Hard | |

## C Idioms

| # | Idiom | Purpose | Status |
|---:|---|---|---|
| 01 | [Opaque Pointer](c/idioms/interfaces/opaque_pointer/) | Hide a struct's definition behind a public API. | Done |
| 02 | [Function Pointer + Context](c/idioms/interfaces/callback_context/) | Pass a callback together with its state. | Done |
| 03 | [Manual VTable](c/idioms/interfaces/manual_vtable/) | Dispatch operations through a table of function pointers. | Done |
| 04 | [Tagged Union](c/idioms/interfaces/tagged_union/) | Track the active member of a union with an enum. | Done |
| 05 | [Cleanup with `goto`](c/idioms/resource_management/cleanup_goto/) | Release acquired resources on error paths. | Done |
| 06 | Handle-based API | Access resources through identifiers. | Planned |
| 07 | Intrusive Data Structures | Embed links directly in the objects a container stores. | Planned |
| 08 | Arena Allocator | Allocate objects together and release them as a group. | Planned |
| 09 | Object Pool | Reuse objects across requests. | Planned |
| 10 | X-Macros | Generate related declarations and definitions from one list. | Planned |
