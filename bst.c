#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "bst.h"

/*
 * Create an empty threaded tree.
 * Returns the HEAD sentinel node (Knuth 2.3.1 convention):
 *   HEAD->llink = root (or HEAD if empty)
 *   HEAD->rlink = HEAD
 */
Node *create_tree(void)
{
    Node *head = malloc(sizeof(Node));
    head->value = 0;
    head->llink = head;
    head->rlink = head;
    head->ltag = 1; /* empty: llink is thread back to self */
    head->rtag = 0;
    return head;
}

/*
 * Threaded BST insert.
 * Walks down using real child links, inserts as leaf,
 * inherits the parent's thread for predecessor/successor.
 */
void insert_tree(Node *head, int val)
{
    Node *n = malloc(sizeof(Node));
    n->value = val;

    /* Empty tree: first node */
    if (head->ltag == 1)
    {
        head->llink = n;
        head->ltag = 0;
        n->llink = head;
        n->ltag = 1;
        n->rlink = head;
        n->rtag = 1;
        return;
    }

    Node *P = head->llink;
    for (;;)
    {
        if (val <= P->value)
        {
            if (P->ltag == 0)
            {
                P = P->llink;
            }
            else
            {
                /* Insert as left child of P */
                n->llink = P->llink; /* inherit predecessor thread */
                n->ltag = 1;
                n->rlink = P; /* successor is P */
                n->rtag = 1;
                P->llink = n;
                P->ltag = 0;
                return;
            }
        }
        else
        {
            if (P->rtag == 0)
            {
                P = P->rlink;
            }
            else
            {
                /* Insert as right child of P */
                n->rlink = P->rlink; /* inherit successor thread */
                n->rtag = 1;
                n->llink = P; /* predecessor is P */
                n->ltag = 1;
                P->rlink = n;
                P->rtag = 0;
                return;
            }
        }
    }
}

void print_tree(Node *n, int depth)
{
    if (!n)
        return;
    if (n->rtag == 0)
        print_tree(n->rlink, depth + 1);
    for (int i = 0; i < depth; i++)
        printf("    ");
    printf("%d\n", n->value);
    if (n->ltag == 0)
        print_tree(n->llink, depth + 1);
}

static void free_nodes(Node *n)
{
    if (!n)
        return;
    if (n->ltag == 0)
        free_nodes(n->llink);
    if (n->rtag == 0)
        free_nodes(n->rlink);
    free(n);
}

void free_tree(Node *head)
{
    if (head->ltag == 0 && head->llink != head)
        free_nodes(head->llink);
    free(head);
}

int tree_size(Node *n)
{
    if (!n)
        return 0;
    int ls = (n->ltag == 0) ? tree_size(n->llink) : 0;
    int rs = (n->rtag == 0) ? tree_size(n->rlink) : 0;
    return 1 + ls + rs;
}

int tree_height(Node *n)
{
    if (!n)
        return 0;
    int lh = (n->ltag == 0) ? tree_height(n->llink) : 0;
    int rh = (n->rtag == 0) ? tree_height(n->rlink) : 0;
    return 1 + (lh > rh ? lh : rh);
}

/* --- DSW Rebalance --- */

/* Remove all threads, leaving a plain BST with NULL for absent children */
static void strip_threads(Node *n)
{
    if (!n)
        return;
    Node *left = (n->ltag == 0) ? n->llink : NULL;
    Node *right = (n->rtag == 0) ? n->rlink : NULL;
    n->llink = left;
    n->rlink = right;
    n->ltag = 0;
    n->rtag = 0;
    strip_threads(left);
    strip_threads(right);
}

/* Rebuild threads via inorder walk on an unthreaded tree */
static void rethread_walk(Node *n, Node **prev, Node *head)
{
    if (!n)
        return;

    if (n->llink)
        rethread_walk(n->llink, prev, head);

    if (!n->llink)
    {
        n->ltag = 1;
        n->llink = *prev;
    }
    if (*prev != head && (*prev)->rlink == NULL)
    {
        (*prev)->rtag = 1;
        (*prev)->rlink = n;
    }

    *prev = n;

    if (n->rlink)
        rethread_walk(n->rlink, prev, head);
}

static void tree_to_vine(Node *dummy_root, int *size)
{
    Node *tail = dummy_root;
    Node *rest = tail->rlink;
    int cnt = 0;

    while (rest)
    {
        if (!rest->llink)
        {
            tail = rest;
            rest = rest->rlink;
            cnt++;
        }
        else
        {
            Node *tmp = rest->llink;
            rest->llink = tmp->rlink;
            tmp->rlink = rest;
            rest = tmp;
            tail->rlink = tmp;
        }
    }
    *size = cnt;
}

static void compress(Node *dummy_root, int count)
{
    Node *scanner = dummy_root;
    for (int i = 0; i < count; i++)
    {
        Node *child = scanner->rlink;
        scanner->rlink = child->rlink;
        scanner = scanner->rlink;
        child->rlink = scanner->llink;
        scanner->llink = child;
    }
}

static void vine_to_tree(Node *dummy_root, int size)
{
    int leaves = size + 1 - (1 << (int)log2(size + 1));
    compress(dummy_root, leaves);
    size -= leaves;
    while (size > 1)
    {
        compress(dummy_root, size / 2);
        size /= 2;
    }
}

void rebalance_dsw(Node *head)
{
    Node *root = head->llink;
    if (!root || root == head)
        return;

    printf("=== DSW Rebalance ===\n");

    /* Strip threads so DSW sees a plain BST */
    strip_threads(root);

    /* DSW uses its own dummy whose rlink = root */
    Node dummy = {0, NULL, root, 0, 0};
    int size = 0;

    printf("  Phase 1: tree -> vine\n");
    tree_to_vine(&dummy, &size);
    printf("  Vine has %d nodes\n", size);

    printf("  Phase 2: vine -> balanced tree\n");
    vine_to_tree(&dummy, size);

    /* Update head to point to new root */
    head->llink = dummy.rlink;
    head->ltag = 0;

    /* Rebuild all threads */
    Node *prev = head;
    rethread_walk(head->llink, &prev, head);
    if (prev != head)
    {
        prev->rtag = 1;
        prev->rlink = head;
    }

    printf("  Rebalance complete\n\n");
}
