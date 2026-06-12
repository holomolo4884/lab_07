#include <cassert>
#include "task4.h"

int main() {
    // Тест кругового перехода через полночь
    std::vector<std::string> times = {"23:59", "00:00"};  
    assert(MinTimeDifference(times) == 1);  // Разница всего 1 минута
    return 0;
}