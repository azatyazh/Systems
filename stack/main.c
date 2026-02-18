#include<stdio.h>
#include"stack.h"

int main()
{
	Node* stack = NULL;

	stack = push(stack, "main", 0);

	stack = push(stack, "fun", 13);

	stack = push(stack, "sqrt", 64);

	stack = pop(stack);

	stack = push(stack, "sim", -3);

//should match (main,0), (fun,13), (sim,-3)

	printf("Final result = ");
	print_stack(stack);


	return 0;
}
