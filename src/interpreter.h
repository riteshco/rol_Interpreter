#ifndef INTERPRETER_H
#define INTERPRETER_H

#include <cmath>
#include <stdexcept>
#include <iostream>

#include "ast.h"
#include "value.h"

class Interpreter {
public:
    void interpret(const Expr& exp) {
        Value val = evalexpr(exp);
        std::cout << stringify(val) << std::endl;
    }

    Value evalexpr(const Expr& exp) {
        switch (exp.type) {
        case ExprType::NIL:
            return Value::nil();
        case ExprType::NUMBER:
            return Value::from_number(exp.as.num_value);
        case ExprType::STRING:
            return Value::from_string(exp.as.str);
        case ExprType::BOOL:
            return Value::from_bool(exp.as.boolean);
        case ExprType::GROUPING:
            return evalexpr(*exp.as.grouping_expr);
        case ExprType::UNARY:
            return eval_unary(exp);
        case ExprType::BINARY:
            return eval_binary(exp);
        case ExprType::TERNARY:
            return eval_ternary(exp);
        default:
            return Value::nil();
        }
    }
private:
    Value eval_unary(const Expr& exp);
    Value eval_binary(const Expr& exp);
    Value eval_ternary(const Expr& exp);

    std::string stringify(const Value& val);
};

#endif // INTERPRETER_H
