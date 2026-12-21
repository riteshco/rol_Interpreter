#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <cmath>
#include <stdexcept>
#include <iostream>
#include <vector>

#include "ast.h"
#include "value.h"
#include "environment.h"

class Interpreter {
public:
    Interpreter() : env(&globals) {}

    void interpret(std::vector<Stmt>& stmts);
    void interpret_expr(const Expr& expr);

private:
    Environment globals;
    Environment* env;

    void eval_stmt(const Stmt& stmt);
    void execute_block(const std::vector<Stmt>& stmts, Environment* block_env);

    Value eval_expr(const Expr& exp);
    Value eval_unary(const Expr& exp);
    Value eval_binary(const Expr& exp);
    Value eval_ternary(const Expr& exp);

    std::string stringify(const Value& val);
};

#endif // INTERPRETER_H
