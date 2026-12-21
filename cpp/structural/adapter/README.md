# Adapter

Adapter is a structural design pattern that lets a client use an existing
API through the interface it expects. Here, `sort_and_print()` works with a
`std::vector<int>`, while `legacy_sort()` takes an `int*` and an element count.

| Example | How the client sorts the vector |
| --- | --- |
| [Without Adapter](without_adapter.cpp) | The client calls `legacy_sort(data.data(), data.size())` directly. |
| [Virtual adapter](with_adapter_virtual.cpp) | The client calls `sort()` through a `Sorter` reference. `SortAdapter` overrides the virtual method. |
| [Function adapter](with_adapter_function.cpp) | The client calls `sort_adapter()` through a function pointer. |
| [Template adapter](with_adapter_template.cpp) | The client calls `sort()` on a concrete object. The compiler checks that its type satisfies the `Sorter` concept. |

Each adapter passes the vector's data pointer and size to `legacy_sort()`.
If the library changes the order of its arguments, only the adapter needs
to change. The client can keep passing the vector.
