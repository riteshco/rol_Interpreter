#ifndef TOKEN_H
#define TOKEN_H

#include <string>
#include <string_view>

enum class TokenType {
    OPAREN, CPAREN, OCURLY, CCURLY,
    COMMA, DOT, MINUS, PLUS, SEMICOLON, SLASH, STAR, PERCENT,
    QUESTION, COLON,

    BANG, BANG_EQUAL,
    EQUAL, EQUAL_EQUAL,
    GREATER, GREATER_EQUAL,
    LESS, LESS_EQUAL,

    STRING, NUMBER, IDENTIFIER,

    AND, IF, ELSE, FALSE, FOR, FUN, NIL, OR,
    PRINT, RETURN, TRUE, VAR, WHILE, CLASS, SUPER, THIS,

    TOK_EOF,
};

struct Token {
    TokenType type;
    std::string_view lexeme;
    int line;
    union Literal {
        double number;
        std::string_view str;
        bool boolean;
    } literal{};
};


#endif // TOKEN_H
