#include "ast.h"


BinaryOp to_binary_op(TokenType type) {
    switch (type) {
    case TokenType::BANG_EQUAL:    return BinaryOp::NOT_EQUAL;
    case TokenType::EQUAL_EQUAL:   return BinaryOp::EQUAL;
    case TokenType::GREATER:       return BinaryOp::GREATER;
    case TokenType::GREATER_EQUAL: return BinaryOp::GREATER_EQUAL;
    case TokenType::LESS:          return BinaryOp::LESS;
    case TokenType::LESS_EQUAL:    return BinaryOp::LESS_EQUAL;
    case TokenType::PLUS:          return BinaryOp::ADD;
    case TokenType::MINUS:         return BinaryOp::SUB;
    case TokenType::STAR:          return BinaryOp::MUL;
    case TokenType::SLASH:         return BinaryOp::DIV;
    case TokenType::PERCENT:       return BinaryOp::REM;
    default:
        assert(false && "Unreachable binary operator token");
    }
}

UnaryOp to_unary_op(TokenType type) {
    switch (type) {
    case TokenType::BANG: return UnaryOp::NOT;
    case TokenType::MINUS: return UnaryOp::NEGATE;
    default:
        assert(false && "Unreachable unary operator token");
    }
}


LogicalOp to_logical_op(TokenType type) {
    switch (type) {
    case TokenType::AND: return LogicalOp::AND;
    case TokenType::OR: return LogicalOp::OR;
    default:
        assert(false && "Unreachable logical operator token");
    }
}
