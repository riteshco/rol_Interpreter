#include <cstdlib>
#include <string>
#include <iostream>

#include "lexer.h"

void Error(int line, std::string message) {
    std::cerr << message << std::endl;
    std::cerr << "on line: " << line << std::endl;
    exit(69);
}

void Lexer::scanTokens() {
    while(!isAtEnd()) {
        start = cur;
        scanToken();
    }

    tokens.push_back(Token(TOK_EOF, "", line));
}

void Lexer::string_literal() {
    while(peek() != '\"' && !isAtEnd()) {
        if(peek() == '\n') line;
        advance();
    }

    if(isAtEnd()) Error(line, "Unterminated string");

    advance(); // consume the ending "

    std::string value = src.substr(start+1, cur - start - 2);
    addToken(STRING, value);
}

void Lexer::scanToken() {
    char c = advance();
    switch(c) {
    case '(': addToken(OPAREN); break;
    case ')': addToken(CPAREN); break;
    case '{': addToken(OCURLY); break;
    case '}': addToken(CCURLY); break;
    case ',': addToken(COMMA); break;
    case '.': addToken(DOT); break;
    case '-': addToken(MINUS); break;
    case '+': addToken(PLUS); break;
    case ';': addToken(SEMICOLON); break;
    case '*': addToken(STAR); break;
    case '!': addToken(match('=') ? BANG_EQUAL : BANG); break;
    case '=': addToken(match('=') ? EQUAL_EQUAL : EQUAL); break;
    case '<': addToken(match('=') ? LESS_EQUAL : LESS); break;
    case '>': addToken(match('=') ? GREATER_EQUAL : GREATER); break;
    case '/':
        if(match('/')) {
            // its a comment, drop the whole remaining line
            while(peek() != '\n' && !isAtEnd()) advance();
        } else {
            addToken(SLASH);
        }
        break;
    case ' ':
    case '\r':
    case '\t':
        // ignoring the whitespaces
        break;
    case '\n':
        line++;
        break;
    case '\"':
        string_literal();
        break;
    default: Error(line, "Unexpected character");
    }

}
