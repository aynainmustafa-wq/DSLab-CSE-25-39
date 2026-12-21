#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node *next;
};

void traverse(struct Node *head) {
    struct Node *p = head;

    while (p != NULL) {
        printf("%d -> ", p->data);
        p = p->next;
    }

    printf("NULL\n");
}

struct Node *insert_begin(struct Node *head, int value) {
    struct Node *new = malloc(sizeof(struct Node));

    if (new == NULL) {
        printf("Memory not allocated\n");
        return head;
    }

    new->data = value;
    new->next = head;
    head = new;

    traverse(head);
    return head;
}

struct Node *insert_end(struct Node *head, int value) {
    struct Node *new = malloc(sizeof(struct Node));

    if (new == NULL) {
        printf("Memory not allocated\n");
        return head;
    }

    new->data = value;
    new->next = NULL;

    if (head == NULL) {
        head = new;
    } else {
        struct Node *p = head;

        while (p->next != NULL) {
            p = p->next;
        }

        p->next = new;
    }

    traverse(head);
    return head;
}

struct Node *insert_at_any(struct Node *head, int value, int pos) {
    if (pos < 1) {
        printf("Invalid position\n");
        return head;
    }

    if (pos == 1) {
        return insert_begin(head, value);
    }

    struct Node *p = head;

    for (int i = 1; i < pos - 1 && p != NULL; i++) {
        p = p->next;
    }

    if (p == NULL) {
        printf("Invalid position\n");
        return head;
    }

    struct Node *new = malloc(sizeof(struct Node));

    if (new == NULL) {
        printf("Memory not allocated\n");
        return head;
    }

    new->data = value;
    new->next = p->next;
    p->next = new;

    traverse(head);
    return head;
}

struct Node *delbeg(struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return head;
    }

    struct Node *temp = head;
    head = head->next;
    free(temp);

    traverse(head);
    return head;
}

struct Node *delend(struct Node *head) {
    if (head == NULL) {
        printf("List is empty\n");
        return head;
    }

    if (head->next == NULL) {
        free(head);
        head = NULL;
    } else {
        struct Node *p = head;

        while (p->next->next != NULL) {
            p = p->next;
        }

        free(p->next);
        p->next = NULL;
    }

    traverse(head);
    return head;
}

struct Node *delatany(struct Node *head, int pos) {
    if (head == NULL) {
        printf("List is empty\n");
        return head;
    }

    if (pos < 1) {
        printf("Invalid position\n");
        return head;
    }

    if (pos == 1) {
        return delbeg(head);
    }

    struct Node *p = head;

    for (int i = 1; i < pos - 1 && p != NULL; i++) {
        p = p->next;
    }

    if (p == NULL || p->next == NULL) {
        printf("Invalid position\n");
        return head;
    }

    struct Node *temp = p->next;
    p->next = temp->next;
    free(temp);

    traverse(head);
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
    struct Node *head, *second, *third;

    head = malloc(sizeof(struct Node));
    second = malloc(sizeof(struct Node));
    third = malloc(sizeof(struct Node));

    if (head == NULL || second == NULL || third == NULL) {
        printf("Memory not allocated\n");
        free(head);
        free(second);
        free(third);
        return 1;
    }

    head->data = 15;
    second->data = 30;
    third->data = 45;

    head->next = second;
    second->next = third;
    third->next = NULL;

    printf("Initial list: ");
    traverse(head);

    head = insert_begin(head, 7);

    head = insert_end(head, 90);

    head = insert_at_any(head, 60, 4);

    head = delbeg(head);

    head = delend(head);

    head = delatany(head, 3);

    freeList(head);

    return 0;
}
