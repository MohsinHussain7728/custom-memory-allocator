# Custom Memory Allocator in C

A lightweight implementation of a dynamic memory allocator in C that mimics the behavior of `malloc()`, `calloc()`, and `free()`. The project demonstrates how memory allocators internally manage heap memory using linked lists, block splitting, and coalescing techniques.

---

## Features

- Custom implementation of:
  - `my_malloc()`
  - `my_free()`
  - `my_calloc()`
- Linked-list based heap management
- Free block reuse
- Block splitting to reduce internal fragmentation
- Adjacent free block coalescing
- Heap layout visualization for debugging

---

## Project Structure

```
.
├── allocator.c      # Memory allocator implementation
├── allocator.h      # Function declarations
├── test.c           # Test cases
└── README.md
```

---

## How It Works

Each allocated block consists of:

```
+-----------------------+
| Block Metadata        |
|-----------------------|
| Size                  |
| Free Flag             |
| Next Pointer          |
+-----------------------+
| User Memory           |
+-----------------------+
```

The allocator keeps all blocks in a linked list.

When memory is requested:

- Search for a suitable free block.
- Reuse it if available.
- Otherwise allocate a new block.
- Split oversized blocks whenever possible.

When memory is freed:

- Mark the block as free.
- Merge adjacent free blocks to reduce fragmentation.

---

## API

### Allocate Memory

```c
void *my_malloc(size_t size);
```

Allocates memory similar to `malloc()`.

---

### Allocate Zero Initialized Memory

```c
void *my_calloc(size_t num, size_t size);
```

Equivalent to standard `calloc()`.

---

### Free Memory

```c
void my_free(void *ptr);
```

Marks a block as free and performs coalescing.

---

### Heap Visualization

```c
void print_heap_layout();
```

Prints all allocated and free blocks.

Example output:

```
Heap Layout
--------------------------------
Block 1 | Size: 20 | USED
Block 2 | Size: 40 | FREE
Block 3 | Size: 32 | USED
--------------------------------
```

---

## Building

### Linux / macOS

Compile using GCC:

```bash
gcc test.c allocator.c -o test
```

Run:

```bash
./test
```

---

### Windows (MinGW)

Compile:

```bash
gcc test.c allocator.c -o test.exe
```

Run:

```bash
test.exe
```

---

## Example

```c
int *a = my_malloc(5 * sizeof(int));

my_free(a);

int *b = my_malloc(2 * sizeof(int));

print_heap_layout();
```

---

## Memory Management Techniques

- First-fit allocation
- Free list management
- Block splitting
- Adjacent block coalescing
- Metadata tracking

---

## Future Improvements

- Best-fit allocation strategy
- Next-fit allocation strategy
- Alignment support
- Thread-safe allocator
- Heap expansion using `sbrk()`/`mmap()` on Unix-like systems
- Memory leak detection
- Reallocation (`my_realloc`)
- Statistics reporting

---

## Learning Outcomes

This project demonstrates:

- Heap memory management
- Dynamic memory allocation
- Pointer arithmetic
- Linked lists
- Fragmentation handling
- Low-level systems programming in C

---

## License

This project is released under the MIT License.