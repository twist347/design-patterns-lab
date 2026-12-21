// - Each caller must pass the vector's data pointer and size separately.
// - Changing the legacy_sort() signature affects every direct caller.

#include <cstddef>
#include <algorithm>
#include <print>
#include <vector>

// third-party lib
void legacy_sort(int *data, std::size_t size) {
    if (size > 1) {
        std::sort(data, data + size);
    }
}

void sort_and_print(std::vector<int> &data) {
    legacy_sort(data.data(), data.size());
    std::println("{}", data);
}

int main() {
    std::vector<int> data{5, 2, 8, 1, 3};
    sort_and_print(data);
}
