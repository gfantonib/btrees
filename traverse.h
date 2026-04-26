#ifndef TRAVERSE_H
#define TRAVERSE_H

#include "bst.h"

typedef enum
{
    TRAV_INORDER,
    TRAV_PREORDER,
    TRAV_POSTORDER,
    TRAV_THREADED
} TraversalOrder;

void traverse_inorder(Node *head);
void traverse_preorder(Node *head);
void traverse_postorder(Node *head);
void traverse_threaded(Node *head);
void traverse(Node *head, TraversalOrder order);

#endif
