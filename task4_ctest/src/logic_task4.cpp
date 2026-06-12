#include "task4.h"
#include <algorithm>
#include <climits>

// Переводит строку "ЧЧ:ММ" в минуты
int TimeToMinutes(const std::string& time) {
    int hours = std::stoi(time.substr(0, 2));  // Берём первые 2 символа - часы
    int minutes = std::stoi(time.substr(3, 2));  // Берём последние 2 символа - минуты
    return hours * 60 + minutes;
}

int MinTimeDifference(const std::vector<std::string>& times) {
    if (times.size() < 2) return -1;
    
    // Переводим все времена в минуты
    std::vector<int> minutes;
    for (const auto& t : times) {
        minutes.push_back(TimeToMinutes(t));
    }
    
    // Сортируем
    std::sort(minutes.begin(), minutes.end());
    
    // Ищем минимальную разницу между соседними
    int minDiff = INT_MAX;
    for (size_t i = 1; i < minutes.size(); ++i) {
        minDiff = std::min(minDiff, minutes[i] - minutes[i-1]);  // Обновляем минимуму + разница между текущим и предыдущим
    }
    
    // Учитываем круговой переход (23:59 -> 00:00)
    int circularDiff = 1440 - minutes.back() + minutes.front();
    minDiff = std::min(minDiff, circularDiff);
    
    return minDiff;
}