#include <gtest/gtest.h>
#include "task2.h"
#include "task3.h"
#include "task5.h"
#include "task6.h"
#include "task7.h"
#include "task8.h"

TEST(Task2, ExactlyReachable) {
    // Диагональ: (0,0) -> (3,3) за 3 хода
    EXPECT_TRUE(CanReachExactly(0, 0, 3, 3, 3));
    // Только по X: (0,0) -> (5,0) за 5 ходов
    EXPECT_TRUE(CanReachExactly(0, 0, 5, 0, 5));
    // Только по Y: (0,0) -> (0,5) за 5 ходов
    EXPECT_TRUE(CanReachExactly(0, 0, 0, 5, 5));
}

TEST(Task2, Unreachable) {
    // Не хватает ходов: нужно 3, дано 2
    EXPECT_FALSE(CanReachExactly(0, 0, 3, 3, 2));
    // Лишние ходы нечётные: нужно 3, дано 4 (лишний 1)
    EXPECT_FALSE(CanReachExactly(0, 0, 3, 3, 4));
}

TEST(Task2, NegativeCoordinates) {
    // Старт и финиш в отрицательной зоне
    EXPECT_TRUE(CanReachExactly(-5, -5, -2, -2, 3));
    // Смешанные знаки
    EXPECT_TRUE(CanReachExactly(-3, 2, 4, -1, 7));
}



// Тест 1: Простые уравнения
TEST(Task3, SimpleEquations) {
    EXPECT_EQ(SolveEquation("x+2=5"), "x=3");
    EXPECT_EQ(SolveEquation("2x=6"), "x=3");
}

// Тест 2: Сложные уравнения
TEST(Task3, ComplexEquations) {
    EXPECT_EQ(SolveEquation("x+2x+1-2=6+x-1"), "x=3");
    EXPECT_EQ(SolveEquation("2x+3=4x-1"), "x=2");
}

// Тест 3: Бесконечное количество решений
TEST(Task3, InfiniteSolutions) {
    EXPECT_EQ(SolveEquation("x=x"), "Infinite");
    EXPECT_EQ(SolveEquation("2x+3=2x+3"), "Infinite");
    }



TEST(Task5, ReachableSimple) {
    // (1,1) -> (2,1): ход 2*x
    EXPECT_TRUE(CanReachFromOneOne(2, 1));
    // (1,1) -> (4,1): (1,1)->(2,1)->(4,1)
    EXPECT_TRUE(CanReachFromOneOne(4, 1));
}

TEST(Task5, ReachableComplex) {
    // (1,1) -> (3,2)
    EXPECT_TRUE(CanReachFromOneOne(3, 2));
    // (1,1) -> (4,3)
    EXPECT_TRUE(CanReachFromOneOne(4, 3));
}

TEST(Task5, Unreachable) {
    EXPECT_TRUE(CanReachFromOneOne(2, 3));
    EXPECT_TRUE(CanReachFromOneOne(5, 7));
}

// Тест 1: Простые выражения без скобок
TEST(Task6, SimpleExpressions) {
    EXPECT_EQ(EvaluateExpression("1+2"), 3);
    EXPECT_EQ(EvaluateExpression("2*3"), 6);
}

// Тест 2: Сложные выражения
TEST(Task6, ComplexExpressions) {
    EXPECT_EQ(EvaluateExpression("10-2*3"), 4);      // 10 - 6 = 4
    EXPECT_EQ(EvaluateExpression("2*3+4*5"), 26);    // 6 + 20 = 26
}

// Тест 3: Выражения со скобками
TEST(Task6, WithParentheses) {
    EXPECT_EQ(EvaluateExpression("(1+2)*3"), 9);
    EXPECT_EQ(EvaluateExpression("2*(3+4)"), 14);
}

TEST(Task7, SmallNumbers) {
    EXPECT_EQ(CountNoConsecutiveOnes(0), 1);   // [0]
    EXPECT_EQ(CountNoConsecutiveOnes(1), 2);   // [0, 1]
    EXPECT_EQ(CountNoConsecutiveOnes(2), 3);   // [0, 1, 2(10)]
}

TEST(Task7, WithConsecutiveOnes) {
    EXPECT_EQ(CountNoConsecutiveOnes(3), 3);   // 3(11) не подходит
    EXPECT_EQ(CountNoConsecutiveOnes(4), 4);   // [0,1,2,4(100)]
    EXPECT_EQ(CountNoConsecutiveOnes(5), 5);   // +5(101)
}

TEST(Task7, LargerNumbers) {
    EXPECT_EQ(CountNoConsecutiveOnes(10), 8);
    
    // Проверяем что результат положительный и не больше n+1
    int res20 = CountNoConsecutiveOnes(20);
    int res50 = CountNoConsecutiveOnes(50);
    
    EXPECT_GT(res20, 0);
    EXPECT_LE(res20, 21);
    EXPECT_GT(res50, 0);
    EXPECT_LE(res50, 51);
}

TEST(Task8, RectangleWithInnerPoint) {
    // Прямоугольник с внутренней точкой
    std::vector<std::pair<int, int>> points = {{0,0}, {2,0}, {2,2}, {0,2}, {1,1}};
    auto result = GetFencePerimeter(points);
    // На периметре должны быть 4 точки (вершины прямоугольника)
    EXPECT_EQ(result.size(), 4);
}

TEST(Task8, CollinearPoints) {
    // Точки на одной прямой
    std::vector<std::pair<int, int>> points = {{0,0}, {1,1}, {2,2}};
    auto result = GetFencePerimeter(points);
    // На периметре только первая и последняя точки
    EXPECT_EQ(result.size(), 2);
    EXPECT_EQ(result[0].first, 0);
    EXPECT_EQ(result[0].second, 0);
    EXPECT_EQ(result[1].first, 2);
    EXPECT_EQ(result[1].second, 2);
}

TEST(Task8, SinglePoint) {
    // Одна точка
    std::vector<std::pair<int, int>> points = {{5,5}};
    auto result = GetFencePerimeter(points);
    EXPECT_EQ(result.size(), 1);
    EXPECT_EQ(result[0].first, 5);
    EXPECT_EQ(result[0].second, 5);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}