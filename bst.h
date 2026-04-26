#ifndef BST_H
#define BST_H

typedef struct Node
{
    int value;
    struct Node *llink;
    struct Node *rlink;
    int ltag; /* 0 = child, 1 = thread */
    int rtag; /* 0 = child, 1 = thread */
} Node;

Node *create_tree(void);
void insert_tree(Node *head, int val);
void print_tree(Node *n, int depth);
void free_tree(Node *head);

int tree_size(Node *n);
int tree_height(Node *n);
void rebalance_dsw(Node *head);

#endif
