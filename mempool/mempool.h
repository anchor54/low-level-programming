#ifndef MEMPOOL_H
#define MEMPOOL_H

#include <iostream>

template <typename T>
class MemPool {
private:
    void *freeBlock, *memory;

    void* allocate() {
        if (freeBlock == nullptr) {
            return nullptr;
        }

        void *result = freeBlock;
        freeBlock = *reinterpret_cast<char **>(freeBlock);
        return result;
    }

    void deallocate(void *ptr) {
        if (ptr == nullptr) {
            return;
        }

        *reinterpret_cast<char **>(ptr) = static_cast<char *>(freeBlock);
        freeBlock = ptr;
    }

public:
    MemPool(int numBlocks) {
        size_t totalSize = numBlocks * sizeof(T);
        memory = freeBlock = new char[totalSize];
        
        // initialize the memory block with next free slots
        char *current = static_cast<char *>(freeBlock);
        for (int i = 0; i < numBlocks - 1; i++) {
            char *next = current + sizeof(T);
            *reinterpret_cast<char **>(current) = next;
            current = next;
        }
        *reinterpret_cast<char **>(current) = nullptr;
    }

    template <typename... Args>
    T* allocate(Args&&... args) {
        void *ptr = allocate();
        if (ptr == nullptr) {
            return nullptr;
        }

        return new (ptr) T(std::forward<Args>(args)...);
    }

    void deallocate(T *ptr) {
        if (ptr == nullptr) {
            return;
        }

        ptr->~T();
        deallocate(static_cast<void *>(ptr));
    }

    ~MemPool() {
        delete[] static_cast<char *>(memory);
    }
};

#endif // MEMPOOL_H