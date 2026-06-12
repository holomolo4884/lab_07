#include "task7.h"

// Проверяет, есть ли в числе две подряд идущие единицы
bool HasConsecutiveOnes(int num) {
    // (num & (num << 1)) - если есть две единицы подряд, результат != 0
    return (num & (num << 1)) != 0;
}

int CountNoConsecutiveOnes(int n) {
    if (n < 0) return 0;
    
    int count = 0;
    for (int i = 0; i <= n; ++i) {
        if (!HasConsecutiveOnes(i)) {
            count++;
        }
    }
    return count;
}