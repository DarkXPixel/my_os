#pragma once
#include "types.h"

#define PAGE_SIZE 4096
#define ALIGN(x, a) (((x) + (a) - 1) & ~((a) - 1))

typedef struct slab {
    struct slab* pNext;
    struct slab* *pPrev;
    uint32_t free_count;
    uint32_t total_count;
    void* free_list;
} slab_t;


typedef struct slab_cache {
    char name[32];
    size_t obj_size;
    size_t slab_size;

    slab_t* slabs_free;
    slab_t* slabs_full;

    uint32_t color_off;
    uint32_t color_max;

    struct slab_cache* pNext;
} slab_cache_t;

typedef struct {
    slab_cache_t* caches;
    slab_cache_t* size_cache[12];
} slab_allocator_t;

static uint32_t slab_calc_objects(slab_cache_t* cache) {
    size_t usable = cache->slab_size - sizeof(slab_t);
    return usable / cache->obj_size;
}

