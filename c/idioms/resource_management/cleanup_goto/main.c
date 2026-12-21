#include <stdio.h>
#include <stdlib.h>

int main() {
    int status = EXIT_FAILURE;
    int *a = nullptr;
    int *b = nullptr;

    a = malloc(sizeof *a);
    if (a == nullptr) {
        goto cleanup;
    }

    b = malloc(sizeof *b);
    if (b == nullptr) {
        goto cleanup;
    }

    *a = 10;
    *b = 20;
    printf("%d + %d = %d\n", *a, *b, *a + *b);
    status = EXIT_SUCCESS;

cleanup:
    // free(nullptr) is safe even if an allocation was skipped.
    free(b);
    free(a);
    return status;
}
