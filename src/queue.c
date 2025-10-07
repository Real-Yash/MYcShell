#include "headers.h"
#include "queue.h"

// Initialize a queue
Queue Init(Queue q) {
    q = (Queue)malloc(sizeof(struct QueueNode));
    q->front = NULL;
    q->rear = NULL;
    q->numelems = 0;
    return q;
}

// Push an element to the back of the queue
void Pushback(Queue q, char* str) {
    if(q == NULL) return;
    
    struct NodeAddr* newnode = (struct NodeAddr*)malloc(sizeof(struct NodeAddr));
    newnode->elem = str;
    newnode->next = NULL;
    
    if(q->rear == NULL) {
        q->front = newnode;
        q->rear = newnode;
    } else {
        q->rear->next = newnode;
        q->rear = newnode;
    }
    
    q->numelems++;
}

// Print all elements in the queue
void Print(Queue q) {
    if(q == NULL || q->front == NULL) return;
    
    struct NodeAddr* current = q->front;
    int i = 1;
    
    while(current != NULL) {
        printf("%d. %s", i++, current->elem);
        current = current->next;
    }
}

// Find an element by index (1-based)
char* findElem(Queue q, int index) {
    if(q == NULL || q->front == NULL || index < 1 || index > q->numelems) {
        return NULL;
    }
    
    struct NodeAddr* current = q->front;
    int i = 1;
    
    while(current != NULL && i < index) {
        current = current->next;
        i++;
    }
    
    return current->elem;
}