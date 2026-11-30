/** Advanced Algorithms and Data Structures 2024-2025
 * Year: 2nd
 * Lab 3: big number calculator
 * Author: Cristhian Adoney Cruz Delgado
 * Email: alu0101648293@ull.edu.es
 * Date: 11/3/2025
 * File BigUnsigned.h: template implementation file.
 */

#ifndef BIGUNSIGNED_H_
#define BIGUNSIGNED_H_

#include <vector>

#include "BigNumber.h"

template <unsigned char Base>
class BigUnsigned;

template <unsigned char B>
std::istream& operator>>(std::istream&, BigUnsigned<B>&);
template <unsigned char B>
std::ostream& operator<<(std::ostream&, const BigUnsigned<B>&);

template <unsigned char B>
bool operator==(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
bool operator==(const BigUnsigned<B>&, unsigned);
template <unsigned char B>
bool operator<(const BigUnsigned<B>&, const BigUnsigned<B>&);

template <unsigned char B>
BigUnsigned<B> operator+(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator-(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator*(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator/(const BigUnsigned<B>&, const BigUnsigned<B>&);
template <unsigned char B>
BigUnsigned<B> operator%(const BigUnsigned<B>&, const BigUnsigned<B>&);

template <unsigned char Base>
class BigUnsigned : public BigNumber<Base> {
 public:
  BigUnsigned(unsigned n = 0);
  BigUnsigned(const unsigned char*);
  BigUnsigned(const BigUnsigned<Base>&);

  operator BigUnsigned<Base>() const;
  operator BigInteger<Base>() const;
  operator BigRational<Base>() const;

  BigUnsigned<Base>& operator=(const BigUnsigned<Base>&);

  friend std::istream& operator>> <>(std::istream&, BigUnsigned<Base>&);
  friend std::ostream& operator<< <>(std::ostream&, const BigUnsigned<Base>&);

  friend bool operator== <>(const BigUnsigned<Base>&, const BigUnsigned<Base>&);
  friend bool operator== <>(const BigUnsigned<Base>&, unsigned);
  friend bool operator< <>(const BigUnsigned<Base>&, const BigUnsigned<Base>&);

  BigUnsigned<Base>& operator++();
  BigUnsigned<Base> operator++(int);
  BigUnsigned<Base>& operator--();
  BigUnsigned<Base> operator--(int);

  friend BigUnsigned<Base> operator+ <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator- <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator* <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator/ <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);
  friend BigUnsigned<Base> operator% <>(const BigUnsigned<Base>&,  //
                                        const BigUnsigned<Base>&);

  BigNumber<Base>& add(const BigNumber<Base>&) const;
  BigNumber<Base>& subtract(const BigNumber<Base>&) const;
  BigNumber<Base>& multiply(const BigNumber<Base>&) const;
  BigNumber<Base>& divide(const BigNumber<Base>&) const;

 protected:
  std::istream& read(std::istream&);
  std::ostream& write(std::ostream&) const;

 private:
  std::vector<unsigned char> vector_big_unsigned_;
};

// Constructors
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(unsigned nosigned) {
  if (nosigned == 0) {
    vector_big_unsigned_.resize(1, 0);
  }
  while (nosigned > 0) {
    vector_big_unsigned_.push_back(nosigned % Base);
    nosigned /= Base;
  }
}

template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const unsigned char* array) {
  if (!array) {
    throw BigNumberBadDigit();
  }
  while (*array == '0') {
    array++;
    if (*array == '\0') {
      vector_big_unsigned_.resize(1, 0);
    }
  }
  while (*array != '\0') {
    if (std::isdigit(*array) && (*array - '0') >= Base) {
      throw BigNumberBadDigit();
    } else if (!std::isdigit(*array) && (*array - 'A' + 10) >= Base) {
      throw BigNumberBadDigit();
    }
    // take the value of the digit
    unsigned char value;
    if (std::isdigit(*array)) {
      value = *array - '0';
    } else {
      value = *array - 'A' + 10;
    }
    // add from the first digit to the last
    vector_big_unsigned_.insert(vector_big_unsigned_.begin(), value);
    array++;
  }
}

// Copy:
template <unsigned char Base>
BigUnsigned<Base>::BigUnsigned(const BigUnsigned<Base>& other) {
  vector_big_unsigned_ = other.vector_big_unsigned_;
}

// Type conversion
template <unsigned char Base>
BigUnsigned<Base>::operator BigUnsigned<Base>() const {
  return *this;
}

template <unsigned char Base>
BigUnsigned<Base>::operator BigInteger<Base>() const {
  return BigInteger<Base>(*this);
}

template <unsigned char Base>
BigUnsigned<Base>::operator BigRational<Base>() const {
  return BigRational<Base>(BigInteger<Base>(*this));
}

// Overloads
// Assignment operator:
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator=(
    const BigUnsigned<Base>& other) {
  if (this != &other) {
    vector_big_unsigned_ = other.vector_big_unsigned_;
  }
  return *this;
}

// Stream extraction and insertion operators:
template <unsigned char Base>
std::istream& BigUnsigned<Base>::read(std::istream& is) {
  is >> *this;
  return is;
}

template <unsigned char Base>
std::ostream& BigUnsigned<Base>::write(std::ostream& os) const {
  os << *this;
  return os;
}

template <unsigned char Base>
std::istream& operator>>(std::istream& is, BigUnsigned<Base>& big_unsigned) {
  // std::string reserves the memory needed
  std::string symbols;
  is >> symbols;
  const unsigned char* kSymbols =
      reinterpret_cast<const unsigned char*>(symbols.c_str());
  big_unsigned = BigUnsigned<Base>(kSymbols);
  return is;
}

template <unsigned char Base>
std::ostream& operator<<(std::ostream& os,
                         const BigUnsigned<Base>& big_unsigned) {
  for (size_t i = big_unsigned.vector_big_unsigned_.size(); 0 < i; i--) {
    unsigned char symbol, value = big_unsigned.vector_big_unsigned_[i - 1];
    if (value < 10) {
      symbol = value + '0';
    } else {
      symbol = value + 'A' - 10;
    }
    os << symbol;
  }
  return os;
}

// Comparison operators:
template <unsigned char Base>
bool operator==(const BigUnsigned<Base>& obj, const BigUnsigned<Base>& other) {
  return obj.vector_big_unsigned_ == other.vector_big_unsigned_;
}

template <unsigned char Base>
bool operator==(const BigUnsigned<Base>& obj, unsigned nosigned) {
  return obj == BigUnsigned<Base>(nosigned);
}

template <unsigned char Base>
bool operator<(const BigUnsigned<Base>& obj, const BigUnsigned<Base>& other) {
  // compare the vector sizes
  size_t obj_sz = obj.vector_big_unsigned_.size(),
         other_sz = other.vector_big_unsigned_.size();
  if (obj_sz != other_sz) {
    return obj_sz < other_sz;
  }
  // compare the digits
  for (size_t i = obj_sz; 0 < i; i--) {
    if (obj.vector_big_unsigned_[i - 1] != other.vector_big_unsigned_[i - 1]) {
      return obj.vector_big_unsigned_[i - 1] <
             other.vector_big_unsigned_[i - 1];
    }
  }
  return false;
}

// Increment and decrement operators:
template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator++() {
  BigUnsigned<Base> increment = BigUnsigned<Base>(1);
  *this = *this + increment;
  return *this;
}

template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator++(int) {
  BigUnsigned<Base> increment = BigUnsigned<Base>(1), tmp = *this;
  *this = *this + increment;
  return tmp;
}

template <unsigned char Base>
BigUnsigned<Base>& BigUnsigned<Base>::operator--() {
  BigUnsigned<Base> decrement = BigUnsigned<Base>(1);
  *this = *this - decrement;
  return *this;
}

template <unsigned char Base>
BigUnsigned<Base> BigUnsigned<Base>::operator--(int) {
  BigUnsigned<Base> decrement = BigUnsigned<Base>(1), tmp = *this;
  *this = *this - decrement;
  return tmp;
}

// Global arithmetic operators:
template <unsigned char Base>
BigUnsigned<Base> operator+(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  if (obj == 0) {
    return other;
  } else if (other == 0) {
    return obj;
  }
  // size of the number the addition yields
  size_t obj_sz = obj.vector_big_unsigned_.size(),
         other_sz = other.vector_big_unsigned_.size();
  size_t max_sz = (obj_sz < other_sz) ? other_sz : obj_sz;
  BigUnsigned<Base> result{};
  result.vector_big_unsigned_.resize(max_sz, 0);
  unsigned char value1 = 0, value2 = 0, carry = 0, sum = 0;
  for (size_t i = 0; i < max_sz; i++) {
    // past the end of the shorter number, add 0
    value1 = (i < obj_sz) ? obj.vector_big_unsigned_[i] : 0;
    value2 = (i < other_sz) ? other.vector_big_unsigned_[i] : 0;
    sum = value1 + value2 + carry;
    if (sum >= Base) {
      result.vector_big_unsigned_[i] = sum % Base;
      carry = 1;
    } else {
      result.vector_big_unsigned_[i] = sum;
      carry = 0;
    }
  }
  if (carry == 1) {
    result.vector_big_unsigned_.push_back(carry);
  }
  return result;
}

template <unsigned char Base>
BigUnsigned<Base> operator-(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  if (obj < other) {
    throw BigNumberInvalidOperation();
  }
  if (obj == other) {
    return BigUnsigned<Base>();
  }
  // size of the number the subtraction yields
  size_t other_sz = other.vector_big_unsigned_.size();
  size_t max_sz = obj.vector_big_unsigned_.size();
  BigUnsigned<Base> result{};
  result.vector_big_unsigned_.resize(max_sz, 0);
  unsigned char value1 = 0, value2 = 0, borrow = 0;
  for (size_t i = 0; i < max_sz; i++) {
    value1 = obj.vector_big_unsigned_[i];
    // past the end of the shorter number, subtract 0
    value2 = (i < other_sz) ? other.vector_big_unsigned_[i] : 0;
    // subtract without producing negative digits
    if (value1 < value2 + borrow) {
      result.vector_big_unsigned_[i] = value1 + Base - borrow - value2;
      borrow = 1;
    } else {
      result.vector_big_unsigned_[i] = value1 - borrow - value2;
      borrow = 0;
    }
  }
  // Drop leading zeros until a valid digit appears
  for (size_t i = result.vector_big_unsigned_.size(); 0 < i; i--) {
    if (result.vector_big_unsigned_[i - 1] == 0) {
      result.vector_big_unsigned_.pop_back();
    } else {
      break;
    }
  }
  return result;
}

template <unsigned char Base>
BigUnsigned<Base> operator*(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  if (obj == 0 || other == 0) {
    return BigUnsigned<Base>();
  } else if (obj == 1) {
    return other;
  } else if (other == 1) {
    return obj;
  }
  BigUnsigned<Base> min_sz{}, max_sz{}, result{};
  if (obj < other) {
    min_sz = obj;
    max_sz = other;
  } else {
    min_sz = other;
    max_sz = obj;
  }
  for (BigUnsigned<Base> i = BigUnsigned<Base>(); i < min_sz; i++) {
    result = result + max_sz;
  }
  return result;
}

template <unsigned char Base>
BigUnsigned<Base> operator/(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  if (other == 0) {
    throw BigNumberDivisionByZero();
  } else if (obj == other) {
    return BigUnsigned<Base>(1);
  } else if (other == 1) {
    return obj;
  }
  BigUnsigned<Base> result{}, dividend = obj;
  while (other < dividend || other == dividend) {
    dividend = dividend - other;
    result++;
  }
  return result;
}

template <unsigned char Base>
BigUnsigned<Base> operator%(const BigUnsigned<Base>& obj,
                            const BigUnsigned<Base>& other) {
  if (other == 0) {
    throw BigNumberDivisionByZero();
  } else if (obj == other || other == 1) {
    return BigUnsigned<Base>();
  }
  BigUnsigned<Base> result = obj;
  while (other < result || other == result) {
    result = result - other;
  }
  return result;
}

// Arithmetic operators for BigNumber
template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::add(const BigNumber<Base>& other) const {
  return *(new BigUnsigned<Base>(*this + (BigUnsigned<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::subtract(
    const BigNumber<Base>& other) const {
  return *(new BigUnsigned<Base>(*this - (BigUnsigned<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::multiply(
    const BigNumber<Base>& other) const {
  return *(new BigUnsigned<Base>(*this * (BigUnsigned<Base>)other));
}

template <unsigned char Base>
BigNumber<Base>& BigUnsigned<Base>::divide(const BigNumber<Base>& other) const {
  return *(new BigUnsigned<Base>(*this / (BigUnsigned<Base>)other));
}

#endif