#include "Lexer.h"
#include "Ast.h"
#include <stdio.h>

int Primitive();
int Factor();

int tokensSize = 0;
bool endExp = false;

void initParserData()
{
    tokensSize = tokenIndex;
    struct Ast exmp[tokenIndex];
}

int result = 7;

int iterator = 0;
void Expr()
{
    initParserData();
    int left, right, operator;
    left = Factor();
    if (endExp)
    {
        result = left;
        endExp = false;
        left = Factor();
    }
    while ((iterator) < tokensSize && (tokens[iterator].type == ADD || tokens[iterator].type == SUBTRACTION))
    {
        operator = iterator;
        iterator++;
        right = Factor();
        if (endExp)
        {
            result = left;
            endExp = false;
        }
        if (tokens[operator].type == ADD)
        {
            left += right;
        }
        if (tokens[operator].type == SUBTRACTION)
        {
            left -= right;
        }
    }
    result = left;

}

int Factor()
{
    int left, right, operator;

    left = Primitive();
    if (endExp)
        return 0;
    while ((iterator) < tokensSize && (tokens[iterator].type == MULTIPLICATION || tokens[iterator].type == DIVISION))
    {
        operator = iterator;
        iterator++;
        right = Primitive();
        if (endExp)
            return 0;
        if (tokens[operator].type == MULTIPLICATION)
        {
            left *= right;
        }
        if (tokens[operator].type == DIVISION)
        {
            left /= right;
        }
    }
    return left;
}

int Primitive()
{
    iterator++;
    if (tokens[iterator - 1].type == NEW_LINE)
    {
        endExp = true;
        return 0;
    }
    return tokens[iterator - 1].tokenValue.NumToken;
}