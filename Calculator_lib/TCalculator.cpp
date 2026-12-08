// Copyright 2026 Ryabov M

#include"../Calculator_lib/TCalculator.h"
#include<string>

double my_fact(size_t var) {
    double res = 1;
    for (size_t i = 2; i <= var; i++) {
        res *= i;
    }
    return res;
}

double TSin(double var) {
    double res = 0;
    double tmp;
    var = std::remainder(var , 2 * M_PI);
    for (int n = 0; n < 18; n++) {
        tmp = (std::pow(var, 2 * n + 1)) / (my_fact(2 * n + 1));
        if (n % 2 != 0)
            tmp *= -1;
        res += tmp;
    }
    return res;
}

double TCos(double var) {
    double res = 0;
    double tmp;
    var = std::remainder(var, 2 * M_PI);
    for (int n = 0; n < 17; n++) {
        tmp = (std::pow(var, 2 * n)) / (my_fact(2 * n));
        if (n % 2 != 0)
            tmp *= -1;
        res += tmp;
    }
    return res;
}
void Expression::push_this_lexem(const std::string& expression,
    Type_lexem lex_t, size_t i) {
    std::string name;
    switch (lex_t) {
    case variable:
        name = expression.substr(i, 1);
        _expr.push_back(Lexem(name, lex_t)); break;
    case constant:
        name = expression.substr(i, how_long_constan(expression, i));
        _expr.push_back(Lexem(name, lex_t, std::stod(name))); break;
    case toperator: {
        name = expression.substr(i, 1);
        size_t prior = 0;
        if (expression[i] == '-' || expression[i] == '+')
            prior = 1;
        if (expression[i] == '*' || expression[i] == '/')
            prior = 2;
        if (expression[i] == '^')
            prior = 4;
        _expr.push_back(Lexem(name, lex_t, 0, prior)); break;
    }
    case func: {
        name = expression.substr(i, 3);
        double (*fun)(double) = nullptr;
        if (name[0] == 'S') fun = TSin;
        if (name[0] == 'T') fun = TTan;
        if (name[2] == 's') fun = TCos;
        if (name[2] == 't') fun = TCot;
        _expr.push_back(Lexem(name, lex_t, 0, 5, fun)); break;
    }
    case open_brecket:
        name = "(";
        _expr.push_back(Lexem(name, lex_t)); break;
    case closed_brecket:
        name = ")";
        _expr.push_back(Lexem(name, lex_t)); break;
    case unoperator:
        name = "-";
        _expr.push_back(Lexem(name, lex_t, 0, 3)); break;
    }
}
size_t Expression::i_of_next_lexem(Type_lexem t_lex,
    size_t cur_i, const std::string& expression)const noexcept {
    size_t i = cur_i;
    switch (t_lex) {
    case func: i += 3; break;
    case constant: i += how_long_constan(expression, cur_i); break;
    default:i++;
    }
    return i;
}

bool Expression::is_pair_valid(Type_lexem first, Type_lexem second)
const noexcept {
    bool res = 0;
    switch (first) {
    case variable: if (second == toperator || second == closed_brecket) {
        res = 1;
    } break;
    case constant: if (second == toperator || second == closed_brecket) {
        res = 1;
    } break;
    case toperator: if (second != toperator && second != closed_brecket &&
        second != unoperator) {
        res = 1;
    } break;
    case func: if (second == open_brecket) {
        res = 1;
    } break;
    case open_brecket: if (second != toperator && second != closed_brecket) {
        res = 1;
    } break;
    case closed_brecket: if (second == toperator || second == closed_brecket) {
        res = 1;
    } break;
    case unoperator:if (second != toperator && second != closed_brecket &&
        second != unoperator) {
        res = 1;
    } break;
    }
    return res;
}

int Expression::how_long_constan(const std::string& expression, size_t i)
const {
    int res = 0;
    size_t i2 = i;
    bool have_point = 0;
    if (i >= expression.size() || !isdigit(expression[i2]))
        return -1;
    for (; i2 < expression.size(); i2++) {
        if (isdigit(expression[i2])) {
            res++;
        } else if (expression[i2] == '.') {
            if (have_point) {
                return -1;
            } else {
                res++;
                have_point = 1;
            }
        }
        else break;
    }
    return res;
}

bool Expression::is_trigonom_func(const std::string& expression,
    size_t num_in_str)const {
    bool res = 0;
    switch (expression[num_in_str]) {
    case 'S': if ((num_in_str + 2) < expression.size()
        && expression[num_in_str + 1] == 'i' &&
        expression[num_in_str + 2] == 'n') {
        res = true;
    }
            break;
    case 'C':if ((num_in_str + 2) < expression.size()&&
        expression[num_in_str + 1] == 'o') {
        if (expression[num_in_str + 2] == 's') {
            res = true;
        } else if (expression[num_in_str + 2] == 't') {
            res = true;
        }
    }
            break;
    case 'T': if ((num_in_str + 2) < expression.size() &&
        expression[num_in_str + 1] == 'a' &&
        expression[num_in_str + 2] == 'n') {
        res = true;
    }
        break;
    }
    return res;
}

Type_lexem Expression::what_lexem(const std::string& expression,
    size_t num_in_str)const {
    if (num_in_str >= expression.size())
        throw std::logic_error("what_lexem is out of range");
    Type_lexem res;
    switch (expression[num_in_str]) {
    case '-':res = toperator; break;
    case '+':res = toperator; break;
    case '/':res = toperator; break;
    case '*':res = toperator; break;
    case '^':res = toperator; break;
    case'(':res = open_brecket; break;
    case ')':res = closed_brecket; break;
    default:
        if (is_trigonom_func(expression, num_in_str)) res = func;
        else if (how_long_constan(expression, num_in_str) != -1)
            res = constant;
        else if (std::isalpha(expression[num_in_str]) &&
            std::islower(expression[num_in_str]))
        res = variable;
        else throw std::logic_error("unknown thing");
        break;
    }
    return res;
}

