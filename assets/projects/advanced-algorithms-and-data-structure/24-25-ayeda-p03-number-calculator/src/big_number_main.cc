/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 3: big number calculator
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/3/2025
 * File big_number_main.cc: client program.
 */

#include <fstream>
#include <sstream>
#include <stack>
#include <unordered_set>

#include "BigInteger.h"
#include "BigNumber.h"
#include "BigNumberException.h"
#include "BigRational.h"
#include "BigUnsigned.h"

template <unsigned char Base>
using BoardStringBigNumber =
    std::vector<std::pair<std::string, BigNumber<Base>*>>;

void usage(int argc, char* argv[]);

void select_base(char* argv[]);

template <unsigned char Base>
void read_board(BoardStringBigNumber<Base>&, std::ifstream&);

template <unsigned char Base>
BigNumber<Base>* find_on_board(BoardStringBigNumber<Base>&, const std::string&);

template <unsigned char Base>
void write_board(BoardStringBigNumber<Base>&, std::ofstream&);

template <unsigned char Base>
void initialize_number(BoardStringBigNumber<Base>&, const std::string&, size_t);

template <unsigned char Base>
void read_polish_notation(BoardStringBigNumber<Base>&, const std::string&,
                          size_t);

template <unsigned char Base>
BigNumber<Base>& empty_stack(BoardStringBigNumber<Base>&,
                             std::stack<std::string>&);

template <unsigned char Base>
BigNumber<Base>& calculator_result(BoardStringBigNumber<Base>&,
                                   const std::string&, BigNumber<Base>*,
                                   BigNumber<Base>*);

int main(int argc, char* argv[]) {
  usage(argc, argv);
  try {
    select_base(argv);
  } catch (const BigNumberException& exception) {
    std::cerr << exception.what();
  } catch (const std::exception& exception) {
    std::cerr << "error: " << exception.what();
  }
  return 0;
}

void usage(int argc, char* argv[]) {
  if (argc == 2 && std::string(argv[1]) == "--help") {
    std::cout << "Usage:\n ";
    std::cout << argv[0] << "\n ";
    std::cout << "Input file\n ";
    std::cout << "Output file\n";
    exit(EXIT_SUCCESS);
  }
  if (argc != 3) {
    std::cout << "Try: " << argv[0] << " --help\n";
    exit(EXIT_SUCCESS);
  }
}

void select_base(char* argv[]) {
  std::ifstream in(argv[1]);
  std::ofstream out(argv[2]);
  if (!in.is_open() || !out.is_open()) {
    exit(EXIT_SUCCESS);
  }
  std::string x;
  unsigned base;
  in >> x >> x >> base;
  out << "Base = " << base << '\n';
  std::cout << "Testing big numbers <" << base << "> ...\n";
  switch (base) {
    case 2: {
      std::vector<std::pair<std::string, BigNumber<2>*>> board;
      read_board(board, in);
      write_board(board, out);
      break;
    }
    case 8: {
      std::vector<std::pair<std::string, BigNumber<8>*>> board;
      read_board(board, in);
      write_board(board, out);
      break;
    }
    case 10: {
      std::vector<std::pair<std::string, BigNumber<10>*>> board;
      read_board(board, in);
      write_board(board, out);
      break;
    }
    case 16: {
      std::vector<std::pair<std::string, BigNumber<16>*>> board;
      read_board(board, in);
      write_board(board, out);
      break;
    }
    default:
      throw BigNumberNoPermitedBase();
  }
  in.close();
  out.close();
}

template <unsigned char Base>
void read_board(BoardStringBigNumber<Base>& board, std::ifstream& in) {
  for (std::string line; getline(in, line);) {
    if (line.empty()) {
      continue;
    }
    size_t asign_position = line.find('=');
    if (asign_position != std::string::npos) {
      std::cout << "Initializing: " << line << " ...\n";
      initialize_number(board, line, asign_position);
    }
    size_t operator_position = line.find('?');
    if (operator_position != std::string::npos) {
      std::cout << "Calculating: " << line << " ...\n";
      read_polish_notation(board, line, operator_position);
    }
    if (asign_position == std::string::npos &&
        operator_position == std::string::npos) {
      throw BigNumberBadDigit();
    }
  }
}

