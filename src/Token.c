#include <stdlib.h>
#include <stdio.h>
enum TokenType
{
    NUMBER,
    MULTIPLICATION,
    DIVISION,
    ADD,
    SUBTRACTION,
    NEW_LINE,
    INDENTIFICATOR
};

struct Token
{
    enum TokenType type;
    union tokenValue
    {
        char charToken;
        char* stringToken;
        int NumToken;
    } tokenValue;
};

void addToken(enum TokenType type, struct Token* token, char charToken, char* stringToken)
{
    token->type = type;
    switch (type)
    {
    case NUMBER:
        token->tokenValue.NumToken = atoi(stringToken);
        break;
    case INDENTIFICATOR:
        token->tokenValue.stringToken = stringToken;
        break;
    default:
        token->tokenValue.charToken = charToken;
        break;
    }
}