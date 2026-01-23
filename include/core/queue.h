#ifndef DS_QUEUE_H
#define DS_QUEUE_H
#include "events/events.h"

typedef struct QNode { Event e; struct QNode* next; } QNode;
typedef struct Queue { QNode* head; QNode* tail; } Queue;

void q_init(Queue* q);                   
int  q_is_empty(Queue* q);               
int  q_enqueue(Queue* q, Event e);       
int  q_dequeue(Queue* q, Event* out);    
void q_clear(Queue* q);                  

#endif
