#include "header.h"

int main()
{
    int choice, val, a;
    RBNode *root = NULL;

    while (1)
    {
        printf("\n--- Red Black Tree Menu ---\n");
        printf("1. Insert\n");
        printf("2. Search\n");
        printf("3. Display (Inorder)\n");
        printf("4. Find Minimum\n");
        printf("5. Find Maximum\n");
        printf("6. Delete\n");
        printf("7. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
        case 1:
            printf("Enter a value : ");
            scanf("%d", &val);
            if (insert(val, &root))
                printf("Inserted successfully\n");
            else
                printf("Duplicate value\n");
            break;

        case 2:
            printf("Enter a value : ");
            scanf("%d", &val);
            if (search(val, root) == SUCCESS)
                printf("DATA FOUND\n");
            else
                printf("DATA NOT FOUND\n");
            break;

        case 3:
            if (root == NULL)
                printf("Tree is empty\n");
            else
            {
                display(root);
                printf("\n");
            }
            break;

        case 4:
            a = minimum(root);
            if (a)
                printf("Minimum : %d\n", a);
            else
                printf("Empty Tree\n");
            break;

        case 5:
            a = maximum(root);
            if (a)
                printf("Maximum : %d\n", a);
            else
                printf("Empty Tree\n");
            break;

        case 6:
            printf("Enter value to delete : ");
            scanf("%d", &val);
            if (deleteNode(val, &root) == SUCCESS)
                printf("Deleted successfully\n");
            else
                printf("Value not found\n");
            break;

        case 7:
            exit(0);

        default:
            printf("Invalid choice\n");
        }
    }
}
