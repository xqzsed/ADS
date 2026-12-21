// Copyright 2026 xqzsed

#include "../lib_calculator/expression.h"

#include <cctype>
#include <cstdlib>
#include <string>

#include "../lib_stack_on_list/stack_on_list.h"

namespace {

    bool is_func_name(const std::string& s) {
        return s == "sin" || s == "cos" || s == "tg" ||
            s == "ctg" || s == "ln" || s == "exp" || s == "abs";
    }

    double (*func_ptr(const std::string& s))(double) {
        if (s == "sin") return my_sin;
        if (s == "cos") return my_cos;
        if (s == "tg")  return my_tg;
        if (s == "ctg") return my_ctg;
        if (s == "ln")  return my_ln;
        if (s == "exp") return my_exp;
        if (s == "abs") return my_abs;
        return nullptr;
    }

}  // namespace

Expression::Expression(const std::string& raw) : _raw(raw) {
    parse();
    build_rpn();
}

void Expression::set_var(const std::string& name, double val) {
    for (auto it = _vars.begin(); it != _vars.end(); ++it) {
        if (it->first == name) {
            it->second = val;
            return;
        }
    }
    _vars.push_back(std::make_pair(name, val));
}

double Expression::get_var(const std::string& name) const {
    for (auto it = _vars.cbegin(); it != _vars.cend(); ++it) {
        if (it->first == name) return it->second;
    }
    throw EvalError("Variable '" + name + "' is not set");
}

bool Expression::has_var(const std::string& name) const {
    for (auto it = _vars.cbegin(); it != _vars.cend(); ++it) {
        if (it->first == name) return true;
    }
    return false;
}

void Expression::parse() {
    const std::string& expr = _raw;
    size_t i = 0;
    const size_t n = expr.size();

    while (i < n) {
        char c = expr[i];

        if (std::isspace(static_cast<unsigned char>(c))) {
            ++i;
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(c)) || c == '.') {
            size_t start = i;
            bool has_dot = false;
            bool has_digit = false;
            while (i < n &&
                (std::isdigit(static_cast<unsigned char>(expr[i])) ||
                    expr[i] == '.')) {
                if (expr[i] == '.') {
                    if (has_dot) {
                        throw ParseError(expr, i, "two dots in number");
                    }
                    has_dot = true;
                }
                else {
                    has_digit = true;
                }
                ++i;
            }
            if (!has_digit) {
                throw ParseError(expr, start, "invalid number");
            }
            double val = std::strtod(
                expr.substr(start, i - start).c_str(), nullptr);
            _lexems.push_back(Lexem("", Constant, val, -1, nullptr, start));
            continue;
        }

        if (std::isalpha(static_cast<unsigned char>(c))) {
            size_t start = i;
            while (i < n &&
                (std::isalnum(static_cast<unsigned char>(expr[i])) ||
                    expr[i] == '_')) {
                ++i;
            }
            std::string name = expr.substr(start, i - start);
            if (is_func_name(name)) {
                _lexems.push_back(
                    Lexem(name, Function, DBL_MAX, 5,
                        func_ptr(name), start));
            }
            else {
                _lexems.push_back(
                    Lexem(name, Variable, DBL_MAX, -1, nullptr, start));
            }
            continue;
        }

        switch (c) {
        case '(':
            _lexems.push_back(
                Lexem("(", OpenBracket, DBL_MAX, -1, nullptr, i));
            ++i;
            break;
        case ')':
            _lexems.push_back(
                Lexem(")", ClosedBracket, DBL_MAX, -1, nullptr, i));
            ++i;
            break;
        case '+':
        case '-':
        case '*':
        case '/':
        case '^': {
            bool unary = (c == '-') && [&]() {
                if (_lexems.is_empty()) return true;
                const Lexem& last = _lexems.tail()->data;
                return last.type == Operator ||
                    last.type == UnOperator ||
                    last.type == OpenBracket ||
                    last.type == Function;
                }();
            int prio = (c == '+' || c == '-') ? 1 :
                (c == '*' || c == '/') ? 2 : 3;
            if (unary) {
                _lexems.push_back(
                    Lexem("-", UnOperator, DBL_MAX, 4, nullptr, i));
            }
            else {
                _lexems.push_back(
                    Lexem(std::string(1, c), Operator,
                        DBL_MAX, prio, nullptr, i));
            }
            ++i;
            break;
        }
        default:
            throw ParseError(expr, i,
                std::string("invalid character '") + c + "'");
        }
    }

    if (_lexems.is_empty()) {
        throw ParseError(expr, 0, "empty expression");
    }
}

void Expression::build_rpn() {
    const std::string& expr = _raw;
    size_t cap = _lexems.size() * 2 + 16;
    TStackOnList<Lexem> ops(cap);

    bool expect_operand = true;

    for (auto it = _lexems.cbegin(); it != _lexems.cend(); ++it) {
        const Lexem& lex = *it;

        if (lex.type == Constant || lex.type == Variable) {
            if (!expect_operand) {
                throw ParseError(expr, lex.pos,
                    "two operands in a row");
            }
            _rpn.push_back(lex);
            expect_operand = false;
        }
        else if (lex.type == Function) {
            if (!expect_operand) {
                throw ParseError(expr, lex.pos,
                    "function without opening bracket");
            }
            ops.push(lex);
        }
        else if (lex.type == OpenBracket) {
            if (!expect_operand) {
                throw ParseError(expr, lex.pos,
                    "bracket after operand");
            }
            ops.push(lex);
        }
        else if (lex.type == ClosedBracket) {
            if (expect_operand) {
                throw ParseError(expr, lex.pos,
                    "empty or invalid brackets");
            }
            bool found = false;
            while (!ops.is_empty()) {
                Lexem top = ops.top();
                if (top.type == OpenBracket) {
                    ops.pop();
                    found = true;
                    break;
                }
                _rpn.push_back(top);
                ops.pop();
            }
            if (!found) {
                throw ParseError(expr, lex.pos,
                    "unmatched closing bracket");
            }
            if (!ops.is_empty() && ops.top().type == Function) {
                _rpn.push_back(ops.top());
                ops.pop();
            }
        }
        else if (lex.type == UnOperator) {
            if (!expect_operand) {
                throw ParseError(expr, lex.pos,
                    "unary operator after operand");
            }
            ops.push(lex);
        }
        else if (lex.type == Operator) {
            if (expect_operand) {
                throw ParseError(expr, lex.pos,
                    "operator without left operand");
            }
            while (!ops.is_empty()) {
                const Lexem& top = ops.top();
                if (top.type == OpenBracket) break;
                bool right_assoc = (lex.name == "^");
                bool pop = (top.type == Operator ||
                    top.type == UnOperator) &&
                    (top.priority > lex.priority ||
                        (!right_assoc &&
                            top.priority == lex.priority));
                if (!pop) break;
                _rpn.push_back(top);
                ops.pop();
            }
            ops.push(lex);
            expect_operand = true;
        }
    }

    if (expect_operand) {
        throw ParseError(expr, expr.size(),
            "expression ends with operator");
    }

    while (!ops.is_empty()) {
        Lexem top = ops.top();
        ops.pop();
        if (top.type == OpenBracket) {
            throw ParseError(expr, top.pos,
                "unmatched opening bracket");
        }
        _rpn.push_back(top);
    }
}
