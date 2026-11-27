#ifndef LEXER_H
#define LEXER_H

#include <string>
#include <vector>

#include "token.h"

class Lexer {
public:
    std::string src;
    int cur;
    int line;
    //int line_start;
    int start;
    std::vector<Token> tokens;

    Lexer(std::string src) : src(src) {
        cur = 0;
        line = 0;
    //  line_start = cur;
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

    void addToken(TokenType type, std::string literal) {
        std::string lexeme = src.substr(start, cur - start);
        tokens.push_back(Token(type, lexeme, literal, line));
    }

    void addToken(TokenType type) {
        addToken(type, "");
    }

    bool match(char expected) {
        if(isAtEnd()) return false;
        if(peek() != expected) return false;
        cur++;
        return true;
    }

    void string_literal();
};


#endif //LEXER_H
