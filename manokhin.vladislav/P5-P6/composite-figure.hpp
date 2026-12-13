#ifndef COMPOSITE_FIGURE
#define COMPOSITE_FIGURE
#include "base-types.hpp"
#include "geo_figures.hpp"

namespace manokhin {
  class CompositeFigure {
  public:
    CompositeFigure();
    explicit CompositeFigure(size_t);
    CompositeFigure(size_t, Shape **);

    ~CompositeFigure();

    void clear();

    CompositeFigure(const CompositeFigure & );
    CompositeFigure & operator=(const CompositeFigure & );

    CompositeFigure(CompositeFigure && ) noexcept;
    CompositeFigure & operator=(CompositeFigure && ) noexcept;

    void add(Shape *, const size_t);
    void preappend(Shape *);
    void append(Shape *);

    Shape & at(const size_t);
    Shape const & at(const size_t) const;
    Shape & get(const size_t) noexcept;
    Shape const & get(const size_t) const noexcept;

    Shape & last();
    Shape const & last() const;
    Shape & first();
    Shape const & first() const;

    void remove(const size_t) noexcept;

    void dropFirst() noexcept;
    void dropLast() noexcept;

    size_t size() const noexcept;
    Shape ** data() const noexcept;

    bool empty() const noexcept;

  private:
    size_t size_;
    Shape ** data_;
  };
}

#endif
