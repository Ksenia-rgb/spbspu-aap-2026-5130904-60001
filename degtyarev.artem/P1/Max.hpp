#ifndef MAX_HPP
#define MAX_HPP

namespace degtyarev
{
  class Max
  {
  public:
    Max();
    void operator()(int val);
    int operator()() const;
    bool empty() const;
  private:
    int max_;
    bool has_max_;
  };
}

#endif
