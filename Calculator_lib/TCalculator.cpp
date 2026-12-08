// Copyright 2026 Ryabov M

#include"../Calculator_lib/TCalculator.h"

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
