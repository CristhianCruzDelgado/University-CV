/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 1: big number representation
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 4/2/2025
 * File big_nums_main.cc: client program.
 */

#include <iostream>
#include <string>

#include "BigInteger.h"
#include "BigUnsigned.h"

void Usage(int argc, char* argv[]);

void testBigUnsigned(char* argv[]);

void testBigInteger(char* argv[]);

BigInteger gcd(BigInteger, BigInteger);

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  if (std::string(argv[1]) == "u") {
    std::cout << "Testing big unsigned numbers...\n";
    testBigUnsigned(argv);
  } else if (std::string(argv[1]) == "i") {
    std::cout << "Testing big integers...\n";
    testBigInteger(argv);
  }
  return 0;
}

void Usage(int argc, char* argv[]) {
  if (argc < 2 && argc != 4) {
    std::cout << "Try: " << argv[0] << " --help\n";
    exit(EXIT_FAILURE);
  }
  if (std::string(argv[1]) == "--help") {
    std::cout << "Usage:\n " << argv[0];
    std::cout << "\n [u | i] unsigned or integer\n";
    std::cout << " First number\n Second number\n";
    exit(EXIT_FAILURE);
  }
}

void testBigUnsigned(char* argv[]) {
  // Build from unsigned
  BigUnsigned big_unsigned_1(std::stoi(std::string(argv[2])));
  std::cout << "First number introduced: " << big_unsigned_1 << "\n";
  // Build from const unsigned char*
  BigUnsigned big_unsigned_2(reinterpret_cast<const unsigned char*>(argv[3]));
  std::cout << "Second number introduced: " << big_unsigned_2 << "\n";
  // Check the comparison
  std::cout << "Equal?: ";
  big_unsigned_1 == big_unsigned_2 ? std::cout << "T\n" : std::cout << "F\n";
  std::cout << "Less?: ";
  big_unsigned_1 < big_unsigned_2 ? std::cout << "T\n" : std::cout << "F\n";
  // Check increment and decrement
  std::cout << "Increment first number - pre: " << ++big_unsigned_1
            << " post: " << big_unsigned_1++ << "\n";
  std::cout << "Decrement second number - pre: " << --big_unsigned_1
            << " post: " << big_unsigned_1-- << "\n";
  // Check the arithmetic operators
  std::cout << "+, -, *, /, %:\n";
  std::cout << big_unsigned_1 + big_unsigned_2 << ", ";
  std::cout << big_unsigned_1 - big_unsigned_2 << ", ";
  std::cout << big_unsigned_1 * big_unsigned_2 << ", ";
  std::cout << big_unsigned_1 / big_unsigned_2 << ", ";
  std::cout << big_unsigned_1 % big_unsigned_2 << "\n";
}

void testBigInteger(char* argv[]) {
  // Build from int
  BigInteger big_integer_1(std::stoi(std::string(argv[2])));
  std::cout << "First number introduced: " << big_integer_1 << "\n";
  // Build from const unsigned char*
  BigInteger big_integer_2(reinterpret_cast<const unsigned char*>(argv[3]));
  std::cout << "Second number introduced: " << big_integer_2 << "\n";
  // Check the comparison
  std::cout << "Equal?: ";
  big_integer_1 == big_integer_2 ? std::cout << "T\n" : std::cout << "F\n";
  std::cout << "Less?: ";
  big_integer_1 < big_integer_2 ? std::cout << "T\n" : std::cout << "F\n";
  // Check increment and decrement
  std::cout << "Increment first number - pre: " << ++big_integer_1
            << " post: " << big_integer_1++ << "\n";
  std::cout << "Decrement second number - pre: " << --big_integer_1
            << " post: " << big_integer_1-- << "\n";
  // Check the arithmetic operators
  std::cout << "+, -, *, /, %:\n";
  std::cout << big_integer_1 + big_integer_2 << ", ";
  std::cout << big_integer_1 - big_integer_2 << ", ";
  std::cout << big_integer_1 * big_integer_2 << ", ";
  std::cout << big_integer_1 / big_integer_2 << ", ";
  std::cout << big_integer_1 % big_integer_2 << "\n";
  // Check the greatest common divisor
  std::cout << "gcd: " << gcd(big_integer_1, big_integer_2) << "\n";
}

BigInteger gcd(BigInteger a, BigInteger b) {
  BigInteger tmp;
  while (!(b.get_big_unsigned() == 0)) {
    tmp = b;
    b = a % b;
    a = tmp;
  }
  return BigInteger(a.get_big_unsigned());
}