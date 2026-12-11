main: src/main.cpp src/lexer.cpp
	g++ -o rol src/main.cpp src/lexer.cpp src/parser.cpp src/ast.cpp src/interpreter.cpp
