/**
 * Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Informática Básica
 *
 * @brief Programming exercises
 * Version 1: Factorial function
 *
 * @see https://github.com/IB-2023-2024/IB-class-code-examples/
 */

#include <iostream>
#include <cassert>

// Returns the factorial of the argument
int Factorial(int number) {
    switch (number) {
        case 0:
        case 1:
            return 1;
        default:
            int factorial = 1;
            for (int i = 1; i <= number; ++i) {
                factorial *= i;
            }
            return factorial;
    }
}

int main() {
    std::cout << "Enter the number of factorials to compute: ";
    int limit;
    std::cin >> limit;
    for (int i = 1; i <= limit; ++i) {
        std::cout << i << "! = " << (double)Factorial(i) << std::endl;
    }
    return 0;
}
