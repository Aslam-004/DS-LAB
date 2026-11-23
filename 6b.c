
#include <stdio.h>
#include <stdlib.h>

struct Node
{
    struct Node *prev;
    int data;
    struct Node *next;
};

struct Node *head = NULL;

void create()
{
    struct Node *newNode, *temp;
    int n, i;

    printf("Enter number of nodes: ");
    scanf("%d", &n);

    for(i = 0; i < n; i++)
    {
        newNode = (struct Node*)malloc(sizeof(struct Node));

        printf("Enter data: ");
        scanf("%d", &newNode->data);

        newNode->prev = NULL;
        newNode->next = NULL;

        if(head == NULL)
        {
            head = newNode;
            temp = newNode;
        }
        else
        {
            temp->next = newNode;
            newNode->prev = temp;
            temp = newNode;
        }
    }
}

void insertLeft(int key, int value)
{
    struct Node *temp, *newNode;

    temp = head;

    while(temp != NULL && temp->data != key)
    {
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Node not found\n");
        return;
    }

    newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;

    newNode->prev = temp->prev;
    newNode->next = temp;

    if(temp->prev != NULL)
    {
        temp->prev->next = newNode;
    }
    else
    {
        head = newNode;
    }

    temp->prev = newNode;

    printf("Node inserted\n");
}

void deleteNode(int key)
{
    struct Node *temp = head;

    while(temp != NULL && temp->data != key)
    {
        temp = temp->next;
    }

    if(temp == NULL)
    {
        printf("Node not found\n");
        return;
    }

    if(temp->prev != NULL)
    {
        temp->prev->next = temp->next;
    }
    else
    {
        head = temp->next;
    }

    if(temp->next != NULL)
    {
        temp->next->prev = temp->prev;
    }

    free(temp);

    printf("Node deleted\n");
}


void display()
{
    struct Node *temp = head;

    printf("NULL <-> ");

    while(temp != NULL)
    {
        printf("%d <-> ", temp->data);
        temp = temp->next;
    }

    printf("NULL\n");
}

int main()
{
    int key, value;

    create();

    printf("\nDoubly linked list:\n");
    display();

    printf("\nEnter the value to the left of which to insert: ");
    scanf("%d", &key);

    printf("Enter new value: ");
    scanf("%d", &value);

    insertLeft(key, value);

    printf("\nAfter insertion:\n");
    display();

    printf("\nEnter value to delete: ");
    scanf("%d", &key);

    deleteNode(key);

    printf("\nAfter deletion:\n");
    display();

    return 0;
}
