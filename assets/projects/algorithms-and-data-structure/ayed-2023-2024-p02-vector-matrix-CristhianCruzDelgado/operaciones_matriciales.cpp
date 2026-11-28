// adds matrices
template<class T>
void 
matrix_t<T>::sum(const matrix_t<T>& D, const matrix_t<T>& E)
{
  assert(D.get_m() * D.get_n() == E.get_m() * E.get_n());
  matrix_t F(D.get_n(), D.get_m());
  resize(D.get_n(), D.get_m());
  for (int i = 0, i < get_m(), ++i) {
    for (int j = 0, j < get_n(), ++j) {
      at(i, j) = D(i, j) + E(i, j);
    }
  }
}

// subtracts matrices
template<class T>
void 
matrix_t<T>::subtract(const matrix_t<T>& D, const matrix_t<T>& E)
{
  assert(D.get_m() * D.get_n() == E.get_m() * E.get_n());
  matrix_t F(D.get_n(), D.get_m());
  resize(D.get_n(), D.get_m());
  for (int i = 0, i < get_m(), ++i) {
    for (int j = 0, j < get_n(), ++j) {
      at(i, j) = D(i, j) - E(i, j);
    }
  }
}

// main diagonal
template<class T>
void 
matrix_t<T>::main_diagonal(const matrix_t<T>& F)
{
  assert(F.get_m() == F.get_n());
  matrix_t<T> H(F.get_m(), F.get_n());
  resize(F.get_m(), F.get_n());
  for (int i = 0, j = get_m(), i < get_m(), ++i, --j)
  {
    at(i, j) = F(i, j);
  }
}