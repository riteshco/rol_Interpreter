#ifndef AST_H
#define AST_H

#include <vector>
#include <cassert>

#include "token.h"

enum class ExprType {
    BINARY, UNARY, NUMBER, STRING,
    BOOL, NIL, GROUPING, TERNARY, VARIABLE,
    ASSIGN, LOGICAL,
};

enum class UnaryOp {
    NEGATE, NOT,
};

UnaryOp to_unary_op(TokenType type);

enum class BinaryOp {
    ADD, SUB, MUL, DIV, REM, GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL, NOT_EQUAL, EQUAL, COMMA,
};

BinaryOp to_binary_op(TokenType type);

enum class LogicalOp {
    AND, OR,
};

LogicalOp to_logical_op(TokenType type);

struct Expr {
    ExprType type;

    union {
        double num_value;
        std::string_view str;
        bool boolean;
        Expr* grouping_expr;
        Token var_name;
        struct {
            UnaryOp op;
            Expr* inner_expr;
        } unary;
        struct {
            Expr* left_expr;
            BinaryOp op;
            Expr* right_expr;
        } binary;
        struct {
            Expr* condition;
            Expr* then_branch;
            Expr* else_branch;
        } ternary;
        struct{
            Token name;
            Expr* val;
        } assign;
        struct {
            Expr* left;
            LogicalOp op;
            Expr* right;
        } logical;
    } as{};
};

enum class StmtType {
    EXPRESSION, PRINT, VAR, BLOCK, IF, WHILE,
};

struct Stmt {
    StmtType type;

    union {
        Expr* expr;
        struct {
            Token name;
            Expr* initializer;
        } var;
        struct {
            std::vector<Stmt>* statements;
        } block;
        struct {
            Expr* cond;
            Stmt* thenBranch;
            Stmt* elseBranch;
        } ifst;
        struct {
            Expr* cond;
            Stmt* body;
        } whilest;
    } as{};
};

#endif //AST_H
