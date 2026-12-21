#ifndef ENVIRONMENT_H
#define ENVIRONMENT_H

#include <string>
#include <string_view>
#include <unordered_map>
#include <stdexcept>

#include "value.h"
#include "token.h"

class Environment {
public:
    Environment* enclosing;

    Environment(): enclosing(nullptr) {}

    Environment(Environment* enclosing): enclosing(enclosing) {}

    void define(std::string_view name, const Value& val) {
        values[std::string(name)] = val;
    }

    Value get(const Token& name) {
        auto it = values.find(std::string(name.lexeme));
        if(it != values.end()) {
            return it->second;
        }

        if(enclosing != nullptr) return enclosing->get(name);

        throw std::runtime_error(
            "[line " + std::to_string(name.line) + "] Undefined variable '" + std::string(name.lexeme) + "'.");
    }

    void assign(const Token& name, const Value& val) {
        auto it = values.find(std::string(name.lexeme));
        if(it != values.end()) {
            it->second = val;
            return;
        }

        if(enclosing != nullptr) {
            enclosing->assign(name, val);
            return;
        }

        throw std::runtime_error("[line " + std::to_string(name.line) + "] Undefined variable '" + std::string(name.lexeme) + "'.");
    }
private:
    std::unordered_map<std::string, Value> values;
};

#endif // ENVIRONMENT_H
