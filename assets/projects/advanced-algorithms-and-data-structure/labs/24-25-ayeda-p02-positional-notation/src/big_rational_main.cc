/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 2: positional notation for big numbers
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 18/2/2025
 * File big_rational_main.cc: client program.
 */

#include <fstream>
#include <iostream>
#include <string>

#include "BigInteger.h"
#include "BigRational.h"
#include "BigUnsigned.h"

void Usage(int argc, char* argv[]);

void selectBase(char* argv[]);

template <unsigned char Base>
void testBigRational(char*, const BigRational<Base>&, const BigRational<Base>&);

int main(int argc, char* argv[]) {
  Usage(argc, argv);
  selectBase(argv);
  return 0;
}

void Usage(int argc, char* argv[]) {
  if (argc == 2 && std::string(argv[1]) == "--help") {
    std::cout << "Usage:\n ";
    std::cout << argv[0] << "\n ";
    std::cout << "Input file\n ";
    std::cout << "Output file\n";
    exit(EXIT_FAILURE);
  }
  if (argc != 3) {
    std::cout << "Try: " << argv[0] << " --help\n";
    exit(EXIT_FAILURE);
  }
}

void selectBase(char* argv[]) {
  std::ifstream in(argv[1]);
  if (!in.is_open()) {
    std::cerr << "Error opening file\n";
    exit(EXIT_FAILURE);
  }
  std::string x;
  unsigned base;
  in >> x >> x >> base;
  switch (base) {
    case 2: {
      BigRational<2> n1, n2;
      in >> x >> x >> n1;
      in >> x >> x >> n2;
      std::cout << "Testing big rationals <" << base << "> ...\n";
      testBigRational(argv[2], n1, n2);
      break;
    }
    case 8: {
      BigRational<8> n1, n2;
      in >> x >> x >> n1;
      in >> x >> x >> n2;
      std::cout << "Testing big rationals <" << base << "> ...\n";
      testBigRational(argv[2], n1, n2);
      break;
    }
    case 10: {
      BigRational<10> n1, n2;
      in >> x >> x >> n1;
      in >> x >> x >> n2;
      std::cout << "Testing big rationals <" << base << "> ...\n";
      testBigRational(argv[2], n1, n2);
      break;
    }
    case 16: {
      BigRational<16> n1, n2;
      in >> x >> x >> n1;
      in >> x >> x >> n2;
      std::cout << "Testing big rationals <" << base << "> ...\n";
      testBigRational(argv[2], n1, n2);
      break;
    }
    default:
      std::cout << "Permitted base: 2, 8, 10 and 16\n";
      break;
  }
  in.close();
}

template <unsigned char Base>
void testBigRational(char* file, const BigRational<Base>& n1,
                     const BigRational<Base>& n2) {
  std::ofstream out(file);
  if (!out.is_open()) {
    std::cerr << "Error opening file\n";
    exit(EXIT_FAILURE);
  }
  out << "I: " << n1 << "\n";
  out << "II: " << n2 << "\n";
  // Check the comparisons
  out << "Equal?: ";
  out << (n1 == n2 ? "True\n" : "False\n");
  out << "Less?: ";
  out << (n1 < n2 ? "True\n" : "False\n");
  // Check the arithmetic operators
  out << "+: " << n1 + n2 << "\n";
  out << "-: " << n1 - n2 << "\n";
  out << "*: " << n1 * n2 << "\n";
  out << "/: " << n1 / n2 << "\n";
  out.close();
}
