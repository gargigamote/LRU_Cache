# LRU Cache Simulator

A C-based implementation of an **LRU (Least Recently Used) Cache** using a **Hash Table** and **Doubly Linked List**. The project demonstrates how cache eviction can be implemented efficiently with **O(1) average-time complexity** for both `get` and `put` operations.

## 📌 Overview

An LRU Cache stores a limited number of key-value pairs. When the cache reaches its maximum capacity, the item that has **not been used for the longest time** is removed to make space for a new item.

### Example

If the cache capacity is `3`:

```text
Access:  10 → 20 → 30

Cache:
10 ⇄ 20 ⇄ 30
↑           ↑
MRU         LRU
```

If `40` is inserted:

```text
10 is removed

20 ⇄ 30 ⇄ 40
↑           ↑
LRU         MRU
```

If `20` is accessed again:

```text
30 ⇄ 40 ⇄ 20
↑           ↑
LRU         MRU
```

---

## 🏗️ Data Structures Used

### 1. Hash Table

The hash table provides **O(1) average-time lookup** by key.

```text
Key → Hash Function → Bucket → Cache Node
```

It allows us to quickly find whether a key already exists in the cache.

### 2. Doubly Linked List

The doubly linked list maintains the **order of recent usage**.

```text
HEAD
 ↓
[MRU] ⇄ [Node] ⇄ [Node] ⇄ [LRU]
                              ↑
                             TAIL
```

* Head → Most Recently Used
* Tail → Least Recently Used
* `prev` and `next` pointers allow O(1) insertion/removal.

---

## ⚙️ How It Works

The cache combines both structures:

```text
              Hash Table
                  │
                  │ O(1) lookup
                  ▼
            ┌───────────┐
            │ Cache Node│
            └─────┬─────┘
                  │
                  ▼
       Doubly Linked List
       
HEAD ⇄ A ⇄ B ⇄ C ⇄ TAIL
 ↑                   ↑
MRU                 LRU
```

The hash table answers:

> "Where is this key?"

The doubly linked list answers:

> "Which item was used most recently?"

---

## 🔑 Main Operations

### `get(key)`

1. Search for the key in the hash table.
2. If the key doesn't exist, return a cache miss.
3. If found, move the corresponding node to the front of the linked list.
4. Return its value.

```text
GET(B)

Before:
HEAD ⇄ A ⇄ B ⇄ C ⇄ TAIL

After:
HEAD ⇄ B ⇄ A ⇄ C ⇄ TAIL
```

### `put(key, value)`

If the key already exists:

1. Update its value.
2. Move it to the front.

If the key is new:

1. Create a new node.
2. Add it to the front.
3. Insert it into the hash table.
4. If capacity is exceeded:

   * Remove the node at the tail.
   * Delete it from the hash table.

---

## ⏱️ Complexity

| Operation  | Average Time | Space |
| ---------- | -----------: | ----: |
| `get()`    |         O(1) |  O(n) |
| `put()`    |         O(1) |  O(n) |
| Delete LRU |         O(1) |  O(n) |
| Lookup     |         O(1) |  O(n) |

The O(1) average complexity is achieved by combining the hash table with the doubly linked list.

---

## 💡 Why Both Data Structures?

Using only a hash table:

```text
Fast lookup ✅
Track usage order ❌
```

Using only a linked list:

```text
Track usage order ✅
Fast lookup ❌
```

Combining them gives:

```text
Hash Table
    +
Doubly Linked List
    ↓
Fast lookup + Fast ordering
    ↓
O(1) average get/put
```

---

## 🧠 Key Concepts Demonstrated

* Hash Tables
* Doubly Linked Lists
* Hashing
* Collision handling
* Dynamic memory allocation
* Pointers
* Cache eviction policies
* Time and space complexity
* O(1) average-time operations

---

## 🛠️ Technologies

* **Language:** C
* **Data Structures:** Hash Table, Doubly Linked List
* **Memory Management:** Dynamic memory allocation

---

## 🚀 How to Run

Clone the repository:

```bash
git clone <repository-url>
cd LRU-Cache-Simulator
```

Compile:

```bash
gcc lru_cache.c -o lru_cache
```

Run:

```bash
./lru_cache
```

> Replace `lru_cache.c` with the actual source filename in the repository if different.

---

## 📂 Project Structure

```text
LRU-Cache-Simulator/
│
├── lru_cache.c
├── README.md
└── ...
```

---

## 🎯 Project Objective

The objective of this project was to understand the internal implementation of an **LRU cache** and demonstrate how combining complementary data structures can achieve efficient operations.

The key design principle is:

> **Hash Table for fast lookup + Doubly Linked List for maintaining usage order.**
