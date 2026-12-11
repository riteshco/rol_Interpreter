#ifndef VALUE_H
#define VALUE_H

#include <string>

enum class ValueType {
    NIL,
    STRING,
    NUMBER,
    BOOL,
};

struct Value {
    ValueType type;
    union {
        bool boolean;
        double number;
        std::string* str;
    } as{};

    static Value nil() { return Value{.type = ValueType::NIL}; }

    static Value from_bool(bool b) {
        return Value{.type = ValueType::BOOL,
                     .as = {.boolean = b}};
    }

    static Value from_number(double num) {
        return Value{.type = ValueType::NUMBER,
                     .as = {.number = num}};
    }

    static Value from_string(std::string_view s) {
        return Value{.type = ValueType::STRING,
                     .as = {.str = new std::string(s)}};
    }

    bool is_nil()    const { return type == ValueType::NIL;    }
    bool is_bool()   const { return type == ValueType::BOOL;   }
    bool is_number() const { return type == ValueType::NUMBER; }
    bool is_string() const { return type == ValueType::STRING; }
};

#endif // VALUE_H
