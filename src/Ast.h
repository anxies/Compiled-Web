#ifndef AST_H
#define AST_H

enum NodeType
{
    Node_mult,
    Node_add,
    Node_prim
};

struct Ast
{
    enum NodeType nodeType;
    union
    {
        struct AstNodePrim *prim;
        struct AstNodeMult *mult;
        struct AstNodeAdd *add;
    } AstNode;
};

struct AstNodePrim
{
    int number;
    char symbol;
    char* string;
};

struct AstNodeMult
{
    struct Ast *left;
    struct Ast *right;
};

struct AstNodeAdd
{
    struct Ast *left;
    struct Ast *right;
};

#endif