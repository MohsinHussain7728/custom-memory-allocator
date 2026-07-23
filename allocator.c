#define META_SIZE sizeof(struct block_meta)
#include <string.h>
#include <stdlib.h>
#include "allocator.h"
#include <stdio.h>

// metadata structure
struct block_meta {
size_t size;
int free;
struct block_meta *next;
};

//function prototypes
struct block_meta *find_free_block(struct block_meta **last, size_t size);
struct block_meta *request_space(struct block_meta *last, size_t size);
void split_block(struct block_meta *block, size_t size);
void coalesce();
void print_heap_layout();

// global base pointer
static struct block_meta *global_base = NULL;

// find a free block in the linked list
struct block_meta *find_free_block(struct block_meta **last, size_t size) {
struct block_meta *current = global_base;

while (current) {
    if (current->free && current->size >= size) {
        return current;
    }

    *last = current;
    current = current->next;
}

return NULL;
}

// request memory from OS
struct block_meta *request_space(struct block_meta *last, size_t size) {

struct block_meta *block =
    (struct block_meta *)malloc(sizeof(struct block_meta) + size);

if (!block) {
    return NULL;
}

block->size = size;
block->free = 0;
block->next = NULL;

if (last) {
    last->next = block;
}

return block;
}

// custom malloc
void *my_malloc(size_t size) {


if (size == 0)
    return NULL;

struct block_meta *block;

if (!global_base) {
    block = request_space(NULL, size);

    if (!block)
        return NULL;

    global_base = block;
}
else {
    struct block_meta *last = global_base;

    block = find_free_block(&last, size);

    if (!block) {
        block = request_space(last, size);
        if (!block)
            return NULL;
    }
    else {

        if (block->size >= size + sizeof(struct block_meta) + 1) {
            split_block(block, size);
        }

        block->free = 0;
    }
}

// return pointer to memory after metadata  
return (block + 1);
}

// custom free
void my_free(void *ptr) {

    if (!ptr)
        return;

    struct block_meta *block_ptr =
        (struct block_meta *)ptr - 1;

    block_ptr->free = 1;

    coalesce();
}

// custom calloc
void *my_calloc(size_t num, size_t size) {

size_t total_size = num * size;

void *ptr = my_malloc(total_size);

if (ptr) {
    memset(ptr, 0, total_size);
}

return ptr;

}

//Split block function
void split_block(struct block_meta *block, size_t size) {

    struct block_meta *new_block =
        (struct block_meta *)((char*)(block + 1) + size);

    new_block->size = block->size - size - sizeof(struct block_meta);
    new_block->free = 1;
    new_block->next = block->next;

    block->size = size;
    block->next = new_block;
}

//Coalescing function
void coalesce() {

    struct block_meta *current = global_base;

    while (current && current->next) {

        if (current->free && current->next->free) {

            current->size += sizeof(struct block_meta) + current->next->size;

            current->next = current->next->next;
        }

        else {
            current = current->next;
        }
    }
}

void print_heap_layout() {

    struct block_meta *current = global_base;
    int block_number = 1;

    printf("\nHeap Layout\n");
    printf("--------------------------------\n");

    while (current) {

        printf("Block %d | Size: %zu | %s\n",
               block_number,
               current->size,
               current->free ? "FREE" : "USED");

        current = current->next;
        block_number++;
    }

    printf("--------------------------------\n");
}