#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "binary_string.h"

char* unsigned_to_binary(unsigned x){
    int size = 0;
    unsigned num = x;

    if(x == 0){
      char* str = (char *) malloc(2 * sizeof(char));
      str[0] = '0';
      str[1] = '\0';
      return str;
    }

    while(num > 0){
      num = num / 2;
      size++;
    }
    char* str = (char *) malloc (size+1 * sizeof(char));

    str[size] = '\0';
    //printf("size: %d\n", size);
    int power = size-1;
    for(int i = 0; i <= size-1; i++){
      //printf("power: %d\n", power);
      int count = pow(2, power);
      power--;
      if(x >= count){
        x = x - count;
        str[i] = '1';
        //printf("x = %d\n", x);
      }else{
        str[i] = '0';
      }
    }

    return str;
    //free(str);
}
unsigned binary_to_unsigned(char* str){
  int len = strlen(str);
  int sum = 0;
  // For an 8 bit binary number: 1100 1001
  // largest power of two is leftmost: 2^(len-1)
  // Option 1, go left to right
  for (int i = 0; i < len; i++){
    if (str[i] == '1')
    sum += pow(2, len - i - 1);
  }
  return sum;
}


char* add_binary(char* str1, char* str2)
{
  int length1 = strlen(str1);
  int length2 = strlen(str2);
  int max_length;

  if(length1 > length2)
{
  max_length = length1 + 1;//carry?
} else {
  max_length = length2 + 1;//carry?
}

if(max_length > 32){
   max_length = 32;
}//limit to 32

//we need to decide which is longer
  char* final = (char*) malloc (max_length + 1);//+1 null
  final[max_length] = '\0';//null terminating

//from right to left
  int a = length1 - 1;
  int b = length2 - 1;
  int c = max_length - 1;//where should I put the answer?

  int carry = 0;
//index for str1, str2, and final


//char* str = (char *) realloc(2 * sizeof(char));
//realoc to keep the original and change
//not sure if I should use it? Is there a way to do it with realloc?

  while(c >= 0)
{
  int bit1 = 0;
  int bit2 = 0;

  if(a >= 0){
//if index still valid convert character
  if(str1[a] == '1'){
    bit1 = 1;
  }else{
    bit1 = 0;
  }
}
  if(b >= 0){

  if(str2[b] == '1'){
    bit2 = 1;
  } else {
    bit2 = 0;
 }
}

int sum = bit1 + bit2 + carry;

if(sum == 0){
  final[c]='0';
  carry = 0;

} else if(sum == 1){
  final[c]='1';
  carry = 0;

} else if(sum == 2){
  final[c]='0';
  carry = 1;

} else {
  final[c] = '1';
  carry = 1;
}
  a--;
  b--;
  c--;
}

// if the first character is '0', remove it
if (final[0] == '0') {
    for (int i = 0; i < max_length; i++) {
        final[i] = final[i+1]; //shift left
     }
   final[max_length-1] = '\0';
}

return final;
}

/*
int main(){
  //char* s1 = unsigned_to_binary(13);
  printf("47 is %s\n", unsigned_to_binary(47));
  printf("257 is %s\n", unsigned_to_binary(257));
  printf("13 is %s\n", unsigned_to_binary(13));

  char s1[] = {'1','0','1','0','0','0','\0'};
  char s2[] = {'1','1','1','0','1','1','\0'};
  printf("string1: %s, string2: %s\n", s1, s2);
  printf("Added together: %s\n", add_binary(s1, s2));
}
*/
