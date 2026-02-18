#include <stdio.h>
#include <stdlib.h>

#define MEMORY_CAPACITY_WORDS 64
int memory[MEMORY_CAPACITY_WORDS];//the memory we can allocate
int* end;//a pointer to the last element of memory

int mymalloc_calls=0;

/* Begin editing the code here! */

void mymalloc_init()
{
    //initialize memory and end here
//	int *ptr = memory;
	for(int i = 0; i < MEMORY_CAPACITY_WORDS; i++)
	{
		memory[i] = 0;
	}
	memory[0] = sizeof(memory);
//	printf("sizeof = %d", sizeof(memory));
}

void print_memory() {
    //uncomment this to print contents of memory
    for (int i=0; i<MEMORY_CAPACITY_WORDS; i++) {
        printf("memory[%d]=%d\n",i,memory[i]);
    }
}

void *mymalloc(int bytes_requested)
{
    mymalloc_calls++;
    printf("mymalloc_call %d, bytes=%d\n",mymalloc_calls,bytes_requested);

	/* Enforce the blocks begin at multiples of 4 bytes */
	while(bytes_requested % 4 != 0)	// makes bytes_requested a multiple of 4
	{
		bytes_requested++;
	}
	bytes_requested += 4;	// add additional 4 to make room for header
	int *allocMem = memory;
	int blocks = bytes_requested / 4;

	/* Traverse the implicit list until you find the first fit */
	while(allocMem < memory + MEMORY_CAPACITY_WORDS)	// iterates through all free blocks dictated by headers in memory
	{
	/* If you found a block:
			 - update the header
			 - if necessary, split the block */
		if(*allocMem % 2 == 0 && (*allocMem / 4) >= blocks)	// if value is even(free memory) and is enough blocks
		{
//			int mem = *ptr;	// save free space
			if(allocMem + (*allocMem / 4) < memory + sizeof(memory))	// checks to see if splitting is ncessary
			{
				int *freeMem = allocMem + blocks;	// make 2nd ptr and place it at next free block
				*freeMem = *allocMem - (blocks * 4);	// update remeaining free memory and assign to next free block
				for(int *p = allocMem; p < freeMem; p++)
				{
					*p = mymalloc_calls;
				}
			}
			*allocMem = (blocks * 4) + 1;	// allocate requested space (+ 1 means memory is allocated)
//			printf("*allocMem before moving = %d\n", *allocMem);
			break;
		}
		else
		{
//			allocMem += (*allocMem-1) / 4 + 1;	// move to next free memory

	/* If there are no available blocks, print an error and return 0 */
			if(allocMem >= memory + MEMORY_CAPACITY_WORDS)
			{
				printf("No available blocks!\n");
				return 0;
			}
			allocMem += (*allocMem & 0xFE) / 4;	// move to next free block
//			printf("%d\n", *allocMem);
		}
	}

	/* Return the pointer to the header + 1 */
    return allocMem+1;
}

void myfree(int* p)
{
//	printf("%p %d\n", p, *p);
	p--;
//	printf("After: %p %d\n", p, *p);
	if(*p % 2 == 1)
	{
		(*p)--;	// deallocate
		int *f = p + (*p / 4);	// pointer for combining free blocks
		if(*f % 2 == 0)	// if block is free
		{
			//combine
			*p = *p + *f;
		}
//    free(p);
	}
}

/* End editing the code here */

void fill(int* a, int size, int val) {
    for (int i=0; i<size; i++) {
        *(a+i)=val;
    }
}

int main()
{
    mymalloc_init();
    print_memory();
    
    //make some random malloc calls
    int max=10;
    int *data[max];
    int N=3;//how many pointers are being used
    for (int i=0; i<N; i++) {
        int size = rand()%10+1;//random number between 1 and 10
        data[i] = (int*)mymalloc(size*sizeof(int));
        fill(data[i], size, mymalloc_calls);
    }

    //now make some random calls to malloc and free
    for (int i=0; i<10; i++) {
        //choose to malloc or free something with 50/50 probability each
        if (N<max && (double)rand()/RAND_MAX<.5) {
            int size = rand()%10+1;
            data[N] = (int*)mymalloc(size*sizeof(int));
            fill(data[N], size, mymalloc_calls);
            N++;
        }
        if (N>0 && (double)rand()/RAND_MAX<.5) {
            //choose a random pointer to free
            int index = rand()%N;
            printf("freeing index %d\n",index);
            myfree(data[index]);
            //swap last element in data, so first N are the valid pointers
            data[index]=data[N-1];
            N--;
        }
    }
    print_memory();
}