bool Expression::is_var_in_vec(char var)const noexcept {
    for (size_t i = 0; i < _user_consts.size(); i++) {
        if (var == _user_consts[i].first)
            return true;
    }
    return false;
}

void Expression::parse(const std::string& expression) {
    while (!_expr.is_empty())
        _expr.pop_front();
    while (!_user_consts.is_empty())
        _user_consts.pop_front();
    if (expression.empty())
        throw std::logic_error("empty exp");
    Type_lexem prev, cur;
    size_t i = 0;
    try {
        if (expression[0] == '-')
            cur = unoperator;
        else
            cur = what_lexem(expression, i);
    } catch (const std::logic_error& e) {
        throw std::logic_error("wrong input in start");
    }
    if (cur == closed_brecket || cur == toperator)
        throw std::logic_error("wrong input in start");
    push_this_lexem(expression, cur, i);
    if (cur == variable)
        _user_consts.push_back({ expression[i], 0 });
    i = i_of_next_lexem(cur, i, expression);
    int breckets_counter = cur == open_brecket;
    while (i < expression.size() && breckets_counter >= 0) {
        prev = cur;
        try {
            if (expression[i] == '-' && prev == open_brecket)
                cur = unoperator;
            else
                cur = what_lexem(expression, i);
        }
        catch (const std::logic_error& e) {
            throw std::logic_error("wrong input in "
                +std::to_string(i)+" letter");
        }
        if (!is_pair_valid(prev, cur))
            throw std::logic_error(
                "unvalid pair of argument or/and operations in "
                + std::to_string(i) + " letter");
        push_this_lexem(expression, cur, i);
        if (cur == open_brecket)
            breckets_counter++;
        if (cur == closed_brecket)
            breckets_counter--;
        if (cur == variable && !is_var_in_vec(expression[i]))
            _user_consts.push_back({expression[i], 0});

        i = i_of_next_lexem(cur, i, expression);
    }
    if (breckets_counter != 0)
        throw std::logic_error("wrong amount of breckets");
    if (cur != variable && cur != constant && cur != closed_brecket)
        throw std::logic_error("no good ending for this expression");
    _expr_str = expression;
}

void Expression::construct_polish_rew() {
    while (!_polish_record_re.is_empty())
        _polish_record_re.pop_front();
    Stack<Lexem> tmp(static_cast<size_t>(_expr.size()));
    while (!_expr.is_empty()) {
        Lexem tmp2 = _expr.pop_front();
        if (tmp2._type == variable || tmp2._type == constant)
            _polish_record_re.push_back(tmp2);
        if (tmp2._type == func || tmp2._type == open_brecket)
            tmp.push(tmp2);
        if (tmp2._type == closed_brecket) {
            tmp2 = tmp.pop();
            while (tmp2._type != open_brecket) {
                _polish_record_re.push_back(tmp2);
                tmp2 = tmp.pop();
            }
            if (!tmp.is_empty() && tmp.top()._type == func)
                _polish_record_re.push_back(tmp.pop());
        }
        if (tmp2._type == toperator || tmp2._type == unoperator) {
            while (!tmp.is_empty() && (tmp.top()._type == toperator ||
                tmp.top()._type == unoperator) &&
                tmp.top()._priority > tmp2._priority) {
                _polish_record_re.push_back(tmp.pop());
            }
            while (!tmp.is_empty() && (tmp.top()._type == toperator ||
                tmp.top()._type == unoperator) &&
                tmp.top()._priority == tmp2._priority &&
                (tmp2._name == "+" || tmp2._name == "-")) {
                _polish_record_re.push_back(tmp.pop());
            }
            tmp.push(tmp2);
        }
    }
    while (!tmp.is_empty()) {
        _polish_record_re.push_back(tmp.pop());
    }
}

Expression::Expression(const std::string& expr) {
    parse(expr);
    construct_polish_rew();
}

void Expression::user_const_input(char uconst, double val) {
    for (size_t i = 0; i < _user_consts.size(); i++) {
        if (uconst == _user_consts[i].first) {
            _user_consts[i].second = val;
            return;
        }
    }
    throw std::logic_error(std::string("there is no such variable as ")
        + uconst);
}

double Expression::calculate()const {
    auto it = _polish_record_re.begin();
    Stack<double> res(_polish_record_re.size());
    while (it != _polish_record_re.end()) {
        if ((*it)._type == constant)
            res.push((*it)._value);
        if ((*it)._type == variable) {
            for (int i = 0; i < _user_consts.size(); i++) {
                if (_user_consts[i].first == (*it)._name[0]) {
                    res.push(_user_consts[i].second);
                    break;
                }
            }
        }
        if ((*it)._type == func) {
            res.push((*it)._function(res.pop()));
        }
        if ((*it)._type == unoperator) {
            res.push(-res.pop());
        }
        if ((*it)._type == toperator) {
            double s = res.pop(), f = res.pop(), l_res;
            switch ((*it)._name[0]) {
            case '-':l_res = f - s; break;
            case '+':l_res = f + s; break;
            case '*':l_res = f * s; break;
            case '/':
                if (s == 0)
                    throw std::logic_error("tried devide by zero");
                l_res = f / s; break;
            case '^':l_res = std::pow(f, s); break;
            }
            res.push(l_res);
        }
        it++;
    }
    return res.pop();
}

void Expression::variables_needed(Vector<char>& res)const noexcept {
    for (int i = 0; i < _user_consts.size(); i++) {
        res.push_back(_user_consts[i].first);
    }
}
