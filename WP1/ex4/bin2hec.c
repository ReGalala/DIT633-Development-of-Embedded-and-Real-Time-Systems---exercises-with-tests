#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(){
    char input[65];
    if(fgets(input, sizeof(input), stdin) == NULL){
        return 2;
    }
    size_t length = strlen(input);
    if(length > 0 && input[length-1] == '\n'){
        input[length-1] = '\0';
    }
    for(int i = 0; i < length; i++){
        if(input[i] != '0' && input[i] != '1'){
            printf("Error: invalid binary number");
            return 2;
        }
    }
    unsigned long value = strtoul(input, NULL, 2);
    int hex_digits = (length + 3)/4;
    printf("%0*lX",hex_digits, value); //0= pad with 0 instead of space
                                    // * means the minimum width is the value in hex_digits
    return 0;
}