#pragma once

// Copyright 2026 Ryabov M

#define _USE_MATH_DEFINES
#include<string>
#include<utility>
#include<cmath>
#include<stdexcept>
#include"../List_lib/TList.h"
#include"../WIP_on_mass/TStack.h"
#include"../lib_TVector/Vector.h"

enum Type_lexem {
    variable, constant, toperator, func, open_brecket, closed_brecket
    , unoperator
};

double my_fact(size_t var);

double TSin(double var);
double TCos(double var);
inline double TTan(double var) { return TSin(var) / TCos(var); }
inline double TCot(double var) { return TCos(var) /TSin(var); }

struct Lexem {
    std::string _name;
    Type_lexem _type;
    double _value;
    int _priority;
    double (* _function)(double);
    Lexem(std::string name = "error", Type_lexem type = unoperator,
        double value = DBL_MAX, int priority = -1,
        double(*function)(double) = nullptr):
        _name(name), _type(type), _value(value),
        _priority(priority), _function(function){}
};

class Expression {
    std::string _expr_str;
    List<Lexem> _expr;
    List<Lexem> _polish_record_re;
    Vector < std::pair<char, double>> _user_consts;

    void parse(const std::string& expression);

    void push_this_lexem(const std::string& exprssion,
        Type_lexem lex_t, size_t i);
    size_t i_of_next_lexem(Type_lexem t_lex,
        size_t cur_i, const std::string& expression)const noexcept;
    bool is_pair_valid(Type_lexem first,
        Type_lexem second)const noexcept;
    int how_long_constan(const std::string& expression,
        size_t i)const;
    bool is_trigonom_func(const std::string& expression,
        size_t num_in_str)const;
    Type_lexem what_lexem(const std::string& expression,
        size_t num_in_str)const;
    bool is_var_in_vec(char var)const noexcept;

    void construct_polish_rew();

 public:
     void variables_needed(Vector<char>& res)const noexcept;
     explicit Expression(const std::string& expr);
     double calculate()const;
     void user_const_input(char uconst, double val);
};
