#include "task3.h"
#include <cctype>
#include <string>

// Структура для хранения коэффициентов одной стороны уравнения
struct Expression {
    int xCoeff = 0;    // Коэффициент при x
    int constant = 0;  // Свободный член
};

// Разбор одной стороны уравнения (левой или правой)
Expression ParseSide(const std::string& side) {
    Expression expr;
    int i = 0;
    int n = side.length();
    int sign = 1;  // Текущий знак (+1 или -1)
    
    while (i < n) {
        // Определяем знак
        if (side[i] == '+') {
            sign = 1;
            i++;
        } else if (side[i] == '-') {
            sign = -1;
            i++;
        }
        
        if (i >= n) break;
        
        // Если встретили x без коэффициента
        if (side[i] == 'x') {
            expr.xCoeff += sign;
            i++;
        }
        // Если встретили число
        else if (std::isdigit(side[i])) {
            int num = 0;
            while (i < n && std::isdigit(side[i])) {
                num = num * 10 + (side[i] - '0');
                i++;
            }
            // Проверяем, это коэффициент при x или свободный член
            if (i < n && side[i] == 'x') {
                expr.xCoeff += sign * num;
                i++;
            } else {
                expr.constant += sign * num;
            }
        }
    }
    return expr;
}

std::string SolveEquation(const std::string& equation) {
    // Находим позицию знака равенства
    size_t eqPos = equation.find('=');
    if (eqPos == std::string::npos) return "NO";
    
    // Разделяем на левую и правую части
    std::string left = equation.substr(0, eqPos);
    std::string right = equation.substr(eqPos + 1);
    
    // Разбираем обе части
    Expression leftExpr = ParseSide(left);
    Expression rightExpr = ParseSide(right);
    
    // Переносим всё в левую часть: left - right = 0
    // (левые коэффициенты) - (правые коэффициенты)
    int xCoeff = leftExpr.xCoeff - rightExpr.xCoeff;
    int constant = rightExpr.constant - leftExpr.constant;
    
    // Если коэффициент при x = 0
    if (xCoeff == 0) {
        if (constant == 0) return "Infinite";  // 0 = 0
        else return "NO";                       // 0 = число (нет решения)
    }
    
    // Решаем уравнение: x = constant / xCoeff
    int result = constant / xCoeff;
    
    // Проверяем, что результат целочисленный
    if (constant % xCoeff != 0) return "NO";
    
    return "x=" + std::to_string(result);
}