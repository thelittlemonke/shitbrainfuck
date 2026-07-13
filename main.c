#include "stdio.h"
#include "stdlib.h"
#include "string.h"

#define DATA_LENGTH 30000

void skip_until_rbracket(char** ptr){
    int bracket_count = 0;
    while(**ptr != '\0'){
        if(**ptr == '['){
            bracket_count++;
        }
        else if(**ptr == ']'){
            bracket_count--;
            if(bracket_count <= 0){
                return;
            }
        }
        *ptr = *ptr + 1;
    }
}

void skip_until_lbracket(char** ptr){
    int bracket_count = 0;
    while(**ptr != '\0'){
        if(**ptr == ']'){
            bracket_count++;
        }
        else if(**ptr == '['){
            bracket_count--;
            if(bracket_count <= 0){
                return;
            }
        }
        *ptr = *ptr - 1;
    }
}

int main(int argc, char* argv[]){
    if(argc < 2){
        printf("no file has been provided.\n");
        return -0xFF;
    }
    
    FILE* pf = fopen(argv[1], "r");
    char* ptr = malloc(65536 * sizeof(char));
    fread(ptr, sizeof(ptr), 65536, pf);
    char* initial_location = ptr;

    unsigned int pos = 0u;
    __uint8_t data[DATA_LENGTH];
    for(unsigned int i=0; i < DATA_LENGTH; i++){
        data[i] = 0;
    }

    while(*ptr != '\0'){
        char chr = *ptr;
        if(chr == '+'){
            data[pos]++;
        }
        else if(chr == '-'){
            data[pos]--;
        }
        else if(chr == '>'){
            pos++;
        }
        else if(chr == '<'){
            pos--;
        }
        else if(chr == ','){
            data[pos] = getchar();
        }
        else if(chr == '.'){
            putchar(data[pos]);
        }
        else if(chr == '['){
            if(data[pos] == 0){
                ptr++;
                skip_until_rbracket(&ptr);
            }
        }
        else if(chr == ']'){
            if(data[pos] != 0){
                ptr--;
                skip_until_lbracket(&ptr);
            }
        }

        // debug mode
        // if(1){
        //     printf("DATA: ");
        //     for(unsigned int i=0; i < DATA_LENGTH; i++){
        //         if(data[i] == 0){
        //             continue;
        //         }
        //         printf("%d[%d] ", data[i], i);
        //     }
        //     printf(" : %c[%d] ->(%d)", chr, (void*) ptr - (void*) initial_location, pos);
        //     char dbg = getchar();
        // }
        
        ptr++;
    }
    fclose(pf);
}