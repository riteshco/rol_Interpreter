#include <cstdlib>
#include <string>
#include <iostream>
#include <cctype>
#include <unordered_map>

#include "lexer.h"

void Error(int line, int col, std::string message) {
    std::cerr << message << std::endl;
    std::cerr << "on line: " << line << " and col: " << col << std::endl;
    exit(69);
}

void Lexer::addToken(TokenType type, std::string_view str) {
    std::string_view lexeme = std::string_view(src).substr(start, cur - start);
    Token token{type, lexeme, line};
    token.literal.str = str;
    tokens.push_back(token);
}

void Lexer::addToken(TokenType type) {
    std::string_view lexeme = std::string_view(src).substr(start, cur - start);
    tokens.push_back(Token{type, lexeme, line});
}

void Lexer::addToken(TokenType type, double num) {
    std::string_view lexeme = std::string_view(src).substr(start, cur - start);
    Token token {type, lexeme, line};
    token.literal.number = num;
    tokens.push_back(token);
}

void Lexer::scanTokens() {
    while(!isAtEnd()) {
        start = cur;
        scanToken();
    }

    tokens.push_back(Token(TokenType::TOK_EOF, "", line));
}

void Lexer::string_literal() {
    while(peek() != '\"' && !isAtEnd()) {
        if(peek() == '\n') {
            line++;
            line_start = cur + 1;
        }
        advance();
    }

    if(isAtEnd()) Error(line, cur - line_start, "Unterminated string");

    advance(); // consume the ending "

    std::string_view value = src.substr(start+1, cur - start - 2);
    addToken(TokenType::STRING, value);
}

void Lexer::number_literal() {
    while(std::isdigit(peek())) advance();

    if(peek() == '.' && std::isdigit(peekNext())) {
        advance();
        while(std::isdigit(peek())) advance();
    }

    std::string num_str{src.substr(start, cur - start)};
    double num = std::stod(num_str);
    addToken(TokenType::NUMBER, num);
}

void Lexer::identifier() {
    static const std::unordered_map<std::string_view, TokenType> keywords = {
        {"and", TokenType::AND},
        {"or", TokenType::OR},
        {"class", TokenType::CLASS},
        {"else", TokenType::ELSE},
        {"false", TokenType::FALSE},
        {"for", TokenType::FOR},
        {"fun", TokenType::FUN},
        {"if", TokenType::IF},
        {"nil", TokenType::NIL},
        {"print", TokenType::PRINT},
        {"return", TokenType::RETURN},
        {"super", TokenType::SUPER},
        {"this", TokenType::THIS},
        {"true", TokenType::TRUE},
        {"var", TokenType::VAR},
        {"while", TokenType::WHILE},
    };
    while(std::isalnum(peek())) advance();

    std::string_view text = std::string_view(src).substr(start, cur - start);
    auto it = keywords.find(text);
    TokenType type = TokenType::IDENTIFIER;
    if(it != keywords.end()) type = it->second;
    addToken(type);
}

void Lexer::block_comment() {
    int nestLevel = 1;

    while(nestLevel > 0 && !isAtEnd()) {
        if(peek() == '/' && peekNext() == '*') {
            advance();
            advance();
            nestLevel++;
        } else if(peek() == '*' && peekNext() == '/') {
            advance();
            advance();
            nestLevel--;
        } else {
            if(peek() == '\n') line++;
            advance();
        }
    }

    if(nestLevel > 0) {
        Error(line, cur - line_start, "Unterminated nested comment");
    }
}

void Lexer::scanToken() {
    char c = advance();
    switch(c) {
    case '(': addToken(TokenType::OPAREN); break;
    case ')': addToken(TokenType::CPAREN); break;
    case '{': addToken(TokenType::OCURLY); break;
    case '}': addToken(TokenType::CCURLY); break;
    case ',': addToken(TokenType::COMMA); break;
    case '.': addToken(TokenType::DOT); break;
    case '-': addToken(TokenType::MINUS); break;
    case '+': addToken(TokenType::PLUS); break;
    case ';': addToken(TokenType::SEMICOLON); break;
    case '*': addToken(TokenType::STAR); break;
    case '?': addToken(TokenType::QUESTION); break;
    case ':': addToken(TokenType::COLON); break;
    case '%': addToken(TokenType::PERCENT); break;
    case '!': addToken(match('=') ? TokenType::BANG_EQUAL : TokenType::BANG); break;
    case '=': addToken(match('=') ? TokenType::EQUAL_EQUAL : TokenType::EQUAL); break;
    case '<': addToken(match('=') ? TokenType::LESS_EQUAL : TokenType::LESS); break;
    case '>': addToken(match('=') ? TokenType::GREATER_EQUAL : TokenType::GREATER); break;
    case '/':
        if(match('/')) {
            // its a comment, drop the whole remaining line
            while(peek() != '\n' && !isAtEnd()) advance();
        } else if(match('*')) {
            block_comment();
        } else {
            addToken(TokenType::SLASH);
        }
        break;
    case ' ':
    case '\r':
    case '\t':
        // ignoring the whitespaces
        break;
    case '\n':
        line++;
        line_start = cur+1;
        break;
    case '\"':
        string_literal();
        break;
    default:
        if(std::isdigit(c)) {
            number_literal();
        } else if(std::isalpha(c)) {
            identifier();
        } else {
            Error(line, cur - line_start, "Unexpected character");
        }
    }

}
