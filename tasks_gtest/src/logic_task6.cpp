#include "task6.h"
#include <stack>      
#include <cctype>     
#include <string>

// Применяет операцию к двум операндам
int ApplyOp(int a, int b, char op) {
    switch(op) {
        case '+': return a + b;
        case '-': return a - b;
        case '*': return a * b;
        case '/': return a / b;
        default: return 0;
    }
}

// Возвращает приоритет операции
int Precedence(char op) {
    if (op == '+' || op == '-') return 1;  // Низкий приоритет
    if (op == '*' || op == '/') return 2;  // Высокий приоритет
    return 0;
}

int EvaluateExpression(const std::string& expr) {
    std::stack<int> values;   // Стек для хранения чисел
    std::stack<char> ops;     // Стек для хранения операций
    
    // Удаляем все пробелы для удобства парсинга
    std::string s;
    for (char c : expr) {
        if (!isspace(c)) s += c;  // Добавляем символ, если это не пробел
    }
    
    int i = 0;
    int n = s.length();
    
    // Проходим по каждому символу
    while (i < n) {
        // Встретили цифру
        if (isdigit(s[i])) {
            int val = 0;
            // Собираем число
            while (i < n && isdigit(s[i])) {
                val = val * 10 + (s[i] - '0');
                i++;
            }
            values.push(val);  // Кладём число в стек
            continue;          // Переходим к следующему символу
        }
        
        // Встретили открывающую скобку
        else if (s[i] == '(') {
            ops.push(s[i]);    // Кладём '(' в стек операций
        }
        
        // Встретили закрывающую скобку
        else if (s[i] == ')') {
            // Вычисляем всё, что находится между скобками
            while (!ops.empty() && ops.top() != '(') {
                int b = values.top(); values.pop();  // Правый операнд
                int a = values.top(); values.pop();  // Левый операнд
                char op = ops.top(); ops.pop();      // Операция
                values.push(ApplyOp(a, b, op));      // Результат кладём в стек
            }
            if (!ops.empty()) ops.pop(); // Удаляем '(' из стека
        }
        
        // Встретили оператор
        else if (s[i] == '+' || s[i] == '-' || s[i] == '*' || s[i] == '/') {
            
            // Обработка унарного минуса (например: "-5", "(-3)", "2*(-3)")
            if (s[i] == '-' && (i == 0 || s[i-1] == '(' || s[i-1] == '+' || 
                s[i-1] == '-' || s[i-1] == '*' || s[i-1] == '/')) {
                
                // Читаем число после минуса
                int val = 0;
                i++;
                while (i < n && isdigit(s[i])) {
                    val = val * 10 + (s[i] - '0');
                    i++;
                }
                values.push(-val);  // Кладём отрицательное число
                continue;
            }
            
            // Пока есть операции с бoльшим или равным приоритетом - выполняем их
            while (!ops.empty() && Precedence(ops.top()) >= Precedence(s[i])) {
                int b = values.top(); values.pop();
                int a = values.top(); values.pop();
                char op = ops.top(); ops.pop();
                values.push(ApplyOp(a, b, op));
            }
            ops.push(s[i]);  // Кладём текущую операцию в стек
        }
        i++;  // Переходим к следующему символу
    }
    
    // Выполняем оставшиеся операции
    while (!ops.empty()) {
        int b = values.top(); values.pop();
        int a = values.top(); values.pop();
        char op = ops.top(); ops.pop();
        values.push(ApplyOp(a, b, op));
    }
    
    // В стеке остался результат
    return values.top();
}