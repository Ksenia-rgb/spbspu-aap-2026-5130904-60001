#include <iostream>
#include <iomanip>
#include <algorithm>
#include <stdexcept>
#include <cmath>

namespace efremenko
{
  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    double width;
    double height;
    point_t pos;
  };

  class Shape
  {
  public:
    virtual ~Shape() = default;
    virtual double getArea() const = 0;
    virtual rectangle_t getFrameRect() const = 0;
    virtual void move(double dx, double dy) = 0;
    virtual void move(const point_t &pos) = 0;
    virtual void scale(double coefficient) = 0;
  };

  class Rectangle : public Shape
  {
  public:
    Rectangle(double width, double height, const point_t &pos)
    {
      if (width <= 0.0 || height <= 0.0)
      {
        throw std::invalid_argument("Rectangle dimensions must be positive");
      }
      rect_.width = width;
      rect_.height = height;
      rect_.pos = pos;
    }

    double getArea() const override
    {
      return rect_.width * rect_.height;
    }

    rectangle_t getFrameRect() const override
    {
      return rect_;
    }

    void move(double dx, double dy) override
    {
      rect_.pos.x += dx;
      rect_.pos.y += dy;
    }

    void move(const point_t &pos) override
    {
      rect_.pos = pos;
    }

    void scale(double coefficient) override
    {
      if (coefficient <= 0.0)
      {
        throw std::invalid_argument("Scale coefficient must be positive");
      }
      rect_.width *= coefficient;
      rect_.height *= coefficient;
    }

  private:
    rectangle_t rect_;
  };

  class Triangle : public Shape
  {
  public:
    Triangle(const point_t &p1, const point_t &p2, const point_t &p3)
      : p1_(p1), p2_(p2), p3_(p3)
    {
      center_.x = (p1.x + p2.x + p3.x) / 3.0;
      center_.y = (p1.y + p2.y + p3.y) / 3.0;
    }

    double getArea() const override
    {
      return std::abs((p2_.x - p1_.x) * (p3_.y - p1_.y) - (p3_.x - p1_.x) * (p2_.y - p1_.y)) / 2.0;
    }

    rectangle_t getFrameRect() const override
    {
      const double min_x = std::min({p1_.x, p2_.x, p3_.x});
      const double max_x = std::max({p1_.x, p2_.x, p3_.x});
      const double min_y = std::min({p1_.y, p2_.y, p3_.y});
      const double max_y = std::max({p1_.y, p2_.y, p3_.y});

      rectangle_t frame;
      frame.width = max_x - min_x;
      frame.height = max_y - min_y;
      frame.pos.x = min_x + frame.width / 2.0;
      frame.pos.y = min_y + frame.height / 2.0;
      return frame;
    }

    void move(double dx, double dy) override
    {
      p1_.x += dx; p1_.y += dy;
      p2_.x += dx; p2_.y += dy;
      p3_.x += dx; p3_.y += dy;
      center_.x += dx; center_.y += dy;
    }

    void move(const point_t &pos) override
    {
      const double dx = pos.x - center_.x;
      const double dy = pos.y - center_.y;
      move(dx, dy);
    }

    void scale(double coefficient) override
    {
      if (coefficient <= 0.0)
      {
        throw std::invalid_argument("Scale coefficient must be positive");
      }
      p1_.x = center_.x + (p1_.x - center_.x) * coefficient;
      p1_.y = center_.y + (p1_.y - center_.y) * coefficient;
      p2_.x = center_.x + (p2_.x - center_.x) * coefficient;
      p2_.y = center_.y + (p2_.y - center_.y) * coefficient;
      p3_.x = center_.x + (p3_.x - center_.x) * coefficient;
      p3_.y = center_.y + (p3_.y - center_.y) * coefficient;
    }

  private:
    point_t p1_;
    point_t p2_;
    point_t p3_;
    point_t center_;
  };

  class Concave : public Shape
  {
  public:
    Concave(const point_t &p1, const point_t &p2, const point_t &p3, const point_t &p4)
    {
      p_[0] = p1;
      p_[1] = p2;
      p_[2] = p3;
      p_[3] = p4;

      double cp[4];
      for (int i = 0; i < 4; ++i)
      {
        cp[i] = (p_[(i + 1) % 4].x - p_[i].x) * (p_[(i + 2) % 4].y - p_[(i + 1) % 4].y)
              - (p_[(i + 1) % 4].y - p_[i].y) * (p_[(i + 2) % 4].x - p_[(i + 1) % 4].x);
      }

      int pos_count = 0;
      for (int i = 0; i < 4; ++i)
      {
        if (cp[i] > 0.0)
        {
          pos_count++;
        }
      }

      int odd_index = -1;
      if (pos_count == 1)
      {
        for (int i = 0; i < 4; ++i)
        {
          if (cp[i] > 0.0)
          {
            odd_index = i;
            break;
          }
        }
      }
      else if (pos_count == 3)
      {
        for (int i = 0; i < 4; ++i)
        {
          if (cp[i] < 0.0)
          {
            odd_index = i;
            break;
          }
        }
      }

      if (odd_index == -1)
      {
        throw std::invalid_argument("Not a valid concave quadrilateral");
      }

      center_ = p_[(odd_index + 1) % 4];
    }

    double getArea() const override
    {
      const double a1 = 0.5 * std::abs((p_[1].x - p_[0].x) * (p_[2].y - p_[0].y) 
                     - (p_[2].x - p_[0].x) * (p_[1].y - p_[0].y));
      const double a2 = 0.5 * std::abs((p_[2].x - p_[0].x) * (p_[3].y - p_[0].y) 
                     - (p_[3].x - p_[0].x) * (p_[2].y - p_[0].y));
      return a1 + a2;
    }

    rectangle_t getFrameRect() const override
    {
      const double min_x = std::min({p_[0].x, p_[1].x, p_[2].x, p_[3].x});
      const double max_x = std::max({p_[0].x, p_[1].x, p_[2].x, p_[3].x});
      const double min_y = std::min({p_[0].y, p_[1].y, p_[2].y, p_[3].y});
      const double max_y = std::max({p_[0].y, p_[1].y, p_[2].y, p_[3].y});

      rectangle_t frame;
      frame.width = max_x - min_x;
      frame.height = max_y - min_y;
      frame.pos.x = min_x + frame.width / 2.0;
      frame.pos.y = min_y + frame.height / 2.0;
      return frame;
    }

    void move(double dx, double dy) override
    {
      for (int i = 0; i < 4; ++i)
      {
        p_[i].x += dx;
        p_[i].y += dy;
      }
      center_.x += dx;
      center_.y += dy;
    }

    void move(const point_t &pos) override
    {
      const double dx = pos.x - center_.x;
      const double dy = pos.y - center_.y;
      move(dx, dy);
    }

    void scale(double coefficient) override
    {
      if (coefficient <= 0.0)
      {
        throw std::invalid_argument("Scale coefficient must be positive");
      }
      for (int i = 0; i < 4; ++i)
      {
        p_[i].x = center_.x + (p_[i].x - center_.x) * coefficient;
        p_[i].y = center_.y + (p_[i].y - center_.y) * coefficient;
      }
    }

  private:
    point_t p_[4];
    point_t center_;
  };

  void printShapeInfo(const Shape *shape)
  {
    const rectangle_t frame = shape->getFrameRect();
    std::cout << "Area: " << shape->getArea() << "\n";
    std::cout << "Frame: (" << frame.pos.x << ", " << frame.pos.y 
              << ", " << frame.width << ", " << frame.height << ")\n";
  }

  void printOverallInfo(Shape **shapes, std::size_t count)
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < count; ++i)
    {
      total_area += shapes[i]->getArea();
    }

    rectangle_t first_frame = shapes[0]->getFrameRect();
    double min_x = first_frame.pos.x - first_frame.width / 2.0;
    double max_x = first_frame.pos.x + first_frame.width / 2.0;
    double min_y = first_frame.pos.y - first_frame.height / 2.0;
    double max_y = first_frame.pos.y + first_frame.height / 2.0;

    for (std::size_t i = 1; i < count; ++i)
    {
      const rectangle_t frame = shapes[i]->getFrameRect();
      min_x = std::min(min_x, frame.pos.x - frame.width / 2.0);
      max_x = std::max(max_x, frame.pos.x + frame.width / 2.0);
      min_y = std::min(min_y, frame.pos.y - frame.height / 2.0);
      max_y = std::max(max_y, frame.pos.y + frame.height / 2.0);
    }

    const double overall_width = max_x - min_x;
    const double overall_height = max_y - min_y;
    const point_t overall_pos = { min_x + overall_width / 2.0, min_y + overall_height / 2.0 };

    std::cout << "Total area: " << total_area << "\n";
    std::cout << "Overall frame: (" << overall_pos.x << ", " << overall_pos.y 
              << ", " << overall_width << ", " << overall_height << ")\n";
  }

  void scaleAll(Shape **shapes, std::size_t count, const point_t &p, double k)
  {
    for (std::size_t i = 0; i < count; ++i)
    {
      const point_t c = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      shapes[i]->scale(k);
      shapes[i]->move((c.x - p.x) * k, (c.y - p.y) * k);
    }
  }
}

