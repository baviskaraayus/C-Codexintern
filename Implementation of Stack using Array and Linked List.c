#include <stdio.h>
#include <stdlib.h>

#define MAX 100

// Array-based stack
struct ArrayStack {
    int top;
    int capacity;
    int *array;
};

struct ArrayStack* createStack(int capacity) {
    struct ArrayStack* stack = (struct ArrayStack*)malloc(sizeof(struct ArrayStack));
    stack->capacity = capacity;
    stack->top = -1;
    stack->array = (int*)malloc(stack->capacity * sizeof(int));
    return stack;
}

int isFull(struct ArrayStack* stack) {
    return stack->top == stack->capacity - 1;
}

int isEmpty(struct ArrayStack* stack) {
    return stack->top == -1;
}

void push(struct ArrayStack* stack, int item) {
    if (isFull(stack)) {
        printf("Stack Overflow!\n");
        return;
    }
    stack->array[++stack->top] = item;
    printf("%d pushed to stack\n", item);
}

void pop(struct ArrayStack* stack) {
    if (isEmpty(stack)) {
        printf("Stack Underflow!\n");
        return;
    }
    printf("%d popped from stack\n", stack->array[stack->top--]);
}

void peek(struct ArrayStack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Top element is %d\n", stack->array[stack->top]);
}

void display(struct ArrayStack* stack) {
    if (isEmpty(stack)) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack elements: ");
    for (int i = 0; i <= stack->top; i++)
        printf("%d ", stack->array[i]);
    printf("\n");
}

// Linked-list based stack
struct Node {
    int data;
    struct Node* next;
};

struct Node* top = NULL;

void pushLL(int data) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = data;
    newNode->next = top;
    top = newNode;
    printf("%d pushed to stack (Linked List)\n", data);
}

void popLL() {
    if (top == NULL) {
        printf("Stack Underflow!\n");
        return;
    }
    struct Node* temp = top;
    printf("%d popped from stack (Linked List)\n", top->data);
    top = top->next;
    free(temp);
}

void peekLL() {
    if (top == NULL) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Top element is %d\n", top->data);
}

void displayLL() {
    if (top == NULL) {
        printf("Stack is empty!\n");
        return;
    }
    printf("Stack elements: ");
    struct Node* temp = top;
    while (temp != NULL) {
        printf("%d ", temp->data);
        temp = temp->next;
    }
    printf("\n");
}

int main() {
    int choice, type, val, capacity;
    printf("Choose Stack Implementation: 1. Array 2. Linked List: ");
    scanf("%d", &type);

    struct ArrayStack* stack = NULL;
    if (type == 1) {
        printf("Enter capacity of stack: ");
        scanf("%d", &capacity);
        stack = createStack(capacity);
    }

    while (1) {
        printf("\n===== Stack Menu =====\n");
        printf("1. Push\n2. Pop\n3. Peek\n4. Display\n5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter value to push: ");
                scanf("%d", &val);
                if (type == 1) push(stack, val);
                else pushLL(val);
                break;
            case 2:
                if (type == 1) pop(stack);
                else popLL();
                break;
            case 3:
                if (type == 1) peek(stack);
                else peekLL();
                break;
            case 4:
                if (type == 1) display(stack);
                else displayLL();
                break;
            case 5: exit(0);
            default: printf("Invalid choice!\n");
        }
    }
    return 0;
}