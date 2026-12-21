#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

int is_empty(struct Node *top) {
    return top == NULL;
}

struct Node *push(struct Node *top, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return top;
    }

    newNode->data = value;
    newNode->next = top;
    return newNode;
}

struct Node *pop(struct Node *top, int *popped_value) {
    if (is_empty(top)) {
        printf("Stack Underflow\n");
        return NULL;
    }

    struct Node *temp = top;
    if (popped_value != NULL) {
        *popped_value = temp->data;
    }
    top = top->next;
    free(temp);

    return top;
}

int peek(struct Node *top) {
    if (is_empty(top)) {
        printf("Stack is empty\n");
        return -1;
    }
    return top->data;
}

void traverse(struct Node *top) {
    struct Node *temp = top;
    while (temp != NULL) {
        printf("%d -> ", temp->data);
        temp = temp->next;
    }
    printf("NULL\n");
}

void freeStack(struct Node *top) {
    while (top != NULL) {
        struct Node *temp = top;
        top = top->next;
        free(temp);
    }
}

int main() {
    struct Node *top = NULL;
    int popped;

    top = push(top, 12);
    top = push(top, 24);
    top = push(top, 36);
    traverse(top);

    printf("Top element: %d\n", peek(top));

    top = push(top, 48);
    top = push(top, 60);
    traverse(top);

    top = pop(top, &popped);
    printf("Popped: %d\n", popped);

    top = pop(top, &popped);
    printf("Popped: %d\n", popped);

    traverse(top);

    freeStack(top);

    return 0;
}
