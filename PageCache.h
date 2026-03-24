//
// Created by ASUS on 2026/3/23.
//

#ifndef MEMORY_POOL_IMPROVEMENT_PAGECACHE_H
#define MEMORY_POOL_IMPROVEMENT_PAGECACHE_H
#include <unordered_map>

#include"ThreadCache.h"
#include "CentralCache.h"
class PageCache {
private:
    SpanList _spanLists[FREE_LIST_SIZE];//pc中的哈希
    static PageCache _sInst;

public:
    std::mutex _pageMtx;//pc整体的锁
    static PageCache* GetInstance() {
        return &_sInst;
    }
    static size_t NumMovePage(size_t size) {
        size_t num = SizeClass::NumMoveSize(size);
        size_t npage = (num * size + ((size_t)1 << PAGE_SHIFT) - 1) >> PAGE_SHIFT;
        if (npage == 0) {
            npage = 1;
        }
        return npage;
    }
    Span* newSpan(size_t k);

    Span *MapObjectToSpan(void *obj);

    Span *_newSpan(size_t k);
    void ReleaseSpanToPageCache(Span* span);
private:
    PageCache(){}
    PageCache(PageCache&copy)=delete;
    PageCache& operator=(const PageCache&copy)=delete;
    //哈希映射，用来快速通过页号找到对应的span
    std::unordered_map<PageID,Span*>_idSpanMap;
};


#endif //MEMORY_POOL_IMPROVEMENT_PAGECACHE_H