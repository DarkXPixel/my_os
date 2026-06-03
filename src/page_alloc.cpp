#include "page_alloc.h"

static buddy_allocator_t g_buddy;

void page_alloc_init(mmap_entry_t *mmap, size_t mmap_count, uintptr_t kernel_start, uintptr_t kernel_end) {
    uintptr_t mem_start = UINT32_MAX;
    uintptr_t mem_end = 0;

    for(size_t i = 0; i < mmap_count; ++i) {
        if(mmap[i].type != MMAP_FREE) continue;

        uintptr_t region_start = mmap[i].base;
        uintptr_t region_end = mmap[i].base + mmap[i].lenght;

        if(region_start < mem_start) mem_start = region_start;
        if(region_end > mem_end) mem_end = region_end;
    }

    if (mem_start < 0x100000) mem_start = 0x100000;
    
}