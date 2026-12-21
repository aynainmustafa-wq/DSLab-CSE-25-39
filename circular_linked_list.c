#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void traverse(struct Node *head) {
    if (head == NULL) {
        printf("\n");
        return;
    }

    struct Node *temp = head;
    do {
        printf("%d ", temp->data);
        temp = temp->next;
    } while (temp != head);
    printf("\n");
}

struct Node *insert_begin(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return head;
    }

    newNode->data = value;

    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }

    struct Node *last = head;
    while (last->next != head) {
        last = last->next;
    }

    newNode->next = head;
    last->next = newNode;
    return newNode;
}

struct Node *insert_end(struct Node *head, int value) {
    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return head;
    }

    newNode->data = value;

    if (head == NULL) {
        newNode->next = newNode;
        return newNode;
    }

    struct Node *last = head;
    while (last->next != head) {
        last = last->next;
    }

    last->next = newNode;
    newNode->next = head;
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

    if (head == NULL) {
        printf("Invalid position\n");
        return head;
    }

    struct Node *temp = head;
    for (int i = 1; i < pos - 1 && temp->next != head; i++) {
        temp = temp->next;
    }

    if (temp->next == head && pos > 2) {
        int count = 1;
        struct Node *curr = head;
        while (curr->next != head) {
            curr = curr->next;
            count++;
        }
        if (pos > count + 1) {
            printf("Invalid position\n");
            return head;
        }
    }

    struct Node *newNode = malloc(sizeof(struct Node));
    if (newNode == NULL) {
        printf("No Memory Allocated\n");
        return head;
    }

    newNode->data = value;
    newNode->next = temp->next;
    temp->next = newNode;

    return head;
}

struct Node *delatbeg(struct Node *head) {
    if (head == NULL) {
        return NULL;
    }

    if (head->next == head) {
        free(head);
        return NULL;
    }

    struct Node *last = head;
    while (last->next != head) {
        last = last->next;
    }

    struct Node *temp = head;
    head = head->next;
    last->next = head;
    free(temp);

    return head;
}

struct Node *delatend(struct Node *head) {
    if (head == NULL) {
        return NULL;
    }

    if (head->next == head) {
        free(head);
        return NULL;
    }

    struct Node *temp = head;
    while (temp->next->next != head) {
        temp = temp->next;
    }

    free(temp->next);
    temp->next = head;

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
    for (int i = 1; i < pos - 1 && temp->next != head; i++) {
        temp = temp->next;
    }

    if (temp->next == head) {
        return head;
    }

    struct Node *del = temp->next;
    temp->next = del->next;
    free(del);

    return head;
}

void freeList(struct Node *head) {
    if (head == NULL) {
        return;
    }

    struct Node *curr = head->next;
    while (curr != head) {
        struct Node *temp = curr;
        curr = curr->next;
        free(temp);
    }
    free(head);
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
    second->data = 24;
    third->data = 36;

    head->next = second;
    second->next = third;
    third->next = head;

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
