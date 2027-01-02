#include "composite-shape.hpp"
#include <stddef.h>
#include <cstdlib>
#include <ostream>
#include <limits>
#include <memory>
#include <new>
#include <stdexcept>
#include <utility>
#include <base-types.hpp>
#include <shape.hpp>

grebenshchikov::CompositeShape::CompositeShape() noexcept:
  shapes_(nullptr),
  size_(0)
{}

grebenshchikov::CompositeShape::CompositeShape(const CompositeShape& other):
  CompositeShape()
{
  for (size_t i = 0; i < other.size(); ++i)
  {
    append(other.get(i));
  }
}

grebenshchikov::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(std::exchange(other.shapes_, nullptr)),
  size_(std::exchange(other.size_, 0))
{}

grebenshchikov::CompositeShape::~CompositeShape()
{
  clear();
}

grebenshchikov::CompositeShape& grebenshchikov::CompositeShape::operator=(const CompositeShape& other)
{
  if (this != &other)
  {
    CompositeShape copy(other);
    swap(copy);
  }
  return *this;
}

grebenshchikov::CompositeShape& grebenshchikov::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  if (this != &other)
  {
    CompositeShape moved(std::move(other));
    swap(moved);
  }
  return *this;
}

void grebenshchikov::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
}

void grebenshchikov::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid insertion index");
  }
  if (size_ >= std::numeric_limits< size_t >::max() / sizeof(Shape*))
  {
    throw std::bad_alloc();
  }
  std::unique_ptr< Shape > copy(shape.clone());
  Shape** const expanded = static_cast< Shape** >(std::malloc((size_ + 1) * sizeof(Shape*)));
  if (!expanded)
  {
    throw std::bad_alloc();
  }
  for (size_t i = 0; i < index; ++i)
  {
    expanded[i] = shapes_[i];
  }
  expanded[index] = copy.release();
  for (size_t i = index; i < size_; ++i)
  {
    expanded[i + 1] = shapes_[i];
  }
  std::free(shapes_);
  shapes_ = expanded;
  ++size_;
}

void grebenshchikov::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void grebenshchikov::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

grebenshchikov::Shape& grebenshchikov::CompositeShape::first()
{
  return at(0);
}

grebenshchikov::Shape& grebenshchikov::CompositeShape::last()
{
  return at(size_ - 1);
}

grebenshchikov::Shape& grebenshchikov::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

grebenshchikov::Shape& grebenshchikov::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const grebenshchikov::Shape& grebenshchikov::CompositeShape::first() const
{
  return at(0);
}

const grebenshchikov::Shape& grebenshchikov::CompositeShape::last() const
{
  return at(size_ - 1);
}

const grebenshchikov::Shape& grebenshchikov::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid shape index");
  }
  return get(index);
}

const grebenshchikov::Shape& grebenshchikov::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

void grebenshchikov::CompositeShape::remove(size_t index)
{
  delete &at(index);
  for (size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
}

void grebenshchikov::CompositeShape::dropFirst()
{
  remove(0);
}

void grebenshchikov::CompositeShape::dropLast()
{
  remove(size_ - 1);
}

void grebenshchikov::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  std::free(shapes_);
  shapes_ = nullptr;
  size_ = 0;
}

size_t grebenshchikov::CompositeShape::size() const noexcept
{
  return size_;
}

bool grebenshchikov::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

std::ostream& grebenshchikov::print(std::ostream& out, const CompositeShape& shapes)
{
  constexpr double half = 0.5;
  double total_area = 0.0;

  if (shapes.empty())
  {
    return out << "0\n0 0 0 0";
  }
  const rectangle_t frame = shapes.first().getFrameRect();
  double left = frame.pos.x - frame.width * half;
  double right = frame.pos.x + frame.width * half;
  double bottom = frame.pos.y - frame.height * half;
  double top = frame.pos.y + frame.height * half;

  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const double area = shapes.get(i).getArea();
    const rectangle_t frame_rect = shapes.get(i).getFrameRect();

    const double current_left = frame_rect.pos.x - frame_rect.width * half;
    const double current_right = frame_rect.pos.x + frame_rect.width * half;
    const double current_bottom = frame_rect.pos.y - frame_rect.height * half;
    const double current_top = frame_rect.pos.y + frame_rect.height * half;

    if (current_left < left)
    {
      left = current_left;
    }
    if (current_right > right)
    {
      right = current_right;
    }
    if (current_top > top)
    {
      top = current_top;
    }
    if (current_bottom < bottom)
    {
      bottom = current_bottom;
    }

    out << area << ' ' << frame_rect.height << ' ' << frame_rect.width << ' ' << frame_rect.pos.x << ' '
        << frame_rect.pos.y << '\n';
    total_area += area;
  }

  const point_t total_center{(left + right) * half, (bottom + top) * half};
  const double total_width = right - left;
  const double total_height = top - bottom;

  out << total_area << '\n';
  return out << total_height << ' ' << total_width << ' ' << total_center.x << ' ' << total_center.y;
}

void grebenshchikov::scale(CompositeShape& shapes, point_t pos, double factor)
{
  for (size_t i = 0; i < shapes.size(); ++i)
  {
    const point_t old_center = shapes.get(i).getFrameRect().pos;
    const point_t new_center{pos.x + (old_center.x - pos.x) * factor, pos.y + (old_center.y - pos.y) * factor};

    shapes.get(i).scale(factor);
    shapes.get(i).move(new_center);
  }
}
