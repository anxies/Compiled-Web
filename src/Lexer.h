#ifndef LEXER_H
#define LEXER_H
#include "Token.h"
#include "Lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
void initScanData(FILE *source);
void scanTokens();

extern struct Token* tokens;
extern int tokenIndex;
#endif