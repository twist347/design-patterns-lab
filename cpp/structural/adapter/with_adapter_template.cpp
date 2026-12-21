#include <algorithm>
#include <concepts>
#include <cstddef>
#include <print>
#include <vector>

// third-party lib
void legacy_sort(int *data, std::size_t size) {
    if (size > 1) {
        std::sort(data, data + size);
    }
}

template <typename T>
concept Sorter = requires(const T &sorter, std::vector<int> &data) {
    { sorter.sort(data) } -> std::same_as<void>;
};

struct SortAdapter {
    void sort(std::vector<int> &data) const {
        legacy_sort(data.data(), data.size());
    }
};

void sort_and_print(std::vector<int> &data, const Sorter auto &sorter) {
    sorter.sort(data);
    std::println("{}", data);
}

int main() {
    SortAdapter adapter;

    std::vector<int> data{5, 2, 8, 1, 3};
    sort_and_print(data, adapter);
}
