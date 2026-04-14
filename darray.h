#ifndef DARRAY
#define DARRAY

#include <stdio.h>
#include <assert.h>
#include <stdlib.h>
#define INIT_CAPACITY 32

typedef struct darray_header{
    size_t size;
    size_t capacity;
}darray_header;

#define darray(type) type*

#define darray_size(arr) (arr != NULL ? ((darray_header *)(arr) - 1)->size : 0)

#define darray_alloc(arr) do{\
        arr = malloc(INIT_CAPACITY * sizeof(*arr) + sizeof(darray_header));\
        *(darray_header *)arr = (darray_header){.size = 0, .capacity = INIT_CAPACITY};\
        arr = (void *)((darray_header *)arr + 1);\
}while(0)

#define darray_push(arr, elem) do{\
    if(arr == NULL)\
    {\
        arr = malloc(INIT_CAPACITY * sizeof(*arr) + sizeof(darray_header));\
        assert(arr != NULL);\
        *(darray_header *)arr = (darray_header){.size = 0, .capacity = INIT_CAPACITY};\
        arr = (void *)((darray_header *)arr + 1);\
    }\
    darray_header *hp = (darray_header *)arr - 1;\
    if (hp->size >= hp->capacity)\
    {\
        hp->capacity *= 2;\
        hp = (darray_header *)realloc(hp, sizeof(*arr) * hp->capacity + sizeof(darray_header));\
        assert(hp);\
        arr = (void *)(hp + 1);\
    }\
    arr[hp->size] = (elem);\
    hp->size++;\
} while(0)

#define darray_insert(arr, i, elem) do{\
    if(arr == NULL)\
    {\
        arr = malloc(INIT_CAPACITY * sizeof(*arr) + sizeof(darray_header));\
        *(darray_header *)arr = (darray_header){.size = 0, .capacity = INIT_CAPACITY};\
        arr = (void *)((darray_header *)arr + 1);\
    }\
    darray_header *hp = (darray_header *)arr - 1;\
    size_t _insert_idx = (size_t)(i); \
    assert(hp->size >= _insert_idx && "cannot create gap in array with insertion");\
    if (hp->size >= hp->capacity)\
    {\
        hp->capacity *= 2;\
        hp = (darray_header *)realloc(hp, sizeof(*arr) * hp->capacity + sizeof(darray_header));\
        assert(hp);\
        arr = (void *)(hp + 1);\
    }\
    for (size_t prev = hp->size-1, curr = hp->size; curr > i; curr--, prev--)\
    {\
        arr[curr] = arr[prev];\
    }\
    arr[i] = (elem);\
    hp->size++;\
} while(0)

#define darray_pop(arr) (\
    assert(arr != NULL && "cannot pop element from NULL pointer"),\
    assert((((darray_header *)arr - 1)->size > 0) && "no more elements to pop"),\
    (void)((darray_header *)arr - 1)->size--,\
    arr[((darray_header *)arr - 1)->size]\
)

#define darray_remove(arr, i) do{\
    assert(arr != NULL && "tryin to remove element from NULL");\
    size_t size = ((darray_header *)arr - 1)->size;\
    assert(size > i && "trying to remove out of bounds element");\
    for (size_t curr = i, next = i+1; next < size; curr++, next++)\
        arr[curr] = arr[next];\
    ((darray_header *)arr - 1)->size--;\
}\
while(0)

#define darray_free(arr) free((darray_header *)arr - 1)


#endif //DARRAY
