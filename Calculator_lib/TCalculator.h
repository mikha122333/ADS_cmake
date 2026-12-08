#pragma once

// Copyright 2026 Ryabov M

#include<string>
#include<utility>
#include"../List_lib/TList.h"
#include"../WIP_on_mass/TStack.h"
#include"../lib_TVector/Vector.h"

enum Type_lexem {
    var, user_const, oper, func, brecket, abs
};

struct Lexem {
    std::string _name;
    Type_lexem _type;
    double _value;
    int _priority;
    double (* _function)(double);
    Lexem(std::string name, Type_lexem type,
        double _value = DBL_MAX, int priority = -1,
        double(*function)(double) = nullptr);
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
