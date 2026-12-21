/* Universidad de La Laguna
 * Escuela Superior de Ingeniería y Tecnología
 * Bachelor's Degree in Computer Engineering
 * Subject: Artificial Intelligence
 * Year: 3rd
 * Lab 2: informed search
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 08/10/2025
 * File matrix.cc: implementation file.
 */

#include "matrix.h"

// Default onstructor
Matrix::Matrix() : n_row_(0), n_col_(0), matrix_(), entry_(Position()), exit_(Position()), one_proportion_(0) {}

// Assignation operator
Matrix& Matrix::operator=(Matrix& other) {
  if (this != &other) {
    n_row_ = other.get_n_row();
    n_col_ = other.get_n_col();
    matrix_ = other.get_matrix();
    entry_ = other.get_entry();
    exit_ = other.get_exit();
  }
  return *this;
}

// Destructor
Matrix::~Matrix() {}

// Getters
const std::vector<std::vector<char>>& Matrix::get_matrix() const { return matrix_; }
const int& Matrix::get_n_row() const { return n_row_; }
const int& Matrix::get_n_col() const { return n_col_; }
const Position& Matrix::get_entry() const { return entry_; }
const Position& Matrix::get_exit() const { return exit_; }
const double& Matrix::get_one_proportion() const { return one_proportion_; }

// Setters
void Matrix::set_matrix(const std::vector<std::vector<char>>& other) { matrix_ = other; }
void Matrix::set_n_row(const int& other) { n_row_ = other; }
void Matrix::set_n_col(const int& other) { n_col_ = other; }
void Matrix::set_entry(const Position& other) { entry_ = other; }
void Matrix::set_exit(const Position& other) { exit_ = other; }
void Matrix::set_one_proportion(const double& other) { one_proportion_ = other; }

// Access operator
char& Matrix::operator()(int i, int j) { return matrix_[i][j]; }
const char& Matrix::operator()(int i, int j) const { return matrix_[i][j]; }

// Especific for p02
void Matrix::initial_changes() {
  std::string input;
  std::cout << "\nDo you want to change the entry and the exit of the matrix?\n(YES/NO): ";
  std::cin >> input;
  if (input == "YES") {
    std::cout << "Maze range: (0 - " << n_row_ - 1 << ", 0 - " << n_col_ - 1 << ")\n"; 
    Position entry, exit;
    std::cout << "Enter new entry (i j): ";
    std::cin >> entry;
    std::cout << "Enter new exit (i j): ";
    std::cin >> exit;
    matrix_[entry_.get_row()][entry_.get_col()] = '1';
    matrix_[exit_.get_row()][exit_.get_col()] = '1';
    entry_ = entry;
    exit_ = exit;
    matrix_[entry_.get_row()][entry_.get_col()] = '3';
    matrix_[exit_.get_row()][exit_.get_col()] = '4';
  } 
  std::cout << "\n";
}

int Matrix::manhattan_heuristic(const Position& position) {
  return (std::abs(exit_.get_row() - position.get_row()) + std::abs(exit_.get_col() - position.get_row())) * 3;
}

int Matrix::heuclidian_heuristic(const Position& position) {
  return std::sqrt(std::pow(exit_.get_row() - position.get_row(), 2) + std::pow(exit_.get_col() - position.get_col(), 2));
}

void Matrix::clean(const char& c) {
  for (int i = 0; i < n_row_; i++) {
    for (int j = 0; j < n_col_; j++) {
      if (matrix_[i][j] == c) matrix_[i][j] = '0';
    }
  }
}

void Matrix::update(const double& p_in, const double& p_out, const int& input_proportion) {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_real_distribution<> uniform_distribution(0.0, 1.0);

  for (int i = 0; i < n_row_; i++) {
    for (int j = 0; j < n_col_; j++) {
      if (((i == entry_.get_row()) && (j == entry_.get_col())) || ((i == exit_.get_row()) && (j == exit_.get_col()))) continue;
      double U = uniform_distribution(gen);
      if (matrix_[i][j] == '0' && U < (1 - p_in)) matrix_[i][j] = '1';
      if (matrix_[i][j] == '1' && U < (1 - p_out)) matrix_[i][j] = '0';
    }
  }

  std::uniform_int_distribution<> row_distribution(0, n_row_ - 1); 
  std::uniform_int_distribution<> col_distribution(0, n_col_ - 1); 
  double current_proportion = calculate_one_proportion();
  while (current_proportion < input_proportion) {
    int row = row_distribution(gen), col = col_distribution(gen);
    if (matrix_[row][col] == '0') {
      matrix_[row][col] = '1';
    }
    current_proportion = calculate_one_proportion();
  }

  one_proportion_ = current_proportion;
}

double Matrix::calculate_one_proportion() {
  double n_zero = 0.0, n_one = 0.0;
  for (int i = 0; i < n_row_; i++) {
    for (int j = 0; j < n_col_; j++) {
      if (matrix_[i][j] == '0') n_zero++;
      if (matrix_[i][j] == '1') n_one++;
    }
  }  
  return (n_one / (n_zero + n_one)) * 100.0;
}

// input & output stream operator
std::istream &operator>>(std::istream& is, Matrix& matrix) {
  int m = 0, n = 0;
  char value = '0';
  is >> m;
  is >> n;
  matrix.set_n_row(m);
  matrix.set_n_col(n);
  std::vector<std::vector<char>> x(m, std::vector<char>(n, '0'));
  matrix.set_matrix(x);
  for (int i = 0; i < m; i++) {
    for (int j = 0; j < n; j++) {
      is >> value;
      switch (value) {
        case '0': matrix(i, j) = '0'; break;
        case '1': matrix(i, j) = '1'; break;
        case '3': 
          matrix(i, j) = '3'; 
          matrix.set_entry(Position(i, j));
          break;
        case '4': 
          matrix(i, j) = '4'; 
          matrix.set_exit(Position(i , j));
          break;
        default: throw BadArgs(); break;
      }
    }
  }
  matrix.set_one_proportion(matrix.calculate_one_proportion());
  return is;
}

std::ostream &operator<<(std::ostream& os, const Matrix& matrix) {
  for (int i = 0; i < matrix.get_n_row(); i++) {
    for (int j = 0; j < matrix.get_n_col(); j++) {
      os << matrix(i, j) << " ";
    }
    os << "\n";
  }
  return os;
}
