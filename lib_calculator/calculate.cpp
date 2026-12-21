// Copyright 2026 xqzsed

#include "../lib_calculator/calculate.h"

#include <cmath>

#include "../lib_stack_on_list/stack_on_list.h"

double calculate(const Expression& expr) {
    const auto& rpn = expr.rpn();
    size_t cap = rpn.size() + 16;
    TStackOnList<double> st(cap);

    for (auto it = rpn.cbegin(); it != rpn.cend(); ++it) {
        const Lexem& lex = *it;

        if (lex.type == Constant) {
            st.push(lex.value);
        }
        else if (lex.type == Variable) {
            if (!expr.has_var(lex.name)) {
                throw EvalError("Variable '" + lex.name + "' is not set");
            }
            st.push(expr.get_var(lex.name));
        }
        else if (lex.type == UnOperator) {
            if (st.is_empty()) throw EvalError("Stack underflow on unary op");
            double a = st.pop();
            st.push(-a);
        }
        else if (lex.type == Function) {
            if (st.is_empty()) throw EvalError("Stack underflow on function");
            double a = st.pop();
            try {
                st.push(lex.function(a));
            }
            catch (const std::domain_error& e) {
                throw EvalError(std::string("Function '") +
                    lex.name + "': " + e.what());
            }
        }
        else if (lex.type == Operator) {
            if (st.size() < 2) throw EvalError("Stack underflow on operator");
            double b = st.pop();
            double a = st.pop();
            double r = 0.0;
            if (lex.name == "+") r = a + b;
            else if (lex.name == "-") r = a - b;
            else if (lex.name == "*") r = a * b;
            else if (lex.name == "/") {
                if (std::fabs(b) < 1e-15) throw EvalError("Division by zero");
                r = a / b;
            }
            else if (lex.name == "^") {
                r = std::pow(a, b);
            }
            else {
                throw EvalError("Unknown operator '" + lex.name + "'");
            }
            st.push(r);
        }
    }

    if (st.size() != 1) {
        throw EvalError("Invalid RPN: stack size != 1");
    }
    return st.pop();
}