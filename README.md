# Custom Memory Allocator in C++

A from-scratch implementation of `malloc`, `free`, and `calloc` to understand the intricacies of dynamic memory management. This project demonstrates core systems programming concepts by managing a user-space heap with a linked list of memory blocks.

**Key Features:** Block Splitting, Coalescing, Best-Fit Allocation, and Fragmentation Management.

---

## 🧠 Motivation

Understanding how memory allocation works under the hood is fundamental for any systems programmer. This project was built to:
- Demystify the behavior of the standard library's `malloc` and `free`.
- Learn about heap management, fragmentation, and allocation algorithms.
- Practice low-level pointer arithmetic and linked list manipulation in C++.

## ⚙️ Implementation Details

### The Memory Block
The allocator uses a linked list of memory blocks. Each block has a header containing metadata:

```cpp
struct MemoryBlock {
    size_t size;
    bool is_free;
    MemoryBlock* next;
};
// User data is stored immediately after the header.
