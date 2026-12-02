#include <cstddef>
#include <cassert>

namespace paint {
struct p_t { int x, y; };
struct IDraw {
  virtual p_t begin() const = 0;
  virtual p_t next(p_t curr) const = 0;
  virtual ~IDraw() = default;
};
bool operator!=(p_t, p_t);
bool operator==(p_t, p_t);
template< class T >
T* extend(const T* a, size_t sz, size_t d) {
  T* r = new T[sz + d];
  for (size_t i = 0; i < sz; ++i) {
    try {
      r[i] = a[i];
    } catch (...) {
      delete [] r;
      throw;
    }
  }
  return r;
}

void points(const IDraw& shp, p_t** pts, size_t& sz) {
  p_t first = shp.begin();
  size_t cap_res = 1, sz_res = 0;
  p_t* res = new p_t[cap_res];
  do {
    if (sz_res == cap_res) {
      try {
        p_t* tmp = extend(res, sz_res, sz_res);
        delete [] res;
        res = tmp;
        cap_res *= 2;
      } catch (...) {
        delete [] res;
        throw;
      }
    }
    res[sz_res++] = first;
    first = shp.next(first);
  } while (shp.begin() != first);
  sz = sz_res;
  *pts = res;
}
struct Pt: IDraw {
  explicit Pt(p_t t);
  p_t begin() const override;
  p_t next(p_t) const override;
 private:
  p_t a;
};

struct Square: IDraw {
  Square(p_t t, int l);
  p_t begin() const override;
  p_t next(p_t curr) const override;
 private:
  p_t a;
  int len;
};
}

int main() {
  using namespace paint;
  IDraw* shp = new Pt(p_t{1, 2});
  p_t* dots[1] = {};
  size_t sz = 0;
  try {
    points(*shp, dots, sz);
  } catch (...) {
    delete shp;
    return 1;
  }
  assert(sz == 1 && "bad points extraction");
  assert((dots[0][0] == p_t{1, 2}) && "bad point inside");
  delete [] dots[0];
  delete shp;

  IDraw* sq = new Square(p_t{0, 0}, 3);
  p_t* sq_dots[1] = {};
  size_t sq_sz = 0;
  try {
    points(*sq, sq_dots, sq_sz);
  } catch (...) {
    delete sq;
    return 1;
  }
  assert(sq_sz == 8 && "bad square points extraction");
  const p_t expected[8] = {
    {0, 0}, {1, 0}, {2, 0},
    {2, 1}, {2, 2}, {1, 2},
    {0, 2}, {0, 1}
  };
  for (size_t i = 0; i < 8; ++i) {
    assert((sq_dots[0][i] == expected[i]) && "bad square point");
  }
  delete [] sq_dots[0];
  delete sq;
}

namespace paint {
bool operator==(p_t a, p_t b)
{
  return a.x == b.x && a.y == b.y;
}
bool operator!=(p_t a, p_t b)
{
  return !(a == b);
}
Pt::Pt(p_t t):
 a{t}
{}
p_t Pt::begin() const
{
  return a;
}
p_t Pt::next(p_t) const
{
  return a;
}
Square::Square(p_t t, int l):
 a{t},
 len{l}
{
  assert(len > 0);
}
p_t Square::begin() const
{
  return a;
}
p_t Square::next(p_t curr) const
{
  if (len == 1 && curr == a) {
    return a;
  }
  int max_x = a.x + len - 1;
  int max_y = a.y + len - 1;
  if (curr.y == a.y && curr.x >= a.x && curr.x < max_x) {
    return p_t{curr.x + 1, curr.y};
  }
  if (curr.x == max_x && curr.y >= a.y && curr.y < max_y) {
    return p_t{curr.x, curr.y + 1};
  }
  if (curr.y == max_y && curr.x > a.x && curr.x <= max_x) {
    return p_t{curr.x - 1, curr.y};
  }
  if (curr.x == a.x && curr.y > a.y && curr.y <= max_y) {
    return p_t{curr.x, curr.y - 1};
  }
  assert(false && "point does not belong to Square");
  return a;
}
}
