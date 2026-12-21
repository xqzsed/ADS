// Copyright 2026 xqzsed

#ifndef LIB_CALCULATE_LEXEM_H
#define LIB_CALCULATE_LEXEM_H

#include <cfloat>
#include <cstddef>
#include <exception>
#include <string>

enum TypeLexem {
    Constant,
    Variable,
    OpenBracket,
    ClosedBracket,
    Function,
    Operator,
    UnOperator
};

struct Lexem {
    std::string name;
    TypeLexem type;
    double value;
    int priority;
    double (*function)(double);
    size_t pos;

    Lexem(std::string _name, TypeLexem _type,
        double _value = DBL_MAX, int _priority = -1,
        double(*_function)(double) = nullptr,
        size_t _pos = 0)
        : name(std::move(_name)),
        type(_type),
        value(_value),
        priority(_priority),
        function(_function),
        pos(_pos) {
    }
};

class ParseError : public std::exception {
    std::string _what;

public:
    ParseError(const std::string& expr, size_t pos,
        const std::string& msg);
    const char* what() const noexcept override;
};

class EvalError : public std::exception {
    std::string _what;

public:
    explicit EvalError(const std::string& msg);
    const char* what() const noexcept override;
};

double my_sin(double x);
double my_cos(double x);
double my_tg(double x);
double my_ctg(double x);
double my_ln(double x);
double my_exp(double x);
double my_abs(double x);

#endif  // LIB_CALCULATE_LEXEM_H
