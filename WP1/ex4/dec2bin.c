#include <stdio.h>
#include <ctype.h>
#include <stdlib.h>

int main (int argc, char *argv []){
    if (argc == 1){
        return 2;
    }else{
        int i = 0;  //check to make sure the argument is a number
        while (argv[1][i] != '\0'){
            if (!isdigit(argv[1][i])){
                printf("Error: invalid decimal number");
                return 2;
            }
            i++;
        }
        unsigned long number = strtoul(argv[1], NULL, 10);
        int startbit;
        if(number <= 255){
            startbit=7;

        }else if(number <= 65535){
            startbit=15;

        }else{
            startbit=31;

        }
        for(int b = startbit; b>=0; b--){
            printf("%lu", (number >> b) & 1);
        }

    }
}