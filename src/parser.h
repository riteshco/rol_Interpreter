#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <variant>
#include "token.h"
#include "ast.h"

using ReplInput = std::variant<std::vector<Stmt>, Expr>;

class Parser {
public:
    std::vector<Token> tokens;
    int current = 0;

    Parser(std::vector<Token> tokens) : tokens(tokens) {}
    std::vector<Stmt> parse();
    ReplInput parse_repl();

private:
    Stmt declaration();

    Stmt varDeclaration();
    Stmt statement();

    Stmt printStmt();
    Stmt block();
    Stmt ifStmt();
    Stmt whileStmt();
    Stmt forStmt();
    Stmt expressionStmt();

    Expr expression();
    Expr assignment();
    Expr comparision();
    Expr logic_or();
    Expr logic_and();
    Expr equality();

    template<typename... Types>
    bool match(Types... types) {
        for(TokenType type: {types...}) {
            if(check(type)) {
                advance();
                return true;
            }
        }
        return false;
    }

    bool check(TokenType type) {
        if(isAtEnd()) return false;
        return peek().type == type;
    }

    Token advance() {
        if(!isAtEnd()) current++;
        return previous();
    }

    bool isAtEnd() { return peek().type == TokenType::TOK_EOF; }

    Token peek() { return tokens[current]; }

    Token previous() { return tokens[current-1]; }

    Expr term();
    Expr factor();
    Expr unary();
    Expr primary();
    Token consume(TokenType type, std::string msg);
    Expr comma();
    Expr ternary();
};

#endif //PARSER_H
