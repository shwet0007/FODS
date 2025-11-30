#include <stdio.h>
#include <stdlib.h>

struct Node {
    int coeff;              // Coefficient
    int pow;                // Power of x
    struct Node* next;      // Pointer to next term
};

struct Node* createNode(int c, int p) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->coeff = c;
    newNode->pow = p;
    newNode->next = NULL;
    return newNode;
}

void insert(struct Node** head, int c, int p) {
    struct Node* newNode = createNode(c, p);
    if (*head == NULL) {
        *head = newNode;
    } else {
        struct Node* temp = *head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

void display(struct Node* head) {
    struct Node* temp = head;
    while (temp != NULL) {
        printf("%dx^%d", temp->coeff, temp->pow);
        if (temp->next != NULL)
            printf(" + ");
        temp = temp->next;
    }
    printf("\n");
}

struct Node* addPolynomials(struct Node* poly1, struct Node* poly2) {
    struct Node* result = NULL;
    struct Node *p1 = poly1, *p2 = poly2;

    while (p1 != NULL && p2 != NULL) {
        if (p1->pow == p2->pow) {
            insert(&result, p1->coeff + p2->coeff, p1->pow);
            p1 = p1->next;
            p2 = p2->next;
        } else if (p1->pow > p2->pow) {
            insert(&result, p1->coeff, p1->pow);
            p1 = p1->next;
        } else {
            insert(&result, p2->coeff, p2->pow);
            p2 = p2->next;
        }
    }

    while (p1 != NULL) {
        insert(&result, p1->coeff, p1->pow);
        p1 = p1->next;
    }
    while (p2 != NULL) {
        insert(&result, p2->coeff, p2->pow);
        p2 = p2->next;
    }

    return result;
}

struct GNode {
    int coeff;
    int pow;
    struct GNode* next;
};

void insertGLL(struct GNode** head, int c, int p) {
    if (c == 0) return; // Skip zero terms
    struct GNode* newNode = (struct GNode*)malloc(sizeof(struct GNode));
    newNode->coeff = c;
    newNode->pow = p;
    newNode->next = NULL;

    if (*head == NULL) {
        *head = newNode;
    } else {
        struct GNode* temp = *head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }
}

void displayGLL(struct GNode* head) {
    struct GNode* temp = head;
    while (temp != NULL) {
        printf("%dx^%d", temp->coeff, temp->pow);
        if (temp->next != NULL)
            printf(" + ");
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    printf("===== Polynomial Addition using Singly Linked List =====\n");

    struct Node* poly1 = NULL;
    struct Node* poly2 = NULL;
    struct Node* sum = NULL;

    // Polynomial 1: 3x^2 + 2x^1 + 1x^0
    insert(&poly1, 3, 2);
    insert(&poly1, 2, 1);
    insert(&poly1, 1, 0);

    // Polynomial 2: 4x^2 + 5x^1 + 6x^0
    insert(&poly2, 4, 2);
    insert(&poly2, 5, 1);
    insert(&poly2, 6, 0);

    printf("\nPolynomial 1: ");
    display(poly1);

    printf("Polynomial 2: ");
    display(poly2);

    sum = addPolynomials(poly1, poly2);

    printf("Sum: ");
    display(sum);

    printf("\n===== Sparse Polynomial using Generalized Linked List (GLL) =====\n");

    struct GNode* sparsePoly = NULL;

    // Represent 5x^100 + 3x^2
    insertGLL(&sparsePoly, 5, 100);
    insertGLL(&sparsePoly, 3, 2);

    printf("\nSparse Polynomial (GLL): ");
    displayGLL(sparsePoly);

    printf("\nProgram finished successfully!\n");
    return 0;
}
