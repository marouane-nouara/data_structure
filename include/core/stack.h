#ifndef DS_STACK_H
#define DS_STACK_H
typedef struct StNode{ int v; struct StNode* next; } StNode;
typedef struct Stack{ StNode* top; } Stack;

void st_init(Stack* s);             
int  st_push(Stack* s, int v);      
int  st_pop(Stack* s, int* out);    
int  st_is_empty(Stack* s);         
void st_clear(Stack* s);            

#endif
