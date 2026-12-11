#include "parser.h"
#include <iostream>
#include <stdexcept>

void report_error(const Token& token, std::string msg) {
    if(token.type == TokenType::TOK_EOF) {
        std::cerr << "[line " << token.line << "] Error at end: " << msg << '\n';
    } else {
        std::cerr << "[line " << token.line << "] Error at '" << token.lexeme << ": " << msg << '\n';
    }
}

Expr Parser::parse() {
    return expression();
}

Expr Parser::expression() {
    return comma();
}

Expr Parser::comma() {
    Expr expr = ternary();

    while(match(TokenType::COMMA)) {
        Token op = previous();
        Expr right = ternary();

        expr = Expr {
            .type = ExprType::BINARY,
            .as = {
                .binary = {
                    .left_expr = new Expr(std::move(expr)),
                    .op = BinaryOp::COMMA,
                    .right_expr = new Expr(std::move(right))
                }
            }
        };
    }

    return expr;
}

Expr Parser::ternary() {
    Expr expr = equality();

    if(match(TokenType::QUESTION)) {
        Expr then_branch = expression();
        consume(TokenType::COLON, "Expect ':' after then branch in ternary expression");
        Expr else_branch = ternary();

        expr = Expr {
            .type = ExprType::TERNARY,
            .as = {
                .ternary = {
                    .condition = new Expr(std::move(expr)),
                    .then_branch = new Expr(std::move(then_branch)),
                    .else_branch = new Expr(std::move(else_branch))
                }
            }
        };
    }

    return expr;
}

Expr Parser::equality() {
    Expr expr = comparision();

    while(match(TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL)) {
        Token op = previous();
        Expr right = comparision();
        Expr ex{ExprType::BINARY};
        ex.as.binary.left_expr = new Expr(std::move(expr));
        ex.as.binary.op = to_binary_op(op.type);
        ex.as.binary.right_expr = new Expr(std::move(right));
        expr = ex;
    }

    return expr;
}


Expr Parser::comparision() {
    Expr expr = term();

    while(match(TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL)) {
        Token op = previous();
        Expr right = term();
        Expr ex{ExprType::BINARY};
        ex.as.binary.left_expr = new Expr(std::move(expr));
        ex.as.binary.op = to_binary_op(op.type);
        ex.as.binary.right_expr = new Expr(std::move(right));
        expr = ex;
    }

    return expr;
}


Expr Parser::term() {
    Expr expr = factor();

    while(match(TokenType::MINUS, TokenType::PLUS)) {
        Token op = previous();
        Expr right = factor();
        Expr ex{ExprType::BINARY};
        ex.as.binary.left_expr = new Expr(std::move(expr));
        ex.as.binary.op = to_binary_op(op.type);
        ex.as.binary.right_expr = new Expr(std::move(right));
        expr = ex;
    }

    return expr;
}

Expr Parser::factor() {
    Expr expr = unary();

    while(match(TokenType::SLASH, TokenType::STAR, TokenType::PERCENT)) {
        Token op = previous();
        Expr right = unary();
        Expr ex{ExprType::BINARY};
        ex.as.binary.left_expr = new Expr(std::move(expr));
        ex.as.binary.op = to_binary_op(op.type);
        ex.as.binary.right_expr = new Expr(std::move(right));
        expr = ex;
    }

    return expr;
}

Expr Parser::unary() {
    if(match(TokenType::BANG, TokenType::MINUS)) {
        Token op = previous();
        Expr inner = unary();
        Expr ex{ExprType::UNARY};
        ex.as.unary.op = to_unary_op(op.type);
        ex.as.unary.inner_expr = new Expr(std::move(inner));
        return ex;
    }

    return primary();
}

Expr Parser::primary() {
    if (match(TokenType::FALSE)) {
        Expr ex{ExprType::BOOL};
        ex.as.boolean = false;
        return ex;
    }
    if (match(TokenType::TRUE)) {
        Expr ex{ExprType::BOOL};
        ex.as.boolean = true;
        return ex;
    }
    if (match(TokenType::NIL)) {
        return Expr{ExprType::NIL};
    }

    if(match(TokenType::NUMBER)) {
        Expr ex{ExprType::NUMBER};
        ex.as.num_value = previous().literal.number;
        return ex;
    }

    if(match(TokenType::STRING)) {
        Expr ex{ExprType::STRING};
        ex.as.str = previous().literal.str;
        return ex;
    }

    if(match(TokenType::OPAREN)) {
        Expr expr = expression();
        consume(TokenType::CPAREN, "Expect ')' after expression");
        Expr ex{ExprType::GROUPING};
        ex.as.grouping_expr = new Expr(std::move(expr));
        return ex;
    }

    if(match(TokenType::COMMA)) {
        report_error(previous(), "Missing left-hand operand");
        ternary();
        return Expr{.type = ExprType::NIL};
    }

    if(match(TokenType::QUESTION)) {
        report_error(previous(), "Missing left-hand operand");
        expression();
        consume(TokenType::COLON, "Expect ':' after then branch of ternary expression");
        ternary();
        return Expr{.type = ExprType::NIL};
    }

    if(match(TokenType::BANG_EQUAL, TokenType::EQUAL_EQUAL)) {
        report_error(previous(), "Missing left-hand operand");
        comparision();
        return Expr{.type = ExprType::NIL};
    }

    if(match(TokenType::GREATER, TokenType::GREATER_EQUAL, TokenType::LESS, TokenType::LESS_EQUAL)) {
        report_error(previous(), "Missing left-hand operand");
        term();
        return Expr{.type = ExprType::NIL};
    }

    if(match(TokenType::MINUS, TokenType::PLUS)) {
        report_error(previous(), "Missing left-hand operand");
        factor();
        return Expr{.type = ExprType::NIL};
    }

    if(match(TokenType::SLASH, TokenType::STAR, TokenType::PERCENT)) {
        report_error(previous(), "Missing left-hand operand");
        factor();
        return Expr{.type = ExprType::NIL};
    }

    report_error(peek(), "Expect expression");
    return {};
}

Token Parser::consume(TokenType type, std::string msg) {
    if(check(type)) return advance();

    report_error(peek(), msg);
    throw std::runtime_error("Parse error");
}
