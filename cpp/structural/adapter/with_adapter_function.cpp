#include <algorithm>
#include <cstddef>
#include <print>
#include <vector>

// third-party lib
void legacy_sort(int *data, std::size_t size) {
    if (size > 1) {
        std::sort(data, data + size);
    }
}

using Sorter = void (*)(std::vector<int> &);

void sort_adapter(std::vector<int> &data) {
    legacy_sort(data.data(), data.size());
}

void sort_and_print(std::vector<int> &data, Sorter sorter) {
    sorter(data);
    std::println("{}", data);
}

int main() {
    std::vector<int> data{5, 2, 8, 1, 3};
    sort_and_print(data, sort_adapter);
}
