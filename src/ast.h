#ifndef AST_H
#define AST_H

enum class ExprType {
    BINARY,
    UNARY,
    NUMBER,
    STRING,
    BOOL,
};

enum class UnaryOp {
    NEGATE, NOT,
};

enum class BinaryOp {
    ADD, SUB, MUL, DIV, REM,
};

struct Expr {
    ExprType type;

    union {
        double num_value;
        std::string_view str;
        bool boolean;
        struct {
            UnaryOp op;
            Expr* inner_expr;
        } unary;
        struct {
            Expr* left_expr;
            BinaryOp op;
            Expr* right_expr;
        } binary;
    } as{};
};

#endif //AST_H
