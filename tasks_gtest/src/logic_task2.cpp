#include "task2.h"
#include <cmath> 
#include <algorithm>

bool CanReachExactly(int sx, int sy, int fx, int fy, unsigned int t) {
    // Расстояние по X и Y
    int dx = std::abs(fx - sx);
    int dy = std::abs(fy - sy);
    
    // Минимальное количество ходов = максимальное расстояние
    int minSteps = std::max(dx, dy);
    
    // Условия:
    // 1. Ходов достаточно (t >= minSteps)
    // 2. Лишние ходы чётные (можно ходить туда-сюда)
    return (static_cast<int>(t) >= minSteps && (static_cast<int>(t) - minSteps) % 2 == 0);
}