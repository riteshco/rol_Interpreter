#ifndef AST_H
#define AST_H

#include "token.h"
#include <cassert>

enum class ExprType {
    BINARY,
    UNARY,
    NUMBER,
    STRING,
    BOOL,
    NIL,
    GROUPING,
    TERNARY,
};

enum class UnaryOp {
    NEGATE, NOT,
};

UnaryOp to_unary_op(TokenType type);

enum class BinaryOp {
    ADD, SUB, MUL, DIV, REM, GREATER, GREATER_EQUAL, LESS, LESS_EQUAL, NOT_EQUAL, EQUAL, COMMA,
};

BinaryOp to_binary_op(TokenType type);

struct Expr {
    ExprType type;

    union {
        double num_value;
        std::string_view str;
        bool boolean;
        Expr* grouping_expr;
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
    } as{};
};

#endif //AST_H
