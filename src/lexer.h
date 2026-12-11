#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <string_view>
#include <vector>

#include "token.h"

class Lexer {
public:
    std::string_view src;
    int cur;
    int line;
    int line_start;
    int start;
    std::vector<Token> tokens;

    Lexer(std::string_view src) : src(src) {
        cur = 0;
        line = 0;
        line_start = cur;
    }

    bool isAtEnd() {
        return cur >= src.size();
    }

    void scanTokens();
    void scanToken();

    char advance() {
        cur++;
        return src[cur-1];
    }

    char peek() {
        if(isAtEnd()) return '\0';
        return src[cur];
    }

    char peekNext() {
        if(cur + 1 >= src.size()) return '\0';
        return src[cur+1];
    }

    void addToken(TokenType type, std::string_view str);
    void addToken(TokenType type);
    void addToken(TokenType type, double number);

    bool match(char expected) {
        if(isAtEnd()) return false;
        if(peek() != expected) return false;
        cur++;
        return true;
    }

    void string_literal();
    void number_literal();
    void identifier();
    void block_comment();
};


#endif //LEXER_H
