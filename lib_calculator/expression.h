// Copyright 2026 xqzsed

#ifndef LIB_CALCULATE_EXPRESSION_H
#define LIB_CALCULATE_EXPRESSION_H

#include <string>
#include <utility>

#include "../lib_vector/vector.h"
#include "../lib_double_linked_list/double_linked_list.h"
#include "../lib_calculator/lexem.h"

using VarTable = TVector<std::pair<std::string, double>>;

class Expression {
    std::string _raw;
    DoubleList<Lexem> _lexems;
    DoubleList<Lexem> _rpn;
    VarTable _vars;

    void parse();
    void build_rpn();

public:
    explicit Expression(const std::string& raw);

    const std::string& raw() const noexcept { return _raw; }
    const DoubleList<Lexem>& lexems() const noexcept { return _lexems; }
    const DoubleList<Lexem>& rpn() const noexcept { return _rpn; }
    const VarTable& vars() const noexcept { return _vars; }

    void set_var(const std::string& name, double val);
    double get_var(const std::string& name) const;
    bool has_var(const std::string& name) const;
};

#endif  // LIB_CALCULATE_EXPRESSION_H