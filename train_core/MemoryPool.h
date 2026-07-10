#ifndef MEMORY_POOL_H
#define MEMORY_POOL_H

#include <mutex>
#include <new>
#include <cstdint>
#include <iostream>
#include "Logger.h"

template <typename T, size_t PoolSize>
class MemoryPool {
private:
    union Node {
        T data;
        Node* next;
        
        // Constructor & destructor empty to prevent union initialization issues
        Node() {}
        ~Node() {}
    };

    Node* pool;
    Node* free_list;
    std::mutex mtx;

public:
    MemoryPool() {
        pool = static_cast<Node*>(::operator new(sizeof(Node) * PoolSize));
        free_list = pool;
        
        // Initialize the free list to point to the next contiguous block
        for (size_t i = 0; i < PoolSize - 1; ++i) {
            pool[i].next = &pool[i + 1];
        }
        pool[PoolSize - 1].next = nullptr;
        
        LOG_INFO("MemoryPool initialized. Pre-allocated " + std::to_string(PoolSize) + " objects.");
    }

    ~MemoryPool() {
        ::operator delete(pool);
    }

    void* allocate() {
        std::lock_guard<std::mutex> lock(mtx);
        if (free_list == nullptr) {
            LOG_ERROR("MemoryPool exhausted!");
            throw std::bad_alloc();
        }
        Node* allocated_node = free_list;
        free_list = free_list->next;
        return allocated_node;
    }

    void deallocate(void* ptr) {
        if (!ptr) return;
        std::lock_guard<std::mutex> lock(mtx);
        Node* node = static_cast<Node*>(ptr);
        node->next = free_list;
        free_list = node;
    }
};

#endif // MEMORY_POOL_H
