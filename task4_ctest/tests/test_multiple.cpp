#include <cassert>
#include "task4.h"

int main() {
    // Тест с несколькими временами
    std::vector<std::string> times = {"00:00", "04:00", "22:00"};
    // Все разницы:
    // 00:00 -> 04:00 = 240 минут
    // 04:00 -> 22:00 = 1080 минут
    // 22:00 -> 00:00 (круговая) = 120 минут  <-- минимальная
    assert(MinTimeDifference(times) == 120);
    return 0;
}