#ifndef TOKEN_H
#define TOKEN_H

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

void addToken(enum TokenType type, struct Token* token, char charToken, char* stringToken);

#endif
