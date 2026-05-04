#ifndef AST_H
#define AST_H

typedef struct ASTNode {
    char op[10];
    int value;
    char name[50];
    struct ASTNode *left, *right;
} ASTNode;

ASTNode* createNumNode(int value);
ASTNode* createIdNode(char* name);
ASTNode* createOpNode(char* op, ASTNode* left, ASTNode* right);

int evaluate(ASTNode* node);
void setValue(char* name, int val);

#endif