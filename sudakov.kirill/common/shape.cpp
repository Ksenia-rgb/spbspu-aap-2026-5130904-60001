#include "shape.hpp"
#include <cstddef>
#include <cstdlib>
#include <new>

namespace sudakov
{
  void* Shape::operator new(const size_t bytes)
  {
    void* const ptr = std::malloc(bytes);
    if (ptr == nullptr)
    {
      throw std::bad_alloc();
    }
    return ptr;
  }

  void Shape::operator delete(void* ptr) noexcept
  {
    std::free(ptr);
  }
}
