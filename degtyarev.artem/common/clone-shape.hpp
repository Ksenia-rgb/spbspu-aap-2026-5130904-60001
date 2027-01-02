#ifndef CLONE_SHAPE_HPP
#define CLONE_SHAPE_HPP

#include <cstdlib>
#include <new>

#include <shape.hpp>

namespace degtyarev
{
  namespace detail
  {
    template< class T >
    Shape* cloneShape(const T& shape)
    {
      void* const memory = malloc(sizeof(T));
      if (memory == nullptr)
      {
        throw std::bad_alloc();
      }
      try
      {
        return new (memory) T(shape);
      }
      catch (...)
      {
        free(memory);
        throw;
      }
    }
  }
}

#endif
