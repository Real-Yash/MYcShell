#ifndef QUEUE_H_
#define QUEUE_H_

struct NodeAddr {
    char* elem;
    struct NodeAddr* next;
};

struct QueueNode {
    struct NodeAddr* front;
    struct NodeAddr* rear;
    int numelems;
};

typedef struct QueueNode* Queue;

Queue Init(Queue q);
void Pushback(Queue q, char* str);
void Print(Queue q);
char* findElem(Queue q, int index);

#endif