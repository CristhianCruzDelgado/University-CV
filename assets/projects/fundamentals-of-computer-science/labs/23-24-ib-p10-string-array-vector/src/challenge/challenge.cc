#include <algorithm>
#include <iostream>
#include <vector>

void AddPolynomials(const std::vector<int>&, const std::vector<int>&);

int main() {
  std::vector<int> vector1 = { 3, 2, 1 };
  std::vector<int> vector2 = { 0, 5, 4 };
  AddPolynomials(vector1, vector2);
  return 0;
}

// Each vector holds the coefficients of a polynomial, from degree 0 upwards.
// The sum has as many terms as the longer polynomial.
void AddPolynomials(const std::vector<int>& v1, const std::vector<int>& v2) {
  std::vector<int> pol(std::max(v1.size(), v2.size()), 0);
  for (size_t i = 0; i < v1.size(); i++) {
    pol[i] += v1[i];
  }
  for (size_t i = 0; i < v2.size(); i++) {
    pol[i] += v2[i];
  }
  for (size_t z = 0; z < pol.size(); z++) {
    std::cout << pol[z] << " ";
  }
  std::cout << "\n";
}
