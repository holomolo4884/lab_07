#include "task8.h"
#include <algorithm>
#include <vector>

// Определяет ориентацию трёх точек (поворот)
// 0 - точки коллинеарны (на одной прямой)
// 1 - поворот по часовой стрелке
// 2 - поворот против часовой стрелки
int Orientation(std::pair<int, int> p, std::pair<int, int> q, std::pair<int, int> r) {
    int val = (q.second - p.second) * (r.first - q.first) - 
              (q.first - p.first) * (r.second - q.second);
    if (val == 0) return 0;
    return (val > 0) ? 1 : 2;
}

// Алгоритм Эндрю (монотонная цепь) для построения выпуклой оболочки
std::vector<std::pair<int, int>> GetFencePerimeter(std::vector<std::pair<int, int>>& points) {
    int n = points.size();
    
    // Если точек 1 или меньше, возвращаем их
    if (n <= 1) return points;
    
    // Сортируем точки по x, затем по y
    std::sort(points.begin(), points.end());
    
    std::vector<std::pair<int, int>> hull;
    
    // Строим нижнюю часть оболочки
    for (int i = 0; i < n; ++i) {
        while (hull.size() >= 2 && Orientation(hull[hull.size()-2], hull.back(), points[i]) != 2) {
            hull.pop_back();
        }
        hull.push_back(points[i]);
    }
    
    // Строим верхнюю часть оболочки
    std::vector<std::pair<int, int>> upper;
    for (int i = n - 1; i >= 0; --i) {
        while (upper.size() >= 2 && Orientation(upper[upper.size()-2], upper.back(), points[i]) != 2) {
            upper.pop_back();
        }
        upper.push_back(points[i]);
    }
    
    // Удаляем дубликаты концов и объединяем
    hull.pop_back();
    upper.pop_back();
    hull.insert(hull.end(), upper.begin(), upper.end());
    
    return hull;
}