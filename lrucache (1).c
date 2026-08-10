#include <stdio.h>
#include <stdlib.h>

// Node structure for the doubly linked list
typedef struct CacheNode {
    int key;
    int value;
    struct CacheNode* prev;
    struct CacheNode* next;
} CacheNode;

// LRU Cache structure
typedef struct LRUCache {
    int capacity;
    int size;
    CacheNode* head;
    CacheNode* tail;
} LRUCache;

// Function to create a new cache node
CacheNode* createCacheNode(int key, int value) {
    CacheNode* newNode = (CacheNode*)malloc(sizeof(CacheNode));
    newNode->key = key;
    newNode->value = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}

// Function to initialize the LRU cache
LRUCache* initializeCache(int capacity) {
    LRUCache* cache = (LRUCache*)malloc(sizeof(LRUCache));
    cache->capacity = capacity;
    cache->size = 0;
    cache->head = NULL;
    cache->tail = NULL;
    return cache;
}

// Function to move a node to the front (most recently used)
void moveToFront(LRUCache* cache, CacheNode* node) {
    if (cache->head == node) return; // Already at the front

    // Remove node from its current position
    if (node->prev) node->prev->next = node->next;
    if (node->next) node->next->prev = node->prev;
    if (cache->tail == node) cache->tail = node->prev;

    // Insert node at the front
    node->next = cache->head;
    node->prev = NULL;
    if (cache->head) cache->head->prev = node;
    cache->head = node;
    if (!cache->tail) cache->tail = node;
}

// Function to find a node by key
CacheNode* findNode(LRUCache* cache, int key) {
    CacheNode* current = cache->head;
    while (current != NULL) {
        if (current->key == key) {
            return current;
        }
        current = current->next;
    }
    return NULL;
}

// Function to evict the least recently used (LRU) node
void evictFromCache(LRUCache* cache) {
    if (cache->size == 0) return;

    CacheNode* lruNode = cache->tail;

    // Remove node from the doubly linked list
    if (lruNode->prev) lruNode->prev->next = NULL;
    if (cache->tail == lruNode) cache->tail = lruNode->prev;
    if (cache->head == lruNode) cache->head = NULL;

    free(lruNode);
    cache->size--;
}

// Function to get a value from the cache
int getFromCache(LRUCache* cache, int key) {
    CacheNode* node = findNode(cache, key);

    if (node == NULL) return -1; // Cache miss

    // Move the accessed node to the front (most recently used)
    moveToFront(cache, node);
    return node->value; // Cache hit
}

// Function to insert a key-value pair into the cache
void putInCache(LRUCache* cache, int key, int value) {
    CacheNode* node = findNode(cache, key);

    if (node != NULL) { // Key already exists, update the value
        node->value = value;
        moveToFront(cache, node);
    } else { // New key, insert into cache
        if (cache->size == cache->capacity) {
            evictFromCache(cache);
        }
        node = createCacheNode(key, value);
        if (cache->head) {
            node->next = cache->head;
            cache->head->prev = node;
        }
        cache->head = node;
        if (cache->tail == NULL) cache->tail = node;
        cache->size++;
    }
}

// Function to display the cache contents
void displayCacheContents(LRUCache* cache) {
    CacheNode* current = cache->head;
    printf("\nCache Contents:\n");
    while (current != NULL) {
        printf("Key: %d, Value: %d\n", current->key, current->value);
        current = current->next;
    }
}

// Function to clear the cache
void clearCache(LRUCache* cache) {
    CacheNode* current = cache->head;
    while (current != NULL) {
        CacheNode* next = current->next;
        free(current);
        current = next;
    }
    free(cache);
}

// Main function with user input
int main() {
    int capacity, choice, key, value;

    printf("Enter the capacity of the LRU Cache: ");
    scanf("%d", &capacity);

    LRUCache* cache = initializeCache(capacity);

    while (1) {
        printf("\nLRU Cache Operations:\n");
        printf("1. Insert key-value pair\n");
        printf("2. Retrieve value by key\n");
        printf("3. Display cache contents\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: // Insert key-value pair
                printf("Enter key: ");
                scanf("%d", &key);
                printf("Enter value: ");
                scanf("%d", &value);
                putInCache(cache, key, value);
                printf("Key-Value pair inserted.\n");
                break;
            case 2: // Retrieve value by key
                printf("Enter key: ");
                scanf("%d", &key);
                value = getFromCache(cache, key);
                if (value == -1) {
                    printf("Key not found in the cache.\n");
                } else {
                    printf("Value: %d\n", value);
                }
                break;
            case 3: // Display cache contents
                displayCacheContents(cache);
                break;
            case 4: // Exit
                clearCache(cache);
                printf("Exiting program.\n");
                return 0;
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }
}
