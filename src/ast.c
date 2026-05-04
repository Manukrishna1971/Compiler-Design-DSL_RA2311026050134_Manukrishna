#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

struct {
    char name[50];
    int value;
} sym[100];

int symCount = 0;

int getValue(char *name) {
    for(int i = 0; i < symCount; i++) {
        if(strcmp(sym[i].name, name) == 0)
            return sym[i].value;
    }
    return 0;
}

void setValue(char *name, int val) {
    for(int i = 0; i < symCount; i++) {
        if(strcmp(sym[i].name, name) == 0) {
            sym[i].value = val;
            return;
        }
    }
    strcpy(sym[symCount].name, name);
    sym[symCount].value = val;
    symCount++;
}

ASTNode* createNumNode(int value) {
    ASTNode* node = malloc(sizeof(ASTNode));
    node->value = value;
    node->name[0] = '\0';
    node->left = node->right = NULL;
    return node;
}

ASTNode* createIdNode(char* name) {
    ASTNode* node = malloc(sizeof(ASTNode));
    strcpy(node->name, name);
    node->left = node->right = NULL;
    return node;
}

ASTNode* createOpNode(char* op, ASTNode* left, ASTNode* right) {
    ASTNode* node = malloc(sizeof(ASTNode));
    strcpy(node->op, op);
    node->left = left;
    node->right = right;
    return node;
}

int evaluate(ASTNode* node) {
    if(node->left == NULL && node->right == NULL) {
        if(strlen(node->name) > 0)
            return getValue(node->name);
        return node->value;
    }

    int l = evaluate(node->left);
    int r = evaluate(node->right);

    if(strcmp(node->op, "+") == 0) {
        printf("t = %d + %d\n", l, r);
        return l + r;
    }
    if(strcmp(node->op, "-") == 0) {
        printf("t = %d - %d\n", l, r);
        return l - r;
    }
    if(strcmp(node->op, "*") == 0) {
        printf("t = %d * %d\n", l, r);
        return l * r;
    }

    return 0;
}