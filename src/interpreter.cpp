#include "interpreter.h"

bool is_truthy(const Value& val) {
    if(val.is_nil()) return false;
    if(val.is_bool()) return val.as.boolean;
    return true;
}

void check_number_operands(const Value& left, const Value& right) {
    if(left.is_number() && right.is_number()) return;
    throw std::runtime_error("Both operands must be a number");
}

bool is_equal(const Value& a, const Value& b) {
    if(a.type != b.type) return false;

    switch (a.type) {
    case ValueType::NIL: return true;
    case ValueType::STRING: return *a.as.str == *b.as.str;
    case ValueType::NUMBER: return a.as.number == b.as.number;
    case ValueType::BOOL: return a.as.boolean == b.as.boolean;
    }
    return false;
}

std::string Interpreter::stringify(const Value& val) {
    switch (val.type) {
    case ValueType::NIL: return "nil";
    case ValueType::STRING: return *val.as.str;
    case ValueType::NUMBER: {
        std::string text = std::to_string(val.as.number);
        text.erase(text.find_last_not_of('0') + 1, std::string::npos);
        if(text.back() == '.') text.pop_back();
        return text;
    }
    case ValueType::BOOL:
        return val.as.boolean ? "true" : "false";
    }

    return "nil";
}

Value Interpreter::eval_unary(const Expr& exp) {
    Value right = evalexpr(*exp.as.unary.inner_expr);

    switch (exp.as.unary.op) {
    case UnaryOp::NOT:
        return Value::from_bool(!is_truthy(right));
    case UnaryOp::NEGATE:
        if(!right.is_number()) {
            throw std::runtime_error("Operand must be a number");
        }
        return Value::from_number(-right.as.number);
    }

    throw std::runtime_error("Unkwon unary operator");
}

Value Interpreter::eval_binary(const Expr& exp) {
    Value left = evalexpr(*exp.as.binary.left_expr);
    Value right = evalexpr(*exp.as.binary.right_expr);

    switch (exp.as.binary.op) {
    case BinaryOp::ADD:
        if(left.is_number() && right.is_number()) {
            return Value::from_number(left.as.number + right.as.number);
        }
        if(left.is_string() && right.is_string()) {
            return Value::from_string(*left.as.str + *right.as.str);
        }
        throw std::runtime_error("Operands must be both numbers or both strings");
    case BinaryOp::SUB:
        check_number_operands(left, right);
        return Value::from_number(left.as.number - right.as.number);
    case BinaryOp::MUL:
        check_number_operands(left, right);
        return Value::from_number(left.as.number * right.as.number);
    case BinaryOp::DIV:
        check_number_operands(left, right);
        return Value::from_number(left.as.number / right.as.number);
    case BinaryOp::REM:
        check_number_operands(left, right);
        return Value::from_number(std::fmod(left.as.number, right.as.number));
    case BinaryOp::GREATER:
        check_number_operands(left, right);
        return Value::from_bool(left.as.number > right.as.number);
    case BinaryOp::GREATER_EQUAL:
        check_number_operands(left, right);
        return Value::from_bool(left.as.number >= right.as.number);
    case BinaryOp::LESS:
        check_number_operands(left, right);
        return Value::from_bool(left.as.number < right.as.number);
    case BinaryOp::LESS_EQUAL:
        check_number_operands(left, right);
        return Value::from_bool(left.as.number <= right.as.number);
    case BinaryOp::NOT_EQUAL:
        return Value::from_bool(!is_equal(left, right));
    case BinaryOp::EQUAL:
        return Value::from_bool(is_equal(left, right));
    default:
        throw std::runtime_error("Unknown Binary operation");
    }
}


Value Interpreter::eval_ternary(const Expr& exp) {
    Value cond = evalexpr(*exp.as.ternary.condition);

    if(is_truthy(cond)) {
        return evalexpr(*exp.as.ternary.then_branch);
    } else {
        return evalexpr(*exp.as.ternary.else_branch);
    }
}
