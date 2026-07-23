#include <stdio.h>
#include "allocator.h"

int main() {

    int *a = my_malloc(5 * sizeof(int));
    int *b = my_malloc(10 * sizeof(int));

    print_heap_layout();

    my_free(a);

    print_heap_layout();

    int *c = my_malloc(2 * sizeof(int));

    print_heap_layout();

    my_free(b);
    my_free(c);

    print_heap_layout();

    return 0;

    //basic functionality
    // int *a = my_malloc(5 * sizeof(int));

    // for (int i = 0; i < 5; i++) {
    //     a[i] = i * 10;
    // }

    // print_heap_layout();

    // my_free(a);

    // print_heap_layout();

    // return 0;


    //memory reuse
    // int *a = my_malloc(20);
    // my_free(a);

    // int *b = my_malloc(10);

    // print_heap_layout();

    return 0;

    //block splitting
    // int *a = my_malloc(100);
    // my_free(a);

    // int *b = my_malloc(40);

    // print_heap_layout();

    // return 0;

    //merging of free blocks
    // int *a = my_malloc(20);
    // int *b = my_malloc(30);
    // int *c = my_malloc(40);

    // my_free(b);
    // my_free(a);  // adjacent free blocks

    // print_heap_layout();

    // return 0;
}