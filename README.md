# Red-Black Tree

An implementation of a **Red-Black Tree** (a self-balancing binary search tree) in C, with a menu-driven command-line interface. Supports insertion, deletion, minimum/maximum operations, search and in-order printing, while keeping the tree balanced after every change.

## Features

- **Insert** an integer (duplicates are rejected)
- **Delete** a given value
- **Find / delete minimum** and **find / delete maximum**, showing the node colour
- **Search** for a value
- **Print** the tree in order with each node's colour, e.g. `5(R) 10(B) 20(R)`
- Uses a single shared **sentinel `nil` node**, as in the CLRS design
- Safe input handling: invalid numbers and EOF do not crash or loop forever

## Red-Black Tree properties maintained

1. Every node is red or black
2. The root is black
3. Every leaf (`nil`) is black
4. A red node never has a red child
5. Every path from a node to its descendant leaves has the same number of black nodes

These rules keep the height at `O(log n)`, so insert, delete and search all run in `O(log n)`.

## How it works

| Operation | Approach |
|-----------|----------|
| Insert | Standard BST insert (new node red), then `insert_fixup` recolours and rotates (uncle red, inner child, outer child cases) |
| Delete | BST delete using `transplant` and the in-order successor, then `delete_fixup` handles the four sibling cases when a black node is removed |
| Rotations | `left_rotate` and `right_rotate` keep parent links and the root pointer correct |
| Min / Max | Walk down the left / right edge; delete-min and delete-max reuse `delete` |

```c
typedef struct node {
    struct node *left;
    data_t data;
    struct node *right;
    Color color;           // red or black
    struct node *parent;
} tree_t;

typedef struct {
    tree_t *root;
    tree_t *nil;           // shared black sentinel
} emp_node;
```

## Build

Requires `gcc` and `make`.

```bash
make          # builds a.out
make clean    # removes object files and binary
```

## Usage

```bash
./a.out
```

```
1. Insert
2. Delete
3. Find Minimum
4. Delete Minimum
5. Find Maximum
6. Delete Maximum
7. Search.
8. Print.
```

### Sample run

Inserting 10, 20, 5, then printing, finding the minimum and deleting 20:

```
Enter your operation : 8
5(R) 10(B) 20(R)

Enter your operation : 3
Minimum data: 5 (red)

Enter your operation : 2
Enter the data to be deleted from the RB Tree: 20
DELETION COMPLETE SUCCESSFULLY.

Enter your operation : 8
5(R) 10(B)
```

## Testing

I checked the implementation with a randomized stress test: 200 rounds of 2000 random inserts, deletes, delete-min and delete-max operations on values 0-299. After every operation it verified the root is black, no red node has a red child, all paths have equal black height, the BST ordering and parent pointers are correct, and search results match a reference array. It passed with AddressSanitizer and UBSan enabled.

## Project structure

```
Red-Black-Tree/
├── rbt.h             # structures and prototypes
├── main.c            # menu driver and input handling
├── 1.insert.c        # insert and nil initialisation
├── 2.delete.c        # delete, transplant, successor search
├── 3.find_min.c
├── 4.delete_min.c
├── 5.find_max.c
├── 6.delete_max.c
├── 7.search.c
├── 8.print.c         # in-order print
├── function.c        # rotations, insert_fixup, delete_fixup
└── Makefile
```

## Limitations

- Stores `int` values only
- The tree is not freed when the program exits (the OS reclaims it)
- Duplicate values are not allowed

## Concepts demonstrated

Self-balancing trees, rotations and recolouring, sentinel nodes, pointer manipulation, modular multi-file C programming, input validation, Makefiles.

## Author

Dinesh Kumar S – Embedded Systems student, Bangalore
