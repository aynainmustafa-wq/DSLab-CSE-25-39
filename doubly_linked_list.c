#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *prev;
    struct Node *next;
};

void traverse(struct Node *head) {
    struct Node *temp = head;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

struct Node *insert_begin(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return head;
    }

    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = head;

    if (head != NULL) {
        head->prev = newNode;
    }

    return newNode;
}

struct Node *insert_end(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return head;
    }

    newNode->data = value;
    newNode->next = NULL;

    if (head == NULL) {
        newNode->prev = NULL;
        return newNode;
    }

    struct Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->next = newNode;
    newNode->prev = temp;

    return head;
}

struct Node *insert_at_any(struct Node *head, int pos, int value) {
    if (pos < 1) {
        printf("Invalid position\n");
        return head;
    }

    if (pos == 1) {
        return insert_begin(head, value);
    }

    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Invalid position\n");
        return head;
    }

    if (temp->next == NULL) {
        return insert_end(head, value);
    }

    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return head;
    }

    newNode->data = value;
    newNode->next = temp->next;
    newNode->prev = temp;
    temp->next->prev = newNode;
    temp->next = newNode;

    return head;
}

struct Node *delatbeg(struct Node *head) {
    if (head == NULL) {
        return NULL;
    }

    struct Node *temp = head;
    head = head->next;

    if (head != NULL) {
        head->prev = NULL;
    }

    free(temp);
    return head;
}

struct Node *delatend(struct Node *head) {
    if (head == NULL) {
        return NULL;
    }

    if (head->next == NULL) {
        free(head);
        return NULL;
    }

    struct Node *temp = head;
    while (temp->next != NULL) {
        temp = temp->next;
    }

    temp->prev->next = NULL;
    free(temp);

    return head;
}

struct Node *delatany(struct Node *head, int pos) {
    if (head == NULL || pos < 1) {
        return head;
    }

    if (pos == 1) {
        return delatbeg(head);
    }

    struct Node *temp = head;
    for (int i = 1; i < pos && temp != NULL; i++) {
        temp = temp->next;
    }

    if (temp == NULL) {
        return head;
    }

    if (temp->next == NULL) {
        return delatend(head);
    }

    temp->prev->next = temp->next;
    temp->next->prev = temp->prev;
    free(temp);

    return head;
}

void freeList(struct Node *head) {
    while (head != NULL) {
        struct Node *temp = head;
        head = head->next;
        free(temp);
    }
}

int main() {
    struct Node *head = malloc(sizeof(struct Node));
    struct Node *second = malloc(sizeof(struct Node));
    struct Node *third = malloc(sizeof(struct Node));

    if (head == NULL || second == NULL || third == NULL) {
        printf("No Memory Allocated\n");
        free(head);
        free(second);
        free(third);
        return 1;
    }

    head->data = 12;
    head->prev = NULL;
    head->next = second;

    second->data = 24;
    second->prev = head;
    second->next = third;

    third->data = 36;
    third->prev = second;
    third->next = NULL;

    traverse(head);

    head = insert_begin(head, 4);
    traverse(head);

    head = insert_end(head, 60);
    traverse(head);

    head = insert_at_any(head, 3, 18);
    traverse(head);

    head = insert_at_any(head, 6, 48);
    traverse(head);

    head = delatbeg(head);
    traverse(head);

    head = delatany(head, 2);
    traverse(head);

    head = delatend(head);
    traverse(head);

    freeList(head);

    return 0;
}
