#include <stdio.h>

#define ARR_SIZE(a)    (sizeof(a) / sizeof((a)[0]))

// demo arr size

void demo_arr_size() {
    int arr[] = {1, 2, 3, 4, 5};
    static_assert(ARR_SIZE(arr) == 5);
}

// demo ptr problem

void print_arr(int *arr, int len) {
    // NOT ARR_SIZE(arr);

    for (int i = 0; i < len; ++i) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void demo_ptr_problem() {
    int arr[] = {1, 2, 3, 4, 5};

    print_arr(arr, ARR_SIZE(arr));
}

int main() {
    demo_arr_size();
    demo_ptr_problem();
}
