#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <cstddef>

namespace nosov
{
  struct FixedStorage
  {
    static constexpr std::size_t capacity = 10000;
    int values[capacity];
    int* rows[capacity];
  };

  struct Matrix
  {
    Matrix(const int* d, std::size_t n, std::size_t m);
    Matrix(FixedStorage& storage, std::size_t n, std::size_t m);
    ~Matrix();
    Matrix(const Matrix& other);
    Matrix(Matrix&& other) noexcept;
    Matrix& operator=(const Matrix& other);
    Matrix& operator=(Matrix&& other) noexcept;

    std::size_t rows() const;
    std::size_t cols() const;
    int get(std::size_t row, std::size_t col) const;
    void set(std::size_t row, std::size_t col, int value);

    Matrix& operator+=(const Matrix& other);
    Matrix& operator-=(const Matrix& other);
    Matrix& operator*=(int k);
    Matrix& operator*=(const Matrix& other);

  private:
    std::size_t n_;
    std::size_t m_;
    int** data_;
    bool owns_data_;
    void clear() noexcept;
  };

  int checkedInt(long long value);
  std::size_t findSeriesColumn(const Matrix& matrix);
  void fillIncreasingWave(Matrix& matrix);
}

#endif
