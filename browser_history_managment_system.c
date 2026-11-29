#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char url[100];
    struct Node *prev;
    struct Node *next;
};
struct StackNode {
    char url[100];
    struct StackNode *next;
};

struct Node *head = NULL;
struct Node *curr = NULL;
struct StackNode *closedTop = NULL;
struct StackNode *logTop = NULL;

void push(struct StackNode **top, char url[]) {
    struct StackNode *temp = (struct StackNode *)malloc(sizeof(struct StackNode));
    strcpy(temp->url, url);
    temp->next = *top;
    *top = temp;
}

int pop(struct StackNode **top, char url[]) {
    if (*top == NULL) {
        return 0;
    }
    struct StackNode *temp = *top;
    strcpy(url, temp->url);
    *top = temp->next;
    free(temp);
    return 1;
}

void clearForward(struct Node *node) {
    struct Node *temp = node->next;
    while (temp != NULL) {
        struct Node *nextNode = temp->next;
        push(&closedTop, temp->url); 
        free(temp);
        temp = nextNode;
    }
    node->next = NULL;
}

void visit(char url[]) {
    struct Node *newNode = (struct Node *)malloc(sizeof(struct Node));
    strcpy(newNode->url, url);
    newNode->prev = NULL;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
        curr = newNode;
    } else {
        if (curr->next != NULL) {
            clearForward(curr);
        }
        newNode->prev = curr;
        curr->next = newNode;
        curr = newNode;
    }
    push(&logTop, url);
    printf("Opened: %s\n", curr->url);
}

void goBack(int steps) {
    int count = 0;
    while (steps > 0 && curr != NULL && curr->prev != NULL) {
        curr = curr->prev;
        steps--;
        count++;
    }
    if (count == 0) {
        printf("No previous page.\n");
    } else {
        printf("Moved back to: %s\n", curr->url);
    }
}

void goForward(int steps) {
    int count = 0;
    while (steps > 0 && curr != NULL && curr->next != NULL) {
        curr = curr->next;
        steps--;
        count++;
    }
    if (count == 0) {
        printf("No forward page.\n");
    } else {
        printf("Moved forward to: %s\n", curr->url);
    }
}

void reopenTab() {
    char url[100];
    if (pop(&closedTop, url)) {
        printf("Restoring tab: %s\n", url);
        visit(url);
    } else {
        printf("No closed tabs to restore.\n");
    }
}

void searchUrl(char key[]) {
    struct Node *temp = head;
    int found = 0;
    while (temp != NULL) {
        if (strstr(temp->url, key) != NULL) {
            printf("Found: %s\n", temp->url);
            found = 1;
        }
        temp = temp->next;
    }
    if (!found) {
        printf("No matching URL found.\n");
    }
}

void showHistory() {
    struct Node *temp = head;
    printf("\nBrowser History (DLL):\nNULL <-> ");
    while (temp != NULL) {
        if (temp == curr) {
            printf("[%s]* <-> ", temp->url);
        } else {
            printf("[%s] <-> ", temp->url);
        }
        temp = temp->next;
    }
    printf("NULL\n(* marks current page)\n");
}

void showStack(struct StackNode *top, char name[]) {
    printf("\n%s (Top to Bottom):\n", name);
    if (top == NULL) {
        printf("Empty\n");
        return;
    }
    struct StackNode *temp = top;
    while (temp != NULL) {
        printf("%s\n", temp->url);
        temp = temp->next;
    }
}

void freeAll() {
    char dummy[100];
    while (pop(&closedTop, dummy));
    while (pop(&logTop, dummy));

    struct Node *temp = head;
    while (temp != NULL) {
        struct Node *nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }
}

int main() {
    int choice, steps;
    char url[100];

    visit("google.com");

    while (1) {
        printf("\n1. Visit URL\n");
        printf("2. Back\n");
        printf("3. Forward\n");
        printf("4. Reopen Closed Tab\n");
        printf("5. Search History\n");
        printf("6. Show History (DLL)\n");
        printf("7. Show Closed Tabs Stack\n");
        printf("8. Show Visited Log Stack\n");
        printf("9. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter URL: ");
                scanf("%s", url);
                visit(url);
                showHistory();
                break;

            case 2:
                printf("How many steps back: ");
                scanf("%d", &steps);
                goBack(steps);
                showHistory();
                break;

            case 3:
                printf("How many steps forward: ");
                scanf("%d", &steps);
                goForward(steps);
                showHistory();
                break;

            case 4:
                reopenTab();
                showHistory();
                break;

            case 5:
                printf("Enter keyword to search: ");
                scanf("%s", url);
                searchUrl(url);
                break;

            case 6:
                showHistory();
                break;

            case 7:
                showStack(closedTop, "Closed Tabs Stack");
                break;

            case 8:
                showStack(logTop, "Visited Log Stack");
                break;

            case 9:
                freeAll();
                printf("Exiting...\n");
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}