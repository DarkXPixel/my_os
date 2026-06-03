#pragma once

#include "types.h"
constexpr auto PAGE_SIZE = 4096;
constexpr auto PAGE_SHIFT = 12;
constexpr auto MAX_ORDER = 11;
constexpr auto MAX_ORDER_SIZE = (1 << (MAX_ORDER - 1));

constexpr auto PAGE_ALIGN_DOWN(int x) {
    return ((x) & ~(PAGE_SIZE - 1));
}

constexpr auto PAGE_ALIGN_UP(int x) {
    return (((x) + PAGE_SIZE - 1) & ~(PAGE_SIZE - 1));
}

constexpr auto ADDR_TO_PFN(int addr) {
    return ((addr) >> PAGE_SHIFT);
}
constexpr auto PFN_TO_ADDR(int pfn) {
    return ((pfn) << PAGE_SHIFT);
}

constexpr auto PAGE_FLAG_FREE = (1 << 0);
constexpr auto PAGE_FLAG_RESERVED = (1 << 1);
constexpr auto PAGE_FLAG_BUDDY = (1 << 2);
constexpr auto PAGE_FLAG_SLAB = (1 << 3);
constexpr auto PAGE_FLAG_KERNEL = (1 << 4);

typedef struct page {
    uint32_t flags;
    uint8_t order;
    uint32_t ref_count;
    struct page* pNext;
    struct page* pPrev;
    void* pPrivate;
} page_t;

typedef struct {
    page_t* head;
    uint32_t count;
} free_list_t;

typedef struct {
    page_t* pages;
    uint8_t* bitmap;
    uintptr_t base_addr;
    size_t total_pages;
    size_t free_pages;
    free_list_t free_list[MAX_ORDER];

    size_t alloc_count;
    size_t free_count;
    size_t split_count;
    size_t merge_count;

} buddy_allocator_t;

typedef enum {
    MMAP_FREE = 1,
    MMAP_RESERVED = 2,
    MMAP_ACPI = 3,
    MMAP_BAD = 5,
} mmap_type_t;

typedef struct {
    size_t base;
    size_t lenght;
    mmap_type_t type;
} mmap_entry_t;

void page_alloc_init(mmap_entry_t *mmap, size_t mmap_count, uintptr_t kernel_start, uintptr_t kernel_end);