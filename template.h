// See README for problem description. Implements a simple first-fit allocator.
#pragma once

#include <cstddef>
#include <cstdint>
#include <algorithm>

namespace sjtu {

constexpr size_t MEMORY_SIZE = 1024 * 1024; // 1 MB

// 内存块结构体
struct MemoryBlock{
    int address;
    int size;
    bool is_free;

    // 链表指针
    MemoryBlock* next = nullptr;
};

// 全局变量
inline MemoryBlock* head = nullptr; // 内存块链表头指针

// ------- 辅助函数 ------- //

/**
 * 将一个大的内存块拆分为两块。
 */
inline MemoryBlock* splitBlock(MemoryBlock* block, size_t size) {
    if (block->size < static_cast<int>(size + sizeof(MemoryBlock))) {
        return nullptr; // 无法拆分
    }
    // 创建新的内存块
    MemoryBlock* new_block = new MemoryBlock;
    new_block->address = block->address + static_cast<int>(sizeof(MemoryBlock)) + static_cast<int>(size);
    new_block->size = block->size - static_cast<int>(size) - static_cast<int>(sizeof(MemoryBlock));
    new_block->is_free = true;
    new_block->next = block->next;
    // 更新原内存块
    block->size = static_cast<int>(size);
    block->next = new_block;

    return new_block;
}

/**
 * 合并相邻的内存块。
 */
inline void mergeBlock(MemoryBlock* block){
    MemoryBlock* next = block->next;
    if (next == nullptr) {
        return;
    }
    block->size += static_cast<int>(sizeof(MemoryBlock)) + next->size;
    block->next = next->next;
    delete next;
}

// ------ 以下是你要实现的内存分配和释放函数 ------ //

/** 分配指定大小的内存块（首次适配）。 */
inline MemoryBlock* allocate(int size){
    if (size <= 0) return nullptr;
    MemoryBlock* cur = head;
    while (cur) {
        if (cur->is_free && cur->size >= size) {
            // 如果可以拆分，则拆分；否则直接使用整个块
            if (cur->size >= size + static_cast<int>(sizeof(MemoryBlock))) {
                (void)splitBlock(cur, static_cast<size_t>(size));
            }
            cur->is_free = false;
            return cur;
        }
        cur = cur->next;
    }
    return nullptr; // 无可用块
}

/** 释放内存块并向后合并相邻空闲块。 */
inline void deallocate(MemoryBlock* ptr){
    if (ptr == nullptr) return;
    ptr->is_free = true;
    if (ptr->next && ptr->next->is_free) {
        mergeBlock(ptr);
    }
}

/** 重置内存管理器，初始化内存块链表。 */
inline void resetMemory(){
    // 释放之前的链表
    MemoryBlock* temp = head;
    while (temp) {
        MemoryBlock* next = temp->next;
        delete temp;
        temp = next;
    }
    
    // 初始化新的内存块链表
    head = new MemoryBlock;
    head->address = 0;
    head->size = static_cast<int>(MEMORY_SIZE - sizeof(MemoryBlock));
    head->is_free = true;
    head->next = nullptr;
}

} // namespace sjtu

