#ifndef STACK_H
#define STACK_H

typedef struct node
{//similar to linked list

//pointer 
//char data would store one character but with char* data pointer to a string like main  

  char* data; //c-style string
  int number;
  struct node *next;//from linkedlist.h

} Node;

//function here
Node* push(Node *top, char* str, int numb);//so like Node* insert
Node* pop(Node *top); //Node* delete_node
void print_stack(Node *top); //printing

#endif
