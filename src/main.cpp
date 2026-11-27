#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include "lexer.h"

void run_interactive_shell() {
    std::string line = "";
    for(;;) {
        std::cout << "> ";
        getline(std::cin, line);
        if(line == "") break;
        if(line == "exit" || line == "quit") break;
        std::cout << line << std::endl;
    }
}

int main(int argc, char* argv[]) {
    if(argc > 2) {
        std::cout << "Usage: lox [script]" << std::endl;
    } else if(argc == 2) {
        std::string sourceFile = argv[1];
        std::ifstream file{sourceFile};

        std::ostringstream buffer;
        buffer << file.rdbuf();
        std::string source = buffer.str();

        Lexer *lexer = new Lexer(source);
        std::cout << lexer->src << std::endl;

        lexer->scanTokens();
        for(auto toks : lexer->tokens) {
            std::cout << toks.lexeme << std::endl;
        }
    } else {
        run_interactive_shell();
    }
    return 0;
}