int main()
{
  using namespace efremenko;

  const point_t p1 = {0.0, 0.0};
  const point_t p2 = {4.0, 0.0};
  const point_t p3 = {0.0, 3.0};

  Shape *shapes[3];
  shapes[0] = new Rectangle(4.0, 2.0, {2.0, 1.0});
  shapes[1] = new Triangle(p1, p2, p3);
  shapes[2] = new Concave({0.0, 0.0}, {3.0, 0.0}, {1.0, 1.0}, {0.0, 3.0});

  std::cout << "Before scaling:\n";
  for (int i = 0; i < 3; ++i)
  {
    printShapeInfo(shapes[i]);
  }
  printOverallInfo(shapes, 3);

  point_t scale_point;
  double k;
  std::cout << "Enter scaling point (x y) and coefficient (k): ";
  
  if (!(std::cin >> scale_point.x >> scale_point.y >> k))
  {
    std::cerr << "Invalid input parameters\n";
    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }
  
  if (k <= 0.0)
  {
    std::cerr << "Scale coefficient must be positive\n";
    for (int i = 0; i < 3; ++i)
    {
      delete shapes[i];
    }
    return 1;
  }

  scaleAll(shapes, 3, scale_point, k);

  std::cout << "\nAfter scaling:\n";
  for (int i = 0; i < 3; ++i)
  {
    printShapeInfo(shapes[i]);
  }
  printOverallInfo(shapes, 3);

  for (int i = 0; i < 3; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
