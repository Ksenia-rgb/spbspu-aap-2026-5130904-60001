#ifndef COMPOSITE_FIGURE_HPP
#define COMPOSITE_FIGURE_HPP
#include "base-types.hpp"
#include "geo_figures.hpp"

namespace manokhin
{
  class CompositeFigure
  {
  public:
    CompositeFigure();
    CompositeFigure(size_t, Shape **);

    ~CompositeFigure();

    void clear();

    CompositeFigure(const CompositeFigure &);
    CompositeFigure &operator=(const CompositeFigure &);

    CompositeFigure(CompositeFigure &&) noexcept;
    CompositeFigure &operator=(CompositeFigure &&) noexcept;

    void add(Shape *, size_t);
    void preappend(Shape *);
    void append(Shape *);

    Shape &at(size_t);
    Shape const &at(size_t) const;
    Shape &get(size_t) noexcept;
    Shape const &get(size_t) const noexcept;

    Shape &last();
    Shape const &last() const;
    Shape &first();
    Shape const &first() const;

    void remove(size_t) noexcept;

    void dropFirst() noexcept;
    void dropLast() noexcept;

    size_t size() const noexcept;
    Shape **data() const noexcept;

    bool empty() const noexcept;

  private:
    size_t size_;
    Shape **data_;
  };
}

#endif
