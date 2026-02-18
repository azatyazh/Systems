#include <stdio.h>

void swap(int *x, int *y){
     int value = *x;
     *x = *y; //copy *y into *x
     *y = value;
}

//function to perform selection sort
void selection_sort(int arr[], int size){
     int i, g, min_index;

//outer loop moves through position in the array
     for(i = 0; i < size - 1; i++){
	min_index = i;

//inner loop finding the inde of the smallest
     for(g = i + 1; g < size; g++){
	if(arr[g] < arr[min_index]){
		min_index = g;
		}
	}
	if(min_index != i){
	 	swap(&arr[i], &arr[min_index]);
		}
	}
}

void print_array(int arr[], int v){
     for(int i = 0; i < v; i++){
	printf("%d", arr[i]);
	}
     printf("\n");
}

//helper function
void main() {
     int arr1[] = {10, 20, 30, 40, 50};
     int size1 = sizeof(arr1) / sizeof(arr1[0]);

     printf("Original: ");
     print_array(arr1, size1);

     selection_sort(arr1, size1);

     printf("Sorted: ");
     print_array(arr1, size1);

     return 0;
}

