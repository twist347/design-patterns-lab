#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x, y;
} Point;

void demo_sizeof_ptr_point() {
    Point *p = malloc(sizeof(*p)); // not sizeof(Point);
    if (p == nullptr) {
        fputs("Failed to allocate point\n", stderr);
        exit(EXIT_FAILURE);
    }

    p->x = 5;
    p->y = 10;

    free(p);
}

void demo_sizeof_ptr_arr() {
    int *nums = malloc(100 * sizeof(*nums));
    if (nums == nullptr) {
        fputs("Failed to allocate array\n", stderr);
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < 100; ++i) {
        nums[i] = i * i;
    }

    free(nums);
}

int main() {
    demo_sizeof_ptr_point();
    demo_sizeof_ptr_arr();
}
