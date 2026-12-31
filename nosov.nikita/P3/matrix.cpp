#include "matrix.hpp"
#include <cstddef>
#include <limits>
#include <stdexcept>
#include <utility>

namespace nosov
{
  int checkedInt(long long value)
  {
    if (value < std::numeric_limits< int >::min() || value > std::numeric_limits< int >::max())
    {
      throw std::overflow_error("Integer overflow");
    }
    return static_cast< int >(value);
  }
}

nosov::Matrix::Matrix(const int* d, std::size_t n, std::size_t m):
  n_(n),
  m_(m),
  data_(nullptr),
  owns_data_(true)
{
  if (n_ == 0 || m_ == 0)
  {
    return;
  }
  if (n_ > std::numeric_limits< std::size_t >::max() / m_)
  {
    throw std::length_error("Matrix is too big");
  }
  data_ = new int*[n_]();
  try
  {
    for (std::size_t i = 0; i < n_; ++i)
    {
      data_[i] = new int[m_]();
      if (d != nullptr)
      {
        for (std::size_t j = 0; j < m_; ++j)
        {
          data_[i][j] = d[i * m_ + j];
        }
      }
    }
  }
  catch (...)
  {
    clear();
    throw;
  }
}

nosov::Matrix::Matrix(FixedStorage& storage, std::size_t n, std::size_t m):
  n_(n),
  m_(m),
  data_(storage.rows),
  owns_data_(false)
{
  if (m_ != 0 && n_ > FixedStorage::capacity / m_)
  {
    throw std::length_error("Matrix is too big");
  }
  for (std::size_t i = 0; i < n_ && m_ != 0; ++i)
  {
    data_[i] = storage.values + i * m_;
  }
}

void nosov::Matrix::clear() noexcept
{
  if (owns_data_ && data_ != nullptr)
  {
    for (std::size_t i = 0; i < n_; ++i)
    {
      delete[] data_[i];
    }
    delete[] data_;
  }
  data_ = nullptr;
  n_ = 0;
  m_ = 0;
}

nosov::Matrix::~Matrix()
{
  clear();
}

nosov::Matrix::Matrix(const Matrix& other):
  Matrix(nullptr, other.n_, other.m_)
{
  if (m_ == 0)
  {
    return;
  }
  for (std::size_t i = 0; i < n_; ++i)
  {
    for (std::size_t j = 0; j < m_; ++j)
    {
      data_[i][j] = other.data_[i][j];
    }
  }
}

nosov::Matrix::Matrix(Matrix&& other) noexcept:
  n_(other.n_),
  m_(other.m_),
  data_(other.data_),
  owns_data_(other.owns_data_)
{
  other.n_ = 0;
  other.m_ = 0;
  other.data_ = nullptr;
}

nosov::Matrix& nosov::Matrix::operator=(const Matrix& other)
{
  if (this != &other)
  {
    Matrix copy(other);
    *this = std::move(copy);
  }
  return *this;
}

nosov::Matrix& nosov::Matrix::operator=(Matrix&& other) noexcept
{
  if (this != &other)
  {
    clear();
    n_ = other.n_;
    m_ = other.m_;
    data_ = other.data_;
    owns_data_ = other.owns_data_;
    other.n_ = 0;
    other.m_ = 0;
    other.data_ = nullptr;
  }
  return *this;
}

std::size_t nosov::Matrix::rows() const
{
  return n_;
}

std::size_t nosov::Matrix::cols() const
{
  return m_;
}

int nosov::Matrix::get(std::size_t row, std::size_t col) const
{
  if (row >= n_ || col >= m_)
  {
    throw std::out_of_range("Wrong index");
  }
  return data_[row][col];
}

void nosov::Matrix::set(std::size_t row, std::size_t col, int value)
{
  if (row >= n_ || col >= m_)
  {
    throw std::out_of_range("Wrong index");
  }
  data_[row][col] = value;
}

nosov::Matrix& nosov::Matrix::operator+=(const Matrix& other)
{
  if (n_ != other.n_ || m_ != other.m_)
  {
    throw std::invalid_argument("Different matrix sizes");
  }
  Matrix result(nullptr, n_, m_);
  for (std::size_t i = 0; i < n_ && m_ != 0; ++i)
  {
    for (std::size_t j = 0; j < m_; ++j)
    {
      const long long value = data_[i][j];
      result.data_[i][j] = checkedInt(value + other.data_[i][j]);
    }
  }
  *this = std::move(result);
  return *this;
}

nosov::Matrix& nosov::Matrix::operator-=(const Matrix& other)
{
  if (n_ != other.n_ || m_ != other.m_)
  {
    throw std::invalid_argument("Different matrix sizes");
  }
  Matrix result(nullptr, n_, m_);
  for (std::size_t i = 0; i < n_ && m_ != 0; ++i)
  {
    for (std::size_t j = 0; j < m_; ++j)
    {
      const long long value = data_[i][j];
      result.data_[i][j] = checkedInt(value - other.data_[i][j]);
    }
  }
  *this = std::move(result);
  return *this;
}

nosov::Matrix& nosov::Matrix::operator*=(int k)
{
  Matrix result(nullptr, n_, m_);
  for (std::size_t i = 0; i < n_ && m_ != 0; ++i)
  {
    for (std::size_t j = 0; j < m_; ++j)
    {
      const long long value = data_[i][j];
      result.data_[i][j] = checkedInt(value * k);
    }
  }
  *this = std::move(result);
  return *this;
}

nosov::Matrix& nosov::Matrix::operator*=(const Matrix& other)
{
  if (m_ != other.n_)
  {
    throw std::invalid_argument("Incompatible matrix sizes");
  }
  Matrix result(nullptr, n_, other.m_);
  for (std::size_t i = 0; i < n_ && other.m_ != 0; ++i)
  {
    for (std::size_t j = 0; j < other.m_; ++j)
    {
      int sum = 0;
      for (std::size_t k = 0; k < m_; ++k)
      {
        const long long value = data_[i][k];
        const int product = checkedInt(value * other.data_[k][j]);
        sum = checkedInt(static_cast< long long >(sum) + product);
      }
      result.data_[i][j] = sum;
    }
  }
  *this = std::move(result);
  return *this;
}
