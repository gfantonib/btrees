#include <stdio.h>
#include "traverse.h"

/* Algorithm T — Inorder traversal using explicit stack (Knuth 2.3.1) */
void traverse_inorder(Node *head)
{
    Node *root = (head->ltag == 0) ? head->llink : NULL;
    if (!root)
        return;

    Node *stack[256];
    int top = 0;
    Node *P = root;

    printf("=== Algorithm T: Inorder Traversal ===\n");

    for (;;)
    {
        if (P != NULL)
        {
            stack[top++] = P;
            printf("  T3: push node %d, go left\n", P->value);
            P = (P->ltag == 0) ? P->llink : NULL;
        }
        else
        {
            if (top == 0)
            {
                printf("  T4: stack empty, done\n");
                return;
            }
            P = stack[--top];
            printf("  T5: visit node %d\n", P->value);
            P = (P->rtag == 0) ? P->rlink : NULL;
        }
    }
}

/* Preorder traversal using explicit stack: visit root, left, right */
void traverse_preorder(Node *head)
{
    Node *root = (head->ltag == 0) ? head->llink : NULL;
    if (!root)
        return;

    Node *stack[256];
    int top = 0;
    stack[top++] = root;

    printf("=== Preorder Traversal ===\n");

    while (top > 0)
    {
        Node *P = stack[--top];
        printf("  visit node %d\n", P->value);

        if (P->rtag == 0 && P->rlink)
        {
            stack[top++] = P->rlink;
            printf("  push right child %d\n", P->rlink->value);
        }
        if (P->ltag == 0 && P->llink)
        {
            stack[top++] = P->llink;
            printf("  push left child %d\n", P->llink->value);
        }
    }
    printf("  stack empty, done\n");
}

/* Postorder traversal using two stacks */
void traverse_postorder(Node *head)
{
    Node *root = (head->ltag == 0) ? head->llink : NULL;
    if (!root)
        return;

    Node *s1[256], *s2[256];
    int top1 = 0, top2 = 0;
    s1[top1++] = root;

    printf("=== Postorder Traversal ===\n");

    while (top1 > 0)
    {
        Node *P = s1[--top1];
        s2[top2++] = P;

        if (P->ltag == 0 && P->llink)
            s1[top1++] = P->llink;
        if (P->rtag == 0 && P->rlink)
            s1[top1++] = P->rlink;
    }

    while (top2 > 0)
    {
        Node *P = s2[--top2];
        printf("  visit node %d\n", P->value);
    }
    printf("  done\n");
}

/*
 * Algorithm S — Inorder successor in a threaded binary tree (Knuth 2.3.1).
 * No stack needed. Follows thread links directly to the successor.
 *
 * S1. Q = RLINK(P). If RTAG=1, Q is the successor (thread). Done.
 * S2. Otherwise search left: while LTAG(Q)=0, Q = LLINK(Q).
 */
void traverse_threaded(Node *head)
{
    Node *P = head;

    printf("=== Algorithm S: Threaded Inorder Traversal (no stack) ===\n");

    for (;;)
    {
        Node *Q = P->rlink;

        if (P->rtag == 0)
        {
            /* S2. RLINK is a real child — search left to find successor */
            while (Q->ltag == 0)
            {
                Q = Q->llink;
            }
        }

        if (Q == head)
        {
            printf("  reached HEAD, done\n");
            return;
        }

        printf("  S3: visit node %d\n", Q->value);
        P = Q;
    }
}

void traverse(Node *head, TraversalOrder order)
{
    switch (order)
    {
    case TRAV_PREORDER:
        traverse_preorder(head);
        break;
    case TRAV_POSTORDER:
        traverse_postorder(head);
        break;
    case TRAV_THREADED:
        traverse_threaded(head);
        break;
    case TRAV_INORDER:
    default:
        traverse_inorder(head);
        break;
    }
}
