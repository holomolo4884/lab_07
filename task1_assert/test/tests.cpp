#include <cassert>
#include <iostream>
#include "task1.h"

void test_forward_movement() {
    assert(GetPersonWithMop(5, 0) == 1);
    assert(GetPersonWithMop(5, 1) == 2);
    assert(GetPersonWithMop(5, 2) == 3);
    std::cout << "test_forward_movement: OK" << std::endl;
}

void test_backward_movement() {
    assert(GetPersonWithMop(5, 5) == 4);
    assert(GetPersonWithMop(5, 6) == 3);
    assert(GetPersonWithMop(5, 8) == 1);
    std::cout << "test_backward_movement: OK" << std::endl;
}

void test_edge_cases() {
    assert(GetPersonWithMop(1, 100) == 1);
    assert(GetPersonWithMop(2, 5) == (5 % 2 == 1 ? 2 : 1));
    assert(GetPersonWithMop(10, 1000) >= 1 && GetPersonWithMop(10, 1000) <= 10);
    std::cout << "test_edge_cases: OK" << std::endl;
}

int main() {
    std::cout << "=== Task 1 Tests (assert) ===" << std::endl;
    test_forward_movement();
    test_backward_movement();
    test_edge_cases();
    std::cout << "All tests passed!" << std::endl;
    return 0;
}