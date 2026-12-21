// Copyright 2026 xqzsed

#include "../lib_calculator/lexem.h"

#include <cmath>
#include <stdexcept>

namespace {

    constexpr double kPi = 3.14159265358979323846;
    constexpr double kLn2 = 0.69314718055994530942;
    constexpr double kEps = 1e-15;
    constexpr int kMaxIter = 10000;

    double reduce_angle(double x) {
        x = std::fmod(x, 2.0 * kPi);
        if (x > kPi) x -= 2.0 * kPi;
        if (x < -kPi) x += 2.0 * kPi;
        return x;
    }

}  // namespace

ParseError::ParseError(const std::string& expr, size_t pos,
    const std::string& msg) {
    std::string caret(pos, ' ');
    caret += '^';
    _what = "Input expression: " + expr + "\n" +
        caret + "\n" +
        "Error in function 'Parser::parse()' at " +
        std::to_string(pos) + " symbol: " + msg;
}

const char* ParseError::what() const noexcept {
    return _what.c_str();
}

EvalError::EvalError(const std::string& msg) : _what(msg) {}

const char* EvalError::what() const noexcept {
    return _what.c_str();
}

double my_sin(double x) {
    x = reduce_angle(x);
    double term = x;
    double sum = x;
    for (int n = 1; n < kMaxIter; ++n) {
        term *= -x * x / ((2.0 * n) * (2.0 * n + 1.0));
        sum += term;
        if (std::fabs(term) < kEps) break;
    }
    return sum;
}

double my_cos(double x) {
    x = reduce_angle(x);
    double term = 1.0;
    double sum = 1.0;
    for (int n = 1; n < kMaxIter; ++n) {
        term *= -x * x / ((2.0 * n - 1.0) * (2.0 * n));
        sum += term;
        if (std::fabs(term) < kEps) break;
    }
    return sum;
}

double my_tg(double x) {
    double c = my_cos(x);
    if (std::fabs(c) < kEps) {
        throw std::domain_error("tg: cos(x) = 0");
    }
    return my_sin(x) / c;
}

double my_ctg(double x) {
    double s = my_sin(x);
    if (std::fabs(s) < kEps) {
        throw std::domain_error("ctg: sin(x) = 0");
    }
    return my_cos(x) / s;
}

double my_ln(double x) {
    if (x <= 0.0) {
        throw std::domain_error("ln: x <= 0");
    }
    int k = 0;
    double m = x;
    while (m >= 2.0) { m /= 2.0; ++k; }
    while (m < 0.5) { m *= 2.0; --k; }
    double y = (m - 1.0) / (m + 1.0);
    double y2 = y * y;
    double term = y;
    double sum = y;
    for (int n = 1; n < kMaxIter; ++n) {
        term *= y2;
        double add = term / (2.0 * n + 1.0);
        sum += add;
        if (std::fabs(add) < kEps) break;
    }
    return 2.0 * sum + k * kLn2;
}

double my_exp(double x) {
    int k = static_cast<int>(std::llround(x / kLn2));
    double r = x - k * kLn2;
    double term = 1.0;
    double sum = 1.0;
    for (int n = 1; n < kMaxIter; ++n) {
        term *= r / n;
        sum += term;
        if (std::fabs(term) < kEps) break;
    }
    return sum * std::pow(2.0, k);
}

double my_abs(double x) {
    return x < 0.0 ? -x : x;
}
