#include "header.h"

int insert(int data, RBNode **root)
{
    RBNode *new = malloc(sizeof(RBNode));
    if (!new)
        return FAILURE;

    new->data = data;
    new->color = RED;
    new->left = new->right = new->parent = NULL;

    if (*root == NULL)
    {
        *root = new;
        new->color = BLACK;
        return SUCCESS;
    }

    RBNode *temp = *root;
    RBNode *prev = NULL;

    while (temp != NULL)
    {
        prev = temp;
        if (data < temp->data)
            temp = temp->left;
        else if (data > temp->data)
            temp = temp->right;
        else
        {
            free(new);
            return FAILURE;
        }
    }

    new->parent = prev;
    if (data < prev->data)
        prev->left = new;
    else
        prev->right = new;

    checking(new, root);
    (*root)->color = BLACK;

    return SUCCESS;
}

void checking(RBNode *node, RBNode **root)
{
    RBNode *u;

    while (node != *root && node->parent->color == RED)
    {
        if (node->parent == node->parent->parent->left)
        {
            u = node->parent->parent->right;

            if (u != NULL && u->color == RED)
            {
                node->parent->color = BLACK;
                u->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }
            else
            {
                if (node == node->parent->right)
                {
                    node = node->parent;
                    leftRotate(node, root);
                }

                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                rightRotate(node->parent->parent, root);
            }
        }
        else
        {
            u = node->parent->parent->left;

            if (u != NULL && u->color == RED)
            {
                node->parent->color = BLACK;
                u->color = BLACK;
                node->parent->parent->color = RED;
                node = node->parent->parent;
            }
            else
            {
                if (node == node->parent->left)
                {
                    node = node->parent;
                    rightRotate(node, root);
                }

                node->parent->color = BLACK;
                node->parent->parent->color = RED;
                leftRotate(node->parent->parent, root);
            }
        }
    }

    (*root)->color = BLACK;
}

void leftRotate(RBNode *x, RBNode **root)
{
    RBNode *y = x->right;

    x->right = y->left;
    if (y->left != NULL)
        y->left->parent = x;

    y->parent = x->parent;

    if (x->parent == NULL)
        *root = y;
    else if (x == x->parent->left)
        x->parent->left = y;
    else
        x->parent->right = y;

    y->left = x;
    x->parent = y;
}

void rightRotate(RBNode *y, RBNode **root)
{
    RBNode *x = y->left;

    y->left = x->right;
    if (x->right != NULL)
        x->right->parent = y;

    x->parent = y->parent;

    if (y->parent == NULL)
        *root = x;
    else if (y == y->parent->right)
        y->parent->right = x;
    else
        y->parent->left = x;

    x->right = y;
    y->parent = x;
}

int search(int data, RBNode *root)
{
    if (root == NULL)
        return FAILURE;

    RBNode *temp = root;

    while (temp != NULL)
    {
        if (temp->data > data)
        {
            temp = temp->left;
        }
        else if (temp->data < data)
        {
            temp = temp->right;
        }
        else
        {
            return SUCCESS;
        }
    }
    return NOTFOUND;
}

int display(RBNode *root)
{
    if (root == NULL)
        return FAILURE;

    display(root->left);

    if (root->color == RED)
        printf("%d(R) -> ", root->data);
    else
        printf("%d(B) -> ", root->data);

    display(root->right);
}


int minimum(RBNode *root)
{
    if (root == NULL)
        return FAILURE;

    while (root->left != NULL)
    {
        root = root->left;
    }

    return root->data;
}

int maximum(RBNode *root)
{
    if (root == NULL)
        return FAILURE;

    while (root->right != NULL)
    {
        root = root->right;
    }

    return root->data;
}

int deleteNode(int data, RBNode **root)
{
    RBNode *z = *root;
    RBNode *x, *y;
    int y_original_color;

    while (z != NULL && z->data != data)
    {
        if (data < z->data)
            z = z->left;
        else
            z = z->right;
    }

    if (z == NULL)
        return NOTFOUND;

    y = z;
    y_original_color = y->color;

    if (z->left == NULL)
    {
        x = z->right;
        rbTransplant(root, z, z->right);
    }
    else if (z->right == NULL)
    {
        x = z->left;
        rbTransplant(root, z, z->left);
    }
    else
    {
        y = minimumNode(z->right);
        y_original_color = y->color;
        x = y->right;

        if (y->parent == z)
        {
            if (x != NULL)
                x->parent = y;
        }
        else
        {
            rbTransplant(root, y, y->right);
            y->right = z->right;
            y->right->parent = y;
        }

        rbTransplant(root, z, y);
        y->left = z->left;
        y->left->parent = y;
        y->color = z->color;
    }

    free(z);

    if (y_original_color == BLACK && x != NULL)
        deleteFix(x, root);

    return SUCCESS;
}

void deleteFix(RBNode *x, RBNode **root)
{
    RBNode *w;

    while (x != *root && x->color == BLACK)
    {
        if (x == x->parent->left)
        {
            w = x->parent->right;

            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                leftRotate(x->parent, root);
                w = x->parent->right;
            }

            if ((w->left == NULL || w->left->color == BLACK) &&
                (w->right == NULL || w->right->color == BLACK))
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->right == NULL || w->right->color == BLACK)
                {
                    if (w->left != NULL)
                        w->left->color = BLACK;
                    w->color = RED;
                    rightRotate(w, root);
                    w = x->parent->right;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->right != NULL)
                    w->right->color = BLACK;
                leftRotate(x->parent, root);
                x = *root;
            }
        }
        else
        {
            w = x->parent->left;

            if (w->color == RED)
            {
                w->color = BLACK;
                x->parent->color = RED;
                rightRotate(x->parent, root);
                w = x->parent->left;
            }

            if ((w->right == NULL || w->right->color == BLACK) &&
                (w->left == NULL || w->left->color == BLACK))
            {
                w->color = RED;
                x = x->parent;
            }
            else
            {
                if (w->left == NULL || w->left->color == BLACK)
                {
                    if (w->right != NULL)
                        w->right->color = BLACK;
                    w->color = RED;
                    leftRotate(w, root);
                    w = x->parent->left;
                }

                w->color = x->parent->color;
                x->parent->color = BLACK;
                if (w->left != NULL)
                    w->left->color = BLACK;
                rightRotate(x->parent, root);
                x = *root;
            }
        }
    }

    x->color = BLACK;
}

RBNode* minimumNode(RBNode *node)
{
    while (node->left != NULL)
        node = node->left;
    return node;
}

void rbTransplant(RBNode **root, RBNode *u, RBNode *v)
{
    if (u->parent == NULL)
        *root = v;
    else if (u == u->parent->left)
        u->parent->left = v;
    else
        u->parent->right = v;

    if (v != NULL)
        v->parent = u->parent;
}
