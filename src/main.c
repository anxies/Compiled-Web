#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include "Token.h"
#include "Lexer.h"
#include "Parser.h"

void removeSpaces(char* line){
    char* write = line;

    while (*line != '\0')
    {
        if(!isspace(*line)){
            *write = *line;
            write++;
        }
        line++;
    }
    *write++ = '\n';
    *write = '\0';
}

FILE* createFormattedFile(FILE* source){
    char line[1024];
    FILE* formatted = fopen("formatted.txt", "w");
    if(formatted == NULL){
        puts("Error with opening formatted file");
    }
    freopen("formatted.txt", "r+", formatted);
    while (fgets(line, sizeof(line), source) != NULL)
    {
        removeSpaces(line);
        fwrite(line, sizeof(char), strlen(line), formatted);
    }
    return formatted;
}

int main(int charc, char** charv)
{
    FILE* source = fopen(charv[1], "r");
    if(source == NULL){
        puts("Error with open source file");
        return -1;
    }
    FILE* formatted = createFormattedFile(source);
    initScanData(formatted);
    scanTokens();
    Expr();
    printf("results: %d \n", result);
    printf("results: %d \n", result);
    fclose(source);
    return 0;
}