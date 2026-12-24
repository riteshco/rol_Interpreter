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

void Interpreter::interpret_expr(const Expr& expr) {
    Value value = eval_expr(expr);
    std::cout << stringify(value) << std::endl;
}

void Interpreter::interpret(std::vector<Stmt>& stmts) {
    for(auto& s: stmts) {
        eval_stmt(s);
    }
}

void Interpreter::eval_stmt(const Stmt& stmt) {
    switch (stmt.type) {
    case StmtType::PRINT: {
        Value val = eval_expr(*stmt.as.expr);
        std::cout << stringify(val) << std::endl;
        break;
    }
    case StmtType::EXPRESSION: {
        eval_expr(*stmt.as.expr);
        break;
    }
    case StmtType::VAR: {
        Value val = Value::nil();
        if (stmt.as.var.initializer != nullptr) {
            val = eval_expr(*stmt.as.var.initializer);
        }
        env->define(stmt.as.var.name.lexeme, val);
        break;
    }
    case StmtType::BLOCK: {
        Environment block_env{env};
        execute_block(*stmt.as.block.statements, &block_env);
        break;
    }
    case StmtType::IF: {
        Value val = eval_expr(*stmt.as.ifst.cond);
        if(is_truthy(val)) {
            eval_stmt(*stmt.as.ifst.thenBranch);
        } else if(stmt.as.ifst.elseBranch != nullptr) {
            eval_stmt(*stmt.as.ifst.elseBranch);
        }
        break;
    }
    case StmtType::WHILE: {
        while(is_truthy(eval_expr(*stmt.as.whilest.cond))) {
            eval_stmt(*stmt.as.whilest.body);
        }
        break;
    }
    default:
        std::runtime_error("Unknown statment type");
    }
}

void Interpreter::execute_block(const std::vector<Stmt>& stmts, Environment* block_env) {
    Environment* prev = env;
    env = block_env;
    for(auto& s: stmts) {
        eval_stmt(s);
    }
    env = prev;
}

Value Interpreter::eval_expr(const Expr& exp) {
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
        return eval_expr(*exp.as.grouping_expr);
    case ExprType::UNARY:
        return eval_unary(exp);
    case ExprType::BINARY:
        return eval_binary(exp);
    case ExprType::TERNARY:
        return eval_ternary(exp);
    case ExprType::VARIABLE:
        return env->get(exp.as.var_name);
    case ExprType::ASSIGN: {
        Value value = eval_expr(*exp.as.assign.val);
        env->assign(exp.as.assign.name, value);
        return value;
    }
    case ExprType::LOGICAL: {
        Value left_val = eval_expr(*exp.as.logical.left);
        if(exp.as.logical.op == LogicalOp::OR) {
            if(is_truthy(left_val)) return left_val;
        } else {
            if(!is_truthy(left_val)) return left_val;
        }

        return eval_expr(*exp.as.logical.right);
    }
    default:
        return Value::nil();
    }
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
    Value right = eval_expr(*exp.as.unary.inner_expr);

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
    Value left = eval_expr(*exp.as.binary.left_expr);
    Value right = eval_expr(*exp.as.binary.right_expr);

    switch (exp.as.binary.op) {
    case BinaryOp::ADD:
        if(left.is_number() && right.is_number()) {
            return Value::from_number(left.as.number + right.as.number);
        }
        if(left.is_string() && right.is_string()) {
            return Value::from_string(*left.as.str + *right.as.str);
        }
        if(left.is_string() && right.is_number()) {
            return Value::from_string(*left.as.str + std::to_string(right.as.number));
        }
        if(left.is_number() && right.is_string()) {
            return Value::from_string(std::to_string(left.as.number) + *right.as.str);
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
        if(right.as.number == 0) throw std::runtime_error("the denominator in division operation is zero!");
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
    Value cond = eval_expr(*exp.as.ternary.condition);

    if(is_truthy(cond)) {
        return eval_expr(*exp.as.ternary.then_branch);
    } else {
        return eval_expr(*exp.as.ternary.else_branch);
    }
}
