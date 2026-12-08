#pragma once

// Copyright 2026 Ryabov M

#define _USE_MATH_DEFINES
#include<string>
#include<utility>
#include<cmath>
#include"../List_lib/TList.h"
#include"../WIP_on_mass/TStack.h"
#include"../lib_TVector/Vector.h"

enum Type_lexem {
    var, user_const, oper, func, brecket, abs
};

double my_fact(size_t var);

double TSin(double var);
double TCos(double var);
double TTg(double var) { return TSin(var) / TCos(var); }
double TCtg(double var) { return TCos(var) /TSin(var); }
struct Lexem {
    std::string _name;
    Type_lexem _type;
    double _value;
    int _priority;
    double (* _function)(double);
    Lexem(std::string name, Type_lexem type,
        double value = DBL_MAX, int priority = -1,
        double(*function)(double) = nullptr):
        _name(name), _type(type), _value(value),
        _priority(priority), _function(function){}
};

class Expression {
    std::string _expr_str;
    List<Lexem> _expr;
    Vector < std::pair<char, double>> _user_consts;
    void parse();
    void construct_polish_rew();
 public:
     explicit Expression(std::string expr);
     double calculate()const;
     void user_const_input(char uconst, double val);
};
