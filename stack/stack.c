#include<stdio.h>
#include<stdlib.h>
#include"stack.h"

//implementing all stack functions first push(first), pop(the first one)
//printing reminds me of lab5

//push similar to insert
Node* push(Node* top, char* str, int numb)
{
  Node* freshNode = (Node*)malloc(sizeof(Node));
  freshNode->data = str; //p-> value = value bit w strings
  freshNode->number = numb;


//head inswert like p->next=temp
  freshNode->next = top; //but always insert at head

  return freshNode;
}

//similar to delete node but always removes head hopefully simpler
Node* pop(Node* top)
{

  if(top == NULL)
  {
	printf("[empty stack]\n"); //if null print empty stack
	return NULL;
  }

//free list? pointer movement
  Node* newTop = top->next;
  free(top); //free(temp)


  return newTop;

}

void print_stack(Node* top)
{
  if(top == NULL)
  {
        printf("[empty stack]\n"); //if null print empty stack
        return;
  }

//similar to print list counting logic
  int count = 0;
  Node* current = top; //Node*temp = p

  while(current != NULL)
  {
        count++;
        current = current->next; //temp = temp->next
  }

//instructions printing from bottom to top
  for(int i = count - 1; i >= 0; i--)
  {
    current = top;
  //move correct place
        for(int j = 0; j < i; j++)
        {
           current = current -> next; //similar temp=temp->next
        }

  printf("(%s,%d)", current->data, current->number); 
  //printf("%d ", temp->value)

  //spacing!!
  if(i > 0)
  {
   printf(", ");
  }

  }
  printf("\n");
}

}
