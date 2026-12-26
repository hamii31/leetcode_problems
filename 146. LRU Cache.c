#include <limits.h>
#include <string.h>
#define KEYS_COUNT 10001 // max num of keys
// custom Map struct (TO-DO: Re-implement the array as a linked list for efficiency) 
typedef struct {
    int size; // current number of k-v pairs
    int values[KEYS_COUNT]; // key-value array (the keys are the indexes)
} Map;

typedef struct {
    Map cache;
    Map usage;
    int capacity;
    int recency;
} LRUCache;

// insert k-v pair
void put(Map* map, int key, int value) {
    // if the value at the key-index position is -1, there is no k-v pair there...
    if (map->values[key] == -1) {
        map->size++;
    }
    map->values[key] = value;
}

int getValue(Map* map, int key) {
    return map->values[key];
}

LRUCache* lRUCacheCreate(int capacity) {
    LRUCache* obj = malloc(sizeof(LRUCache));
    // fill in both value arrays with -1s
    memset(obj->cache.values, -1, sizeof(obj->cache.values));
    memset(obj->usage.values, -1, sizeof(obj->usage.values));
    obj->cache.size = 0;
    obj->usage.size = 0;
    obj->capacity = capacity;
    obj->recency = 0;
    return obj;
}

// update usage map with the most recently used key
void touchClock(LRUCache* obj, int key) {
    obj->recency++;
    put(&obj->usage, key, obj->recency);
}

int lRUCacheGet(LRUCache* obj, int key) {
    int value = getValue(&obj->cache, key);
    if (value != -1) {
        touchClock(obj, key);
    }
    return value;
}

void removeKey(Map* map, int key) {
    if (map->values[key] == -1) {
        return;
    }

    map->values[key] = -1;
    map->size--;
}

void evictLRU(LRUCache* obj) {
    int minUsage = INT_MAX;
    int toBeEvicted = 0;
    for (int i = 0; i < KEYS_COUNT; i++) {
        if (obj->usage.values[i] < minUsage && obj->usage.values[i] != -1) {
            minUsage = obj->usage.values[i];
            toBeEvicted = i;
        }
    }

    removeKey(&obj->cache, toBeEvicted);
    removeKey(&obj->usage, toBeEvicted);
}

void lRUCachePut(LRUCache* obj, int key, int value) {
    // if it a new k-v pair and we are at or over capacity, evict least used k-v pair
    if (getValue(&obj->cache, key) == -1 && obj->cache.size >= obj->capacity) {
        evictLRU(obj);
    }

    put(&obj->cache, key, value);
    touchClock(obj, key);
}

void lRUCacheFree(LRUCache* obj) {
    free(obj);
}

/**
 * Your LRUCache struct will be instantiated and called as such:
 * LRUCache* obj = lRUCacheCreate(capacity);
 * int param_1 = lRUCacheGet(obj, key);
 
 * lRUCachePut(obj, key, value);
 
 * lRUCacheFree(obj);
*/
