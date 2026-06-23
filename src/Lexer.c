#include "Token.h"
#include "Lexer.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

static void getFileSize(FILE *source);
static bool isDigit(char c);
static bool isWord(char c);
static int peek();
static void addNumberToken(char c);
static void addWordToken(char c);
static int advance();
void initScanData(FILE *source);
static void scanToken(char c);
void scanTokens();

static FILE *formattedSource = NULL;
struct Token *tokens = NULL;
static long fileSize = 0;
int tokenIndex = 0;

void initScanData(FILE *source)
{
    formattedSource = source;
    getFileSize(formattedSource);
    tokens = malloc(fileSize * sizeof(struct Token));
}

static void getFileSize(FILE *source)
{
    fseek(source, 0, SEEK_END);
    fileSize = ftell(source);
    fseek(source, 0, SEEK_SET);
}

static bool isDigit(char c)
{
    if (c >= '0' && c <= '9')
    {
        return true;
    }
    return false;
}

static bool isWord(char c)
{
    if ((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))
    {
        return true;
    }
    return false;
}
static int peek()
{
    fpos_t pos;
    char c;
    if (fgetpos(formattedSource, &pos) == -1)
    {
        perror("Cannot get current position for peek");
        return -1;
    }
    c = fgetc(formattedSource);
    fsetpos(formattedSource, &pos);
    return c;
}

static void addNumberToken(char c)
{
    char buf[10];
    int count = 0;
    buf[count] = c;
    while (isDigit(peek()))
    {
        count++;
        buf[count] = advance();
    }
    buf[count + 1] = '\0';
    addToken(NUMBER, &tokens[tokenIndex], 'N', buf);
}

static void addWordToken(char c)
{
    char buf[250];
    int count = 0;
    buf[count] = c;
    while (isWord(peek()))
    {
        count++;
        buf[count] = advance();
    }
    buf[count + 1] = '\0';
    char *ptr = malloc(strlen(buf) + 1);
    strncpy(ptr, buf, strlen(buf));
    addToken(INDENTIFICATOR, &tokens[tokenIndex], 'A', ptr);
}

static int advance()
{
    char c;
    c = fgetc(formattedSource);
    fileSize--;
    return c;
}

void scanTokens()
{
    char c;
    while (fileSize > 0)
    {
        c = advance();
        scanToken(c);
    }

    fclose(formattedSource);

    for (int i = 0; i < tokenIndex; i++)
    {
        if (tokens[i].type == NUMBER)
            printf("type:%d token: %d\n", tokens[i].type, tokens[i].tokenValue.NumToken);
        else if (tokens[i].type == INDENTIFICATOR)
        {
            printf("type:%d token: %s\n", tokens[i].type, tokens[i].tokenValue.stringToken);
        }
        else
        {
            printf("type:%d token: %c\n", tokens[i].type, tokens[i].tokenValue.charToken);
        }
    }
}

static void scanToken(char c)
{
    if (fileSize == 0)
        puts("The source file is either empty or there is no bytes in there");

    if (c != EOF)
    {
        switch (c)
        {
        case '*':
            addToken(MULTIPLICATION, &tokens[tokenIndex], c, NULL);
            break;
        case '/':
            addToken(DIVISION, &tokens[tokenIndex], c, NULL);
            break;
        case '+':
            addToken(ADD, &tokens[tokenIndex], c, NULL);
            break;
        case '-':
            addToken(SUBTRACTION, &tokens[tokenIndex], c, NULL);
            break;
        case '\n':
            addToken(NEW_LINE, &tokens[tokenIndex], c, NULL);
            break;
        default:
            if (isDigit(c))
                addNumberToken(c);
            if (isWord(c))
                addWordToken(c);
            break;
        }
        tokenIndex++;
    }
}