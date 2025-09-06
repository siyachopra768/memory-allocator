#include<iostream>
#include<cstddef>
#include<unistd.h>
#include<cstring>

const size_t HEAP_SIZE = 1024*1024;
const size_t MIN_BLOCK_SIZE = 16;

struct MemoryBlock{
    size_t size;
    bool is_free;
    MemoryBlock* next;

};
MemoryBlock* head = nullptr;
void initialise_allocator()
{
    head = (MemoryBlock*)malloc(HEAP_SIZE);
    if(head == nullptr)
    {
        std::cerr << "Error: Failed to allocate initial heap memory!\n";
        return;
    }
    head->size = HEAP_SIZE - sizeof(MemoryBlock);
    head->is_free = true;
    head->next = nullptr;

    std::cout << "Allocator initialised. heap starts at: " << head << std::endl;
}
void* custom_malloc(size_t size)
{
    if(size == 0)
    {
        return nullptr;
    }
    size = (size + sizeof(size_t )- 1) & ~(sizeof(size_t)-1);

    MemoryBlock* current = head;
    MemoryBlock* best_fit = nullptr;

    while(current != nullptr)
    {
        if(current->is_free && current->size >= size+sizeof(MemoryBlock))
        {
            if(best_fit == nullptr || current->size < best_fit->size)
            {
                best_fit = current;
            }
        }
        current = current->next;
    }

    if(best_fit != nullptr)
    {
        if(best_fit->size > size+sizeof(MemoryBlock) + MIN_BLOCK_SIZE)
        {
            MemoryBlock* new_block = (MemoryBlock*)((char*)best_fit+sizeof(MemoryBlock)+size);
            new_block->size = best_fit->size - size - sizeof(MemoryBlock);
            new_block->is_free = true;
            new_block->next = best_fit->next;

            best_fit->size = size;
            best_fit->next = new_block;
        }
        best_fit->is_free = false;
        return (void*)(best_fit + 1);


        
    }
    std::cerr << "Error: Out of memory! Could not allocate " << size << " bytes\n";
    return nullptr;
}
void custom_free(void* ptr)
{
    if(ptr == nullptr)
    {
        return;
    }
    MemoryBlock* block_to_free = (MemoryBlock*)ptr - 1;
    block_to_free->is_free = true;

    std::cout << "Freed block at " << block_to_free << " of size " << block_to_free->size << std::endl;
    if(block_to_free->next != nullptr && block_to_free->next->is_free)
    {
        std::cout << "Coalescing with next block (" << block_to_free->next << ")" << std::endl;
        block_to_free->size += block_to_free->next->size + sizeof(MemoryBlock);
        block_to_free->next = block_to_free->next->next;
    }
}
void* custom_calloc(size_t num,size_t size)
{
    size_t total_size = num*size;
    void* new_ptr = custom_malloc(total_size);
    if(new_ptr != nullptr)
    {
        memset(new_ptr,0,total_size);
    }
    return new_ptr;

}
void print_memory_blocks()
{
    MemoryBlock* current = head;
    std::cout << "\n---Memory Layout ---\n";
    while(current != nullptr)
    {
        std::cout << "Addr: " << current
                  << " | Size: " << current->size
                  << " | Free: " << (current->is_free ? "YES" :"NO")
                  << " | Next: " << current->next
                  << std::endl;
        current = current->next;
           
        
    }
    std::cout << "----------------------\n\n";
    

    
}
int main() {
    initialise_allocator();
    print_memory_blocks(); // Should show one big free block

    // Test 1: Simple allocation
    int* my_array = (int*)custom_malloc(10 * sizeof(int));
    std::cout << "Allocated array at: " << my_array << std::endl;
    print_memory_blocks(); // Should show one small used block and one large free block

    // Test 2: Another allocation
    double* my_doubles = (double*)custom_malloc(5 * sizeof(double));
    std::cout << "Allocated doubles at: " << my_doubles << std::endl;
    print_memory_blocks(); // Should show three blocks

    // Test 3: Free the first allocation
    custom_free(my_array);
    std::cout << "Freed the array." << std::endl;
    print_memory_blocks(); // Should show the first block is free, and likely coalesced

    // Test 4: Use calloc
    int* zeroed_array = (int*)custom_calloc(5, sizeof(int));
    std::cout << "Allocated zeroed array at: " << zeroed_array << std::endl;
    for (int i = 0; i < 5; i++) {
        std::cout << zeroed_array[i] << " "; // Should be all zeros.
    }
    std::cout << std::endl;

    custom_free(my_doubles);
    custom_free(zeroed_array);

    std::cout << "Freed everything." << std::endl;
    print_memory_blocks(); // Should hopefully be one big free block again

    return 0;
}
