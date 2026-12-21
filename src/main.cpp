#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>

#include "lexer.h"
#include "ast.h"
#include "parser.h"
#include "interpreter.h"

void run_interactive_shell() {
    std::string line = "";
    Interpreter interpreter;
    for(;;) {
        std::cout << "> ";
        getline(std::cin, line);
        if(line == "") break;
        if(line == "exit" || line == "quit") break;

        Lexer lexer(line);
        lexer.scanTokens();

        Parser parser(lexer.tokens);
        ReplInput result = parser.parse_repl();

        if(std::holds_alternative<Expr>(result)) {
            interpreter.interpret_expr(std::get<Expr>(result));
        } else {
            auto stmts = std::get<std::vector<Stmt>>(result);
            interpreter.interpret(stmts);
        }

    }
}

void print_expr(Expr* expr) {
    std::cout << "( ";
    switch(expr->type) {
    case ExprType::BINARY: {
        print_expr(expr->as.binary.left_expr);
        BinaryOp bop = expr->as.binary.op;
        switch(bop) {
        case BinaryOp::ADD:
            std::cout << " + ";
            break;
        case BinaryOp::SUB:
            std::cout << " - ";
            break;
        case BinaryOp::MUL:
            std::cout << " * ";
            break;
        case BinaryOp::DIV:
            std::cout << " / ";
            break;
        case BinaryOp::REM:
            std::cout << " % ";
            break;
        case BinaryOp::GREATER:
            std::cout << " > ";
            break;
        case BinaryOp::GREATER_EQUAL:
            std::cout << " >= ";
            break;
        case BinaryOp::LESS:
            std::cout << " < ";
            break;
        case BinaryOp::LESS_EQUAL:
            std::cout << " <= ";
            break;
        case BinaryOp::NOT_EQUAL:
            std::cout << " != ";
            break;
        case BinaryOp::EQUAL:
            std::cout << " == ";
            break;
        case BinaryOp::COMMA:
            std::cout << ", ";
            break;
        }
        print_expr(expr->as.binary.right_expr);
        break;
    }
    case ExprType::UNARY: {
        UnaryOp uop = expr->as.unary.op;
        if(uop == UnaryOp::NEGATE) {
            std::cout << "-";
        } else if(uop == UnaryOp::NOT) {
            std::cout << "!";
        }
        print_expr(expr->as.unary.inner_expr);
        break;
    }
    case ExprType::NUMBER:
        std::cout << expr->as.num_value;
        break;
    case ExprType::STRING:
        std::cout << expr->as.str;
        break;
    case ExprType::BOOL:
        std::cout << std::boolalpha;
        std::cout << expr->as.boolean;
        break;
    case ExprType::GROUPING:
        print_expr(expr->as.grouping_expr);
        break;
    }
    std::cout << " )";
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
        // std::cout << lexer->src << std::endl;

        lexer->scanTokens();
        Parser* parser = new Parser(lexer->tokens);
        // for(auto toks : parser->tokens) {
        //     std::cout << toks.lexeme << std::endl;
        // }
        std::vector<Stmt> stmts = parser->parse();
        // std::cout << expression.as.ternary.then_branch->as.num_value << std::endl;
        Interpreter* interpreter = new Interpreter();
        interpreter->interpret(stmts);
        // Expr in{ExprType::NUMBER};
        // in.as.num_value = 56.42;

        // Expr st{ExprType::STRING};
        // st.as.str = "Ritesh";

        // Expr bin{ExprType::BINARY};
        // bin.as.binary.left_expr = &in;
        // bin.as.binary.op = BinaryOp::ADD;
        // bin.as.binary.right_expr = &st;

        // print_expr(&expression);
        // std::cout << std::endl;
    } else {
        run_interactive_shell();
    }
    return 0;
}
