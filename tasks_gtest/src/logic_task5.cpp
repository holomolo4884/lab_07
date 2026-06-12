#include "task5.h"

bool CanReachFromOneOne(unsigned int fx, unsigned int fy) {
    // Базовый случай — мы успешно дошли до начала
    if (fx == 1 && fy == 1) return true;
    
    // Защита от нулей. Если одна координата 0, то вторая ДОЛЖНА быть степенью двойки
    if (fx == 0) return (fy > 0) && ((fy & (fy - 1)) == 0);
    if (fy == 0) return (fx > 0) && ((fx & (fx - 1)) == 0);

    // 1. Если fx чётное, откатываем ход (2*x, y) -> делим на 2
    if (fx % 2 == 0) {
        return CanReachFromOneOne(fx / 2, fy);
    }
    
    // 2. Если fy чётное, откатываем ход (x, 2*y) -> делим на 2
    if (fy % 2 == 0) {
        return CanReachFromOneOne(fx, fy / 2);
    }
    
    // 3. Если оба нечётные, откатываем сложение (вычитаем из большего меньшее)
    if (fx > fy) {
        return CanReachFromOneOne(fx - fy, fy);
    }
    
    if (fy > fx) {
        return CanReachFromOneOne(fx, fy - fx);
    }
    
    // Если fx == fy, но они не равны 1 (например, 3 и 3), 
    // то общих делителей, кроме степеней двойки, быть не должно. Путь невозможен.
    return false;
}