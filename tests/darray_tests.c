#include "testing.h"
#include "darray.h"
#include <stdio.h>

void test_darray_initialization(void);
void test_darray_push_and_access(void);
void test_darray_pop(void);
void test_darray_insert(void);
void test_darray_remove(void);
void test_darray_capacity_growth(void);
void test_darray_assertions(void);
void test_darray_free_behavior(void);

void test_darray_initialization(void) {
    darray(int) arr = NULL;

    // A newly declared/null array should have 0 size and 0 capacity
    should_equal(darray_size(arr), 0);
}

void test_darray_push_and_access(void) {
    darray(int) arr = NULL;

    darray_push(arr, 10);
    darray_push(arr, 20);
    darray_push(arr, 30);

    // Check sizes
    should_equal(darray_size(arr), 3);

    // Check sequential access
    should_equal(arr[0], 10);
    should_equal(arr[1], 20);
    should_equal(arr[2], 30);

    darray_free(arr);
}

void test_darray_pop(void) {
    darray(int) arr = NULL;

    darray_push(arr, 100);
    darray_push(arr, 200);

    should_equal(darray_pop(arr), 200);
    should_equal(darray_size(arr), 1);
    
    should_equal(darray_pop(arr), 100);
    should_equal(darray_size(arr), 0);

    darray_free(arr);
}

void test_darray_insert(void) {
    darray(int) arr = NULL;

    darray_push(arr, 10);
    darray_push(arr, 30);

    // Insert in the middle
    darray_insert(arr, 1, 20);
    
    should_equal(darray_size(arr), 3);
    should_equal(arr[0], 10);
    should_equal(arr[1], 20);
    should_equal(arr[2], 30);

    // Insert at the beginning
    darray_insert(arr, 0, 5);
    should_equal(arr[0], 5);
    should_equal(arr[1], 10);
    should_equal(darray_size(arr), 4);

    // Insert at the very end (equivalent to push)
    darray_insert(arr, 4, 40);
    should_equal(arr[4], 40);
    should_equal(darray_size(arr), 5);

    darray_free(arr);
}

void test_darray_remove(void) {
    darray(int) arr = NULL;

    for (int i = 0; i < 5; i++) {
        darray_push(arr, i * 10); // 0, 10, 20, 30, 40
    }

    // Remove from the middle
    darray_remove(arr, 2); // Removes 20
    
    should_equal(darray_size(arr), 4);
    should_equal(arr[1], 10);
    should_equal(arr[2], 30); // 30 should have shifted left

    // Remove from the beginning
    darray_remove(arr, 0); // Removes 0
    should_equal(arr[0], 10);
    should_equal(darray_size(arr), 3);

    // Remove from the end
    darray_remove(arr, 2); // Removes 40
    should_equal(arr[1], 30);
    should_equal(darray_size(arr), 2);

    darray_free(arr);
}

void test_darray_capacity_growth(void) {
    darray(int) arr = NULL;
    
    for (int i = 0; i < 1000; i++) {
        darray_push(arr, i);
    }

    should_equal(darray_size(arr), 1000);
    // SHUT UP fanalyzer
    assert(darray_size(arr) == 1000);
    should_equal(arr[500], 500);
    should_equal(arr[999], 999);

    darray_free(arr);
}

void test_darray_assertions(void) {
    darray(int) arr = NULL;

    // Pop from empty array should abort/assert
    should_assert((void)darray_pop(arr));

    // Remove from empty array should abort/assert
    should_assert(darray_remove(arr, 0));

    darray_push(arr, 1);
    
    should_assert(darray_remove(arr, 1)); // Index 1 doesn't exist yet
    should_assert(darray_remove(arr, (size_t)-1));

    // Out-of-bounds insertion
    should_assert(darray_insert(arr, 5, 100)); // Gap in array
    should_assert(darray_insert(arr, (size_t)-1, 100));

    darray_free(arr);
}

void test_darray_free_behavior(void) {
    darray(int) arr = NULL;

    darray_push(arr, 42);
    darray_free(arr);
}

int main(void) {
    test_darray_initialization();
    test_darray_push_and_access();
    test_darray_pop();
    test_darray_insert();
    test_darray_remove();
    test_darray_capacity_growth();
    test_darray_assertions();
    test_darray_free_behavior();
    
    printf("All darray tests passed!\n");
    return 0;
}
