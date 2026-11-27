#ifndef TOKEN_H
#define TOKEN_H

#include <string>

enum TokenType {
    OPAREN, CPAREN, OCURLY, CCURLY,
    COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR,

    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,

    STRING, NUMBER, IDENTIFIER,

    AND, IF, ELSE, FALSE, FOR, FUN, NIL, OR,
    PRINT, RETURN, TRUE, VAR, WHILE,

    TOK_EOF,
};

class Token {
public:
    TokenType type;
    std::string lexeme;
    std::string literal;
    int line;

    Token(TokenType type, std::string lexeme, int line) : type(type), lexeme(lexeme), line(line) {
        literal = "";
    }

    Token(TokenType type, std::string lexeme, std::string literal, int line) : type(type), lexeme(lexeme), literal(literal), line(line) {}
};


#endif // TOKEN_H
