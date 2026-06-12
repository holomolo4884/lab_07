#include <cassert>
#include "task4.h"

int main() {
    // Базовый тест: два времени - полдень и полночь
    std::vector<std::string> times = {"00:00", "12:00"};
    assert(MinTimeDifference(times) == 720);  // Разница = 12 часов = 720 минут
    return 0;
}