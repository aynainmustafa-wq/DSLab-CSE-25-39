#include <stdio.h>
#include <stdlib.h>

#define MAX 50

int is_empty(int top) {
    return top == -1;
}

int is_full(int top) {
    return top == MAX - 1;
}

void push(int stack[], int *top, int value) {
    if (is_full(*top)) {
        printf("Stack Overflow\n");
        return;
    }
    (*top)++;
    stack[*top] = value;
}

int pop(int stack[], int *top) {
    if (is_empty(*top)) {
        printf("Stack Underflow\n");
        return -1;
    }
    int value = stack[*top];
    (*top)--;
    return value;
}

int peek(int stack[], int top) {
    if (is_empty(top)) {
        printf("Stack is empty\n");
        return -1;
    }
    return stack[top];
}

void traverse(int stack[], int top) {
    if (is_empty(top)) {
        printf("Stack is empty\n");
        return;
    }
    for (int i = top; i >= 0; i--) {
        printf("%d ", stack[i]);
    }
    printf("\n");
}

int main() {
    int stack[MAX];
    int top = -1;

    push(stack, &top, 12);
    push(stack, &top, 24);
    push(stack, &top, 36);
    traverse(stack, top);

    printf("Top element: %d\n", peek(stack, top));

    push(stack, &top, 48);
    push(stack, &top, 60);
    traverse(stack, top);

    printf("Popped: %d\n", pop(stack, &top));
    printf("Popped: %d\n", pop(stack, &top));
    traverse(stack, top);

    return 0;
}
