#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Song {
    int id;
    char name[50];
};

struct SNode {
    struct Song song;
    struct SNode* next;
};

struct SNode* createSNode(int id, const char* name) {
    struct SNode* newNode = (struct SNode*)malloc(sizeof(struct SNode));
    newNode->song.id = id;
    strcpy(newNode->song.name, name);
    newNode->next = NULL;
    return newNode;
}

void insertSongS(struct SNode** head, int id, const char* name) {
    struct SNode* newNode = createSNode(id, name);
    if (*head == NULL)
        *head = newNode;
    else {
        struct SNode* temp = *head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
    }
}

void displayS(struct SNode* head) {
    printf("\nSingly Linked List Playlist:\n");
    while (head) {
        printf("(%d) %s -> ", head->song.id, head->song.name);
        head = head->next;
    }
    printf("NULL\n");
}

struct DNode {
    struct Song song;
    struct DNode *next, *prev;
};

struct DNode* createDNode(int id, const char* name) {
    struct DNode* newNode = (struct DNode*)malloc(sizeof(struct DNode));
    newNode->song.id = id;
    strcpy(newNode->song.name, name);
    newNode->next = newNode->prev = NULL;
    return newNode;
}

void insertSongD(struct DNode** head, int id, const char* name) {
    struct DNode* newNode = createDNode(id, name);
    if (*head == NULL)
        *head = newNode;
    else {
        struct DNode* temp = *head;
        while (temp->next)
            temp = temp->next;
        temp->next = newNode;
        newNode->prev = temp;
    }
}

void displayD(struct DNode* head) {
    struct DNode* temp = head;
    printf("\nDoubly Linked List Playlist:\n");
    while (temp) {
        printf("(%d) %s <-> ", temp->song.id, temp->song.name);
        temp = temp->next;
    }
    printf("NULL\n");
}

struct CNode {
    struct Song song;
    struct CNode* next;
};

struct CNode* createCNode(int id, const char* name) {
    struct CNode* newNode = (struct CNode*)malloc(sizeof(struct CNode));
    newNode->song.id = id;
    strcpy(newNode->song.name, name);
    newNode->next = NULL;
    return newNode;
}

void insertSongC(struct CNode** head, int id, const char* name) {
    struct CNode* newNode = createCNode(id, name);
    if (*head == NULL) {
        *head = newNode;
        newNode->next = *head;  // Circular link
    } else {
        struct CNode* temp = *head;
        while (temp->next != *head)
            temp = temp->next;
        temp->next = newNode;
        newNode->next = *head;
    }
}

void displayC(struct CNode* head) {
    printf("\nCircular Linked List Playlist:\n");
    if (head == NULL) return;
    struct CNode* temp = head;
    do {
        printf("(%d) %s -> ", temp->song.id, temp->song.name);
        temp = temp->next;
    } while (temp != head);
    printf("(Back to Start)\n");
}

struct DCNode {
    struct Song song;
    struct DCNode *next, *prev;
};

struct DCNode* createDCNode(int id, const char* name) {
    struct DCNode* newNode = (struct DCNode*)malloc(sizeof(struct DCNode));
    newNode->song.id = id;
    strcpy(newNode->song.name, name);
    newNode->next = newNode->prev = newNode;  // circular both ways
    return newNode;
}

void insertSongDC(struct DCNode** head, int id, const char* name) {
    struct DCNode* newNode = createDCNode(id, name);
    if (*head == NULL)
        *head = newNode;
    else {
        struct DCNode* tail = (*head)->prev;
        tail->next = newNode;
        newNode->prev = tail;
        newNode->next = *head;
        (*head)->prev = newNode;
    }
}

void displayDC(struct DCNode* head) {
    printf("\nDoubly Circular Linked List Playlist:\n");
    if (head == NULL) return;
    struct DCNode* temp = head;
    do {
        printf("(%d) %s <-> ", temp->song.id, temp->song.name);
        temp = temp->next;
    } while (temp != head);
    printf("(Back to Start)\n");
}

int main() {

    struct SNode* sHead = NULL;
    insertSongS(&sHead, 1, "For a reason");
    insertSongS(&sHead, 2, "Baby");
    insertSongS(&sHead, 3, "Kalank");
    displayS(sHead);

    struct DNode* dHead = NULL;
    insertSongD(&dHead, 1, "Under the Influence");
    insertSongD(&dHead, 2, "Fein");
    insertSongD(&dHead, 3, "Kangna Tera Ni");
    displayD(dHead);

    struct CNode* cHead = NULL;
    insertSongC(&cHead, 1, "waste it on me");
    insertSongC(&cHead, 2, "Save your tears");
    insertSongC(&cHead, 3, "Reflections");
    displayC(cHead);

    struct DCNode* dcHead = NULL;
    insertSongDC(&dcHead, 1, "Attention");
    insertSongDC(&dcHead, 2, "We Don't Talk Anymore");
    insertSongDC(&dcHead, 3, "Left and Right");
    displayDC(dcHead);

    printf("\n Playlist operations completed successfully!\n");
    return 0;
}
