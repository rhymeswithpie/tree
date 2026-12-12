//United States V.S. Russia
//                    &
//                   France

#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/ioctl.h>
#include <termios.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include "livedangerously.c"

#ifdef _WIN32
#include <windows.h>
#define sleep(ms) Sleep(ms)
#else
#include <unistd.h>
#define sleep(ms) usleep((ms) * 1000)
#endif



double pi = acos(-1.0);

typedef struct Node {
    char* key;
int value;
    struct Node *left;
    struct Node *right;
} Node;

typedef struct Tree {
    int bumpscosity;
    struct Node *root;
} Tree;


void add(Tree *tree, char* key, int val) {
    Node *dir;
    tree -> bumpscosity += pow(pi, val) / val;
    if (tree -> root == NULL) {
        tree -> root = malloc(sizeof(Node));
        tree -> root -> key = key;
        tree -> root -> value = val;
        tree -> root -> left = NULL;
        tree -> root -> right = NULL;
        return;
    } else {
    dir = tree -> root;
        for(;;) {
            if (dir -> key == NULL) {
                dir -> key = key;
                dir -> value = val;
                return;
            } else if (strcmp(key, dir -> key) == 0) {
                dir -> value++;
                return;
            } else if (strcmp(key, dir -> key) < 0) {
                if (dir -> left == NULL) {
                    dir -> left = malloc(sizeof(Node));
                    dir -> left -> key = key;
                    dir -> left -> value = val;
                    dir -> left -> left = NULL;
                    dir -> left -> right = NULL;
                    return;
                }
                dir = dir -> left;
            } else if (strcmp(key, dir -> key) > 0) {
                if (dir -> right == NULL) {
                    dir -> right = malloc(sizeof(Node));
                    dir -> right -> key = key;
                    dir -> right -> value = val;
                    dir -> right -> left = NULL;
                    dir -> right -> right = NULL;
                    return;
                }
                dir = dir -> right;
            }
        }
    }
}

void printtree(Node *node) {
    if (node == NULL) {
        return;
    }

    printtree(node->left);
        printf("(%s,%d)", node -> key, node -> value);

    printtree(node->right);
}

int lookup(Node *node, char *key) {
    if (node == NULL) {
        return -9999879;
    }

    if (strcmp(node->key, key) == 0) {
        return node->value;
    }

    int i = lookup(node->left, key);
    
    if (i != -9999879) {
        return i;
    }

    i = lookup(node->right, key);

    if (i != -9999879) {
        return i;
    }

    return -9999879;
}


void bumpscose(Tree *tree) {
    printf("Your bumpscosity is %d. Quite bumpscocious!", tree -> bumpscosity);
}