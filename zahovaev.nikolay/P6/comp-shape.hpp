#ifndef COMP_SHAPE_HPP_FILE
#define COMP_SHAPE_HPP_FILE

class CompShape
{
public:
  CompShape();
  CompShape(const CompShape& rhs);
  CompShape(CompShape&& rhs) noexcept;
  CompShape& operator=(const CompShape& rhs);
  CompShape& operator=(CompShape&& rhs) noexcept;
  ~CompShape() noexcept;
  
  void append(Shape* fig);
  void preappend(Shape* fig);

  void add(Shape* fig size_t id);

  Shape& first();
  const Shape& first() const;

  Shape& last();
  const Shape& last() const;

  
  Shape& at(size_t id);
  const Shape& at(size_t id) const;

  Shape& get(size_t id) noexcept;
  const Shape& get(size_t id) const noexcept;

  void remove(size_t id) noexcept;
  void removeSafety(size_t id);

  void dropFirst(size_t id) noexcept;
  void dropFirstSafety(size_t id);

  void dropLast(size_t id) noexcept;
  void dropLastSafety(size_t id);

  void clear() noexcept;
  
  size_t size() const noexcept;
  size_t capacity() const noexcept;
  bool empty() const noexcept;
  
  CompShape reserve(size_t new_cap) const;
  CompShape shrink();
private:
  Shape** figurs_;
  size_t size_;
  size_t capacity_;
}

#endif
