# C++ Hash Table (Dictionary)

A simple hash table implementation in C++ that stores string key-value pairs.
It uses **separate chaining** (linked lists) to handle collisions and manages its own memory manually.

## Features

- `add(key, value)`: insert a new pair, or update the value if the key already exists
- `search(key)`: return the value of a key, or `"Key Not Found"`
- `display()`: print every bucket index with its keys and values
- Custom hash function (sum of character codes, modulo table size)
- Proper cleanup in the destructor (no memory leaks)

## How It Works

1. The key is passed to `hashFunction`, which returns an index between `0` and `size - 1`.
2. Each index (bucket) holds a linked list of `Node`s.
3. If two keys land in the same bucket (a collision), the new node is inserted at the head of that bucket's list.
4. `add` first walks the bucket to check whether the key exists, and updates it instead of duplicating it.

```
table[0] -> nullptr
table[1] -> [city | 6th of October] -> [age | 25] -> nullptr
table[2] -> nullptr
...
table[7] -> [name | abdou] -> nullptr
```

## Project Structure

```
.
├── main.cpp     # Node, HashTable, and a demo in main()
└── README.md
```

## Build and Run

Requires any C++11 (or newer) compiler.

```bash
g++ main.cpp -o hashtable
./hashtable
```

On Windows (MinGW): `g++ main.cpp -o hashtable.exe` then `hashtable.exe`.

## Example

```cpp
HashTable t(10);
t.add("name", "mahmoud");
t.add("name", "abdou");        // updates the existing key
cout << t.search("name");      // abdou

t.add("age", "25");
t.add("city", "6th of October");
t.display();
```

Output:

```
abdou
Index 1 | Key: city | Value: 6th of October
Index 1 | Key: age | Value: 25
Index 7 | Key: name | Value: abdou
```

`city` and `age` share index 1, which is a collision handled by chaining.

## Time Complexity

| Operation | Average     | Worst case  |
| --------- | ----------- | ----------- |
| add       | O(1)        | O(n)        |
| search    | O(1)        | O(n)        |
| display   | O(n + size) | O(n + size) |

The worst case happens when many keys fall into the same bucket.

## Limitations and Ideas for Improvement

- The hash function ignores character order, so anagrams (`"abc"` and `"cba"`) collide. A polynomial hash such as `h = h * 31 + c` spreads keys better.
- The table size is fixed; there is no automatic resizing (rehashing).
- No `remove` function yet.
- The class is not safe to copy (Rule of Three). Delete the copy constructor and `operator=`, or implement them.

## What I Practiced

- Dynamic memory with `new` / `delete` / `delete[]`
- Arrays of pointers (`Node**`)
- Singly linked lists
- Hashing and collision handling