template <unsigned char Base>
BigNumber<Base>* find_on_board(BoardStringBigNumber<Base>& board,
                               const std::string& identifier) {
  for (auto& pair : board) {
    if (pair.first == identifier) {
      return pair.second;
    }
  }
  return nullptr;
}

template <unsigned char Base>
void write_board(BoardStringBigNumber<Base>& board, std::ofstream& out) {
  for (auto& pair : board) {
    out << pair.first << " = " << *(pair.second) << '\n';
    delete pair.second;
  }
}

template <unsigned char Base>
void initialize_number(BoardStringBigNumber<Base>& board,
                       const std::string& line, size_t asign_position) {
  std::string identifier(line.begin(), line.begin() + asign_position - 1),
      right_value(line.begin() + asign_position + 2, line.end());
  BigNumber<Base>* big_number = BigNumber<Base>::create(right_value.c_str());
  if (!find_on_board(board, identifier)) {
    std::pair<std::string, BigNumber<Base>*> pair(identifier, big_number);
    board.push_back(pair);
  } else {
    throw BigNumberBadDigit();
  }
}

template <unsigned char Base>
void read_polish_notation(BoardStringBigNumber<Base>& board,
                          const std::string& line, size_t operator_pos) {
  std::istringstream stream(line);
  std::string identifier;
  stream >> identifier;
  std::string expression;
  getline(stream, expression);
  std::istringstream expression_stream(expression);
  std::stack<std::string> stack{};
  std::string string;
  while (expression_stream >> string) {
    stack.push(string);
  }
  BigNumber<Base>& final_result = empty_stack(board, stack);
  std::pair<std::string, BigNumber<Base>*> pair(identifier, &final_result);
  board.push_back(pair);
}

template <unsigned char Base>
BigNumber<Base>& empty_stack(BoardStringBigNumber<Base>& board,
                             std::stack<std::string>& stack) {
  if (stack.empty()) {
    throw BigNumberEmptyStack();
  }
  std::string stack_top = stack.top();
  stack.pop();
  static const std::unordered_set<std::string> operations = {"+", "-", "*",
                                                             "/"};
  if (operations.find(stack_top) != operations.end()) {
    if (stack.empty()) {
      throw BigNumberEmptyStack();
    }
    std::string first_operand = stack.top();
    BigNumber<Base>* first_big_number = find_on_board(board, first_operand);
    if (!first_big_number) {
      throw BigNumberBadDigit();
    }
    stack.pop();
    if (stack.empty()) {
      throw BigNumberEmptyStack();
    }
    std::string second_operand = stack.top();
    if (operations.find(second_operand) != operations.end()) {
      BigNumber<Base>& second_big_number = empty_stack(board, stack);
      BigNumber<Base>& partial_result = calculator_result(
          board, stack_top, first_big_number, &second_big_number);
      return partial_result;
    } else {
      BigNumber<Base>* second_big_number = find_on_board(board, second_operand);
      if (!second_big_number) {
        throw BigNumberBadDigit();
      }
      stack.pop();
      BigNumber<Base>& final_result = calculator_result(
          board, stack_top, first_big_number, second_big_number);
      return final_result;
    }
  } else {
    throw BigNumberInvalidOperation();
  }
}

template <unsigned char Base>
BigNumber<Base>& calculator_result(BoardStringBigNumber<Base>& board,
                                   const std::string& operation,
                                   BigNumber<Base>* obj,
                                   BigNumber<Base>* other) {
  if (operation == "+") {
    return obj->add(*other);
  } else if (operation == "-") {
    return obj->subtract(*other);
  } else if (operation == "*") {
    return obj->multiply(*other);
  } else if (operation == "/") {
    return obj->divide(*other);
  } else {
    throw BigNumberInvalidOperation();
  }
}
