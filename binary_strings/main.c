#include <stdio.h>
#include <stdlib.h>
#include "binary_string.h"

int main() {
    unsigned x = 347;
    char* str1 = unsigned_to_binary(x);
    printf("str1=%s\n",str1);
    printf("unsigned of str1=%u\n",binary_to_unsigned(str1));

    unsigned y = 9652;
    char* str2 = unsigned_to_binary(y);
    printf("str2=%s\n",str2);
    printf("unsigned of str2=%u\n",binary_to_unsigned(str2));
    
    char* str3 = add_binary(str1,str2);
    unsigned sum = binary_to_unsigned(str3);
    printf("sum is %s, %u\n",str3, sum);
    
    free(str1);
    free(str2);
    free(str3);
}

