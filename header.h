#ifndef HEADER_H
#define HEADER_H

#include <stdio.h>
#include <stdlib.h>

#define SUCCESS 1
#define FAILURE 0
#define NOTFOUND 2

typedef enum
{
    RED,
    BLACK
} Color;

typedef struct RBNode
{
    int data;
    Color color;
    struct RBNode *left, *right, *parent;
} RBNode;


int insert(int data, RBNode **root);
void checking(RBNode *node, RBNode **root);
void leftRotate(RBNode *x,RBNode **root);
void rightRotate(RBNode *y,RBNode **root);
int search(int data,RBNode *root);
int display(RBNode *root);
int minimum(RBNode *root);
int maximum(RBNode *root);
void rbTransplant(RBNode **root, RBNode *u, RBNode *v);
RBNode* minimumNode(RBNode *node);
void deleteFix(RBNode *x, RBNode **root);
int deleteNode(int data, RBNode **root);


#endif