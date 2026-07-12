#include "stdio.h"
#include "string.h"

#define DATA_LENGTH 255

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
    //char* ptr = "++++++++[>++++[>++>+++>+++>+<<<<-]>+>+>->>+[<]<-]>>.>---.+++++++..+++.>>.<-.<.+++.------.--------.>>+.>++.";
    char* ptr = "++++++++++[>+++++++>++++++++++>+++>+<<<<-]>++.>+.+++++++..+++.>++.<<+++++++++++++++.>.+++.------.--------.>+.>.";
    __uint8_t pos = 0u;
    __uint8_t data[DATA_LENGTH];
    for(__u_int i=0; i < DATA_LENGTH; i++){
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
            if(data[pos] == 0){ //jump after ]
                ptr++;
                skip_until_rbracket(&ptr);
            }
        }
        else if(chr == ']'){
            if(data[pos] != 0){ //jump after [
                ptr++;
                skip_until_lbracket(&ptr);
            }
        }
        ptr++;
    }
}