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

ReplInput Parser::parse_repl() {
    if (check(TokenType::VAR) || check(TokenType::PRINT) || check(TokenType::OCURLY)) {
        return parse();
    }

    int save_current = current;

    try {
    Expr exp = expression();
    if(isAtEnd()) return exp;
    } catch (std::runtime_error&) {}

    current = save_current;
    return parse();
}

std::vector<Stmt> Parser::parse() {
    std::vector<Stmt> stmts;
    while(!isAtEnd()) {
        stmts.push_back(declaration());
    }
    return stmts;
}

Stmt Parser::declaration() {
    if(match(TokenType::VAR)) return varDeclaration();
    return statement();
}

Stmt Parser::varDeclaration() {
    Token name = consume(TokenType::IDENTIFIER, "Expect variable name.");

    Expr* initializer = nullptr;
    if(match(TokenType::EQUAL)) {
        initializer = new Expr(std::move(expression()));
    }

    consume(TokenType::SEMICOLON, "Expected ';' at the end of the variable declaration");
    return Stmt {
        .type = StmtType::VAR,
        .as = {
            .var = {
                .name = name,
                .initializer = initializer,
            }
        }
    };
}

Stmt Parser::statement() {
    if(match(TokenType::PRINT)) return printStmt();
    if(match(TokenType::OCURLY)) return block();
    if(match(TokenType::IF)) return ifStmt();
    if(match(TokenType::WHILE)) return whileStmt();
    if(match(TokenType::FOR)) return forStmt();
    return expressionStmt();
}

Stmt Parser::printStmt() {
    Expr value = expression();
    consume(TokenType::SEMICOLON, "Expected ';' at the end of the print statement");
    return Stmt {
        .type = StmtType::PRINT,
        .as = {
            .expr = new Expr(std::move(value))
        }
    };
}

Stmt Parser::block() {
    auto* statements = new std::vector<Stmt>();

    while(!check(TokenType::CCURLY) && !isAtEnd()) {
        statements->push_back(declaration());
    }

    consume(TokenType::CCURLY, "Expected '}' at the end of a block");
    return Stmt {
        .type = StmtType::BLOCK,
        .as = {
            .block = {
                .statements = statements,
            },
        },
    };
}

Stmt Parser::ifStmt() {
    consume(TokenType::OPAREN, "Expected '(' after if in if statement");
    Expr expr = expression();
    consume(TokenType::CPAREN, "Expected ')' after the condition in if statement");

    Stmt thenBranch = statement();
    Stmt* elseBranch = nullptr;
    if(match(TokenType::ELSE)) {
        elseBranch = new Stmt(std::move(statement()));
    }

    return Stmt{
        .type = StmtType::IF,
        .as = {
            .ifst = {
                .cond = new Expr(std::move(expr)),
                .thenBranch = new Stmt(std::move(thenBranch)),
                .elseBranch = elseBranch,
            },
        },
    };
}

Stmt Parser::whileStmt() {
    consume(TokenType::OPAREN, "Expected '(' after while in while statement");
    Expr exp = expression();
    consume(TokenType::CPAREN, "Expected ')' after condition in while statement");

    Stmt body = statement();

    return Stmt{
        .type = StmtType::WHILE,
        .as = {
            .whilest = {
                .cond = new Expr(std::move(exp)),
                .body = new Stmt(std::move(body)),
            },
        },
    };
}

Stmt Parser::forStmt() {
    consume(TokenType::OPAREN, "Expected '(' after for in for statement");
    Stmt* initializer;
    if(match(TokenType::SEMICOLON)) {
        initializer = nullptr;
    } else if(match(TokenType::VAR)) {
        initializer = new Stmt(std::move(varDeclaration()));
    } else {
        initializer = new Stmt(std::move(expressionStmt()));
    }

    Expr* condition = nullptr;
    if(!check(TokenType::SEMICOLON)) {
        condition = new Expr(std::move(expression()));
    }
    consume(TokenType::SEMICOLON, "Expect ';' after for loop condition");

    Expr* increment = nullptr;
    if(!check(TokenType::SEMICOLON)) {
        increment = new Expr(std::move(expression()));
    }
    consume(TokenType::CPAREN, "Expected ')' after condition in for statement");

    Stmt body = statement();

    if(increment != nullptr) {
        auto* stmts = new std::vector<Stmt>();
        stmts->push_back(std::move(body));
        stmts->push_back(Stmt{
                .type = StmtType::EXPRESSION,
                .as = {
                    .expr = increment,
                },
            });
        body = Stmt {
            .type = StmtType::BLOCK,
            .as = {
                .block = {
                    .statements = stmts,
                },
            },
        };
    }

    if(condition == nullptr) {
        condition = new Expr{
            .type = ExprType::BOOL,
            .as = {
                .boolean = true,
            },
        };
    }

    body =  Stmt{
        .type = StmtType::WHILE,
        .as = {
            .whilest = {
                .cond = condition,
                .body = new Stmt(std::move(body)),
            },
        },
    };

    if(initializer != nullptr) {
        auto* stmts = new std::vector<Stmt>();
        stmts->push_back(std::move(*initializer));
        delete initializer;
        stmts->push_back(std::move(body));

        body = Stmt{
            .type = StmtType::BLOCK,
            .as = {
                .block = {
                    .statements = stmts,
                },
            },
        };
    }

    return body;
}

Stmt Parser::expressionStmt() {
    Expr expr = expression();
    consume(TokenType::SEMICOLON, "Expected ';' at the end of the expression statement");

    return Stmt{
        .type = StmtType::EXPRESSION,
        .as = {
            .expr = new Expr(std::move(expr))
        }
    };
}

Expr Parser::expression() {
    return comma();
}

Expr Parser::assignment() {
    Expr expr = ternary();

    if(match(TokenType::EQUAL)) {
        Token equals = previous();
        Expr value = assignment();

        if(expr.type == ExprType::VARIABLE) {
            return Expr {
                .type = ExprType::ASSIGN,
                .as = {
                    .assign = {
                        .name = expr.as.var_name,
                        .val = new Expr(std::move(value)),
                    },
                },
            };
        }
        report_error(equals, "Invalid assignment target.");
    }

    return expr;
}

Expr Parser::comma() {
    Expr expr = assignment();

    while(match(TokenType::COMMA)) {
        Token op = previous();
        Expr right = assignment();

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
    Expr expr = logic_or();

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

Expr Parser::logic_or() {
    Expr expr = logic_and();

    while(match(TokenType::OR)) {
        Token op = previous();
        Expr right = logic_and();
        expr = Expr{
            .type = ExprType::LOGICAL,
            .as = {
                .logical = {
                    .left = new Expr(std::move(expr)),
                    .op = to_logical_op(op.type),
                    .right = new Expr(std::move(right)),
                },
            },
        };
    }

    return expr;
}

Expr Parser::logic_and() {
    Expr expr = equality();

    while(match(TokenType::AND)) {
        Token op = previous();
        Expr right = equality();
        expr = Expr{
            .type = ExprType::LOGICAL,
            .as = {
                .logical = {
                    .left = new Expr(std::move(expr)),
                    .op = to_logical_op(op.type),
                    .right = new Expr(std::move(right)),
                },
            },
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

    if(match(TokenType::IDENTIFIER)) {
        return Expr {
            .type = ExprType::VARIABLE,
            .as = {
                .var_name = previous(),
            }
        };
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
