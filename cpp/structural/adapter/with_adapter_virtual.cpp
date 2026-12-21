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

struct Sorter {
    virtual ~Sorter() = default;
    virtual void sort(std::vector<int> &data) const = 0;
};

struct SortAdapter final : Sorter {
    void sort(std::vector<int> &data) const override {
        legacy_sort(data.data(), data.size());
    }
};

void sort_and_print(std::vector<int> &data, const Sorter &sorter) {
    sorter.sort(data);
    std::println("{}", data);
}

int main() {
    SortAdapter adapter;

    std::vector<int> data{5, 2, 8, 1, 3};
    sort_and_print(data, adapter);
}
