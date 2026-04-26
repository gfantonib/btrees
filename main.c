#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bst.h"
#include "traverse.h"

static TraversalOrder parse_order(const char *s)
{
    if (strcmp(s, "pre") == 0)
        return TRAV_PREORDER;
    if (strcmp(s, "post") == 0)
        return TRAV_POSTORDER;
    if (strcmp(s, "thread") == 0)
        return TRAV_THREADED;
    return TRAV_INORDER;
}

int main(int argc, char **argv)
{
    int count = 7;
    TraversalOrder order = TRAV_INORDER;

    if (argc > 1)
        count = atoi(argv[1]);
    if (argc > 2)
        order = parse_order(argv[2]);

    srand((unsigned)time(NULL));

    Node *head = create_tree();
    printf("Inserting %d random nodes (1-100):\n", count);
    for (int i = 0; i < count; i++)
    {
        int val = rand() % 100 + 1;
        printf("  %d", val);
        insert_tree(head, val);
    }

    Node *root = head->llink;
    printf("\n\nTree (height=%d):\n", tree_height(root));
    print_tree(root, 0);
    printf("\n");

    traverse(head, order);
    printf("\n");

    rebalance_dsw(head);

    root = head->llink;
    printf("Balanced tree (height=%d):\n", tree_height(root));
    print_tree(root, 0);
    printf("\n");

    traverse(head, order);

    free_tree(head);
    return 0;
}
