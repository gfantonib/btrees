# Binary Tree Traversal Algorithms

Study project implementing binary tree traversal algorithms from Knuth's
*The Art of Computer Programming*, Volume 1, Section 2.3.1.

## Structure

```
bst.h / bst.c           — Threaded BST: node, insert, print, free, DSW rebalance
traverse.h / traverse.c  — All traversal algorithms
main.c                   — CLI driver
```

## The Node

Every node carries `ltag` and `rtag` fields (0 = child, 1 = thread).
The tree is **always built threaded** — null links are replaced by threads
pointing to the inorder predecessor (left) or successor (right).

A HEAD sentinel node wraps the tree (Knuth's list head convention):
- `HEAD->llink` = root of the tree
- `HEAD->rlink` = HEAD
- Leftmost node's left thread points to HEAD
- Rightmost node's right thread points to HEAD

The stack-based traversals simply check tags to distinguish children from
threads. Algorithm S uses the threads directly, needing no stack at all.

## Algorithms

| Name | Command | Source | Stack? |
|------|---------|--------|--------|
| Algorithm T — Inorder | `./btree N in` | Knuth 2.3.1 | Yes |
| Preorder | `./btree N pre` | Standard | Yes |
| Postorder | `./btree N post` | Two-stack | Yes |
| Algorithm S — Threaded Inorder | `./btree N thread` | Knuth 2.3.1 | **No** |
| DSW Rebalance | (always runs) | Day-Stout-Warren | No |

### Algorithm T (Inorder, stack-based)
Push current node, go left via real child links. When left is exhausted,
pop, visit, go right. Tags are checked so threads are never followed.

### Algorithm S (Threaded Inorder, no stack)
From node P: if RTAG=1, follow the thread directly to the inorder successor.
If RTAG=0, go right then search left until LTAG=1. No stack, no recursion.

### DSW Rebalance (Day-Stout-Warren)
Strips all threads, flattens tree into a vine via right rotations,
compresses vine into a balanced tree via left rotations, then rebuilds
all thread links in a single inorder pass. O(n) time, O(1) extra space.

## Build and Run

```bash
make clean && make
./btree 10            # default inorder (Algorithm T)
./btree 10 pre        # preorder
./btree 10 post       # postorder
./btree 10 thread     # threaded inorder (Algorithm S, no stack)
```

## Memory Check (macOS)

```bash
make leaks
```
