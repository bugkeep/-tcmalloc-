//
// Created by ASUS on 2026/3/23.
//

#ifndef MEMORY_POOL_IMPROVEMENT_CONCURRENTALLOC_H
#define MEMORY_POOL_IMPROVEMENT_CONCURRENTALLOC_H
#include "ThreadCache.h"
void* ConcurrentAlloc(size_t size) {
    //std::cout<<std::this_thread::get_id()<<" "<<pTLSThreadCache<<std::endl;
    if (pTLSThreadCache==nullptr) {
        pTLSThreadCache=new ThreadCache();
    }
    return pTLSThreadCache->allocate(size);
}
void ConcurrentFree(void *ptr, size_t size) {
    if (ptr == nullptr) {
        return;
    }

    if (pTLSThreadCache == nullptr) {
        pTLSThreadCache = new ThreadCache();
    }

    pTLSThreadCache->deallocate(ptr, size);
}
#endif //MEMORY_POOL_IMPROVEMENT_CONCURRENTALLOC_H