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
    void define(std::string_view name, const Value& val) {
        values[name] = val;
    }

    Value get(const Token& name) {
        auto it = values.find(name.lexeme);
        if(it != values.end()) {
            return it->second;
        }

        throw std::runtime_error(
            "[line " + std::to_string(name.line) + "] Undefined variable '"
            + std::string(name.lexeme) + "'.");
    }
private:
    std::unordered_map<std::string_view, Value> values;
};

#endif // ENVIRONMENT_H
