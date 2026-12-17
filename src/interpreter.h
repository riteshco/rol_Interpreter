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
    void interpret(std::vector<Stmt>& stmts);

private:
    Environment env;

    void eval_stmt(const Stmt& stmt);

    Value eval_expr(const Expr& exp);
    Value eval_unary(const Expr& exp);
    Value eval_binary(const Expr& exp);
    Value eval_ternary(const Expr& exp);

    std::string stringify(const Value& val);
};

#endif // INTERPRETER_H
