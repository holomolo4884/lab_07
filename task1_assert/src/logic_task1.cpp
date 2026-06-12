#include "task1.h"

int GetPersonWithMop(int n, int time){
    if (n <= 0) return -1;
    if (n == 1) return 1;

    int period = 2 * (n - 1); // вычисляем период полного цикла (туда и обратно)
    int effectiveTime = time % period; // нахожим позицию внутри одного цикла

    if (effectiveTime < n) { // движение вперед (от 1 до n)
        return effectiveTime + 1;
    }
    else { // движение назад 
        return 2 * n - effectiveTime - 1;
    }
}