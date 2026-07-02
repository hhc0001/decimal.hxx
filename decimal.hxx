#include <algorithm>
#include <cmath>
#include <iostream>

std::string itos(long long x) {
  if(!x) return "0";
  std::string res = "";
  if(x < 0) x = -x, res += '-';
  for(; x; x /= 10) res = char(x % 10 + '0') + res;
  return res;
}

#ifndef _DECIMALVERSION
#define _DECIMALVERSION v1h20260413
namespace _decimal {
  const double _eps = 1e-9, _pi = acos(-1), _halfPi = _pi / 2;
  bool _greater(double x, double y) {return x - y > _eps;}
  bool _less(double x, double y) {return x - y < -_eps;}
  bool _equal(double x, double y) {return !_greater(x, y) && !_less(x, y);}
  
#define gt _greater
#define ls _less
#define eq _equal
  
  //const double _MagicalFuckingArcsinConstant
  
  using istream = std::istream;
  using ostream = std::ostream;
  using i64 = long long;
  
  int sign(double x) {return eq(x, 0)? 0 : x / std::abs(x);}
  
  // Limit = e1.79e308
  struct decimale {
    double base, exponent;
    
    void shrink() {
      for(; gt(std::abs(base), 10); base /= 10, exponent += 1);
      if(eq(base, 0)) exponent = 0;
      else for(; ls(std::abs(base), 1); base *= 10, exponent -= 1);
    }
    
    decimale() : base(0), exponent(0) {}
    decimale(double x) : base(x), exponent(0) {shrink();}
    decimale(double b, double e) : base(b), exponent(e) {shrink();}
    decimale(const decimale &b) : base(b.base), exponent(b.exponent) {}
    
    double toDouble() const {
      return base * std::pow(10, exponent);
    }
    int sgn() {
      return sign(base);
    }
    decimale abs() const {
      decimale res = (*this);
      res.base = std::abs(res.base);
      return res;
    }
    decimale ceil() const {
      if(exponent > 20) return (*this);
      decimale res = (*this);
      for(; gt(res.exponent, 0); res.exponent--, res.base *= 10);
      res.base = std::ceil(res.base);
      res.shrink();
      return res;
    }
    decimale floor() const {
      if(exponent > 20) return (*this);
      decimale res = (*this);
      for(; gt(res.exponent, 0); res.exponent--, res.base *= 10);
      res.base = std::floor(res.base);
      res.shrink();
      return res;
    }
    
    bool operator >(const decimale &b) const {
      decimale c = (*this), d = b;
      c.shrink(), d.shrink();
      if(c.sgn() > d.sgn()) return 1;
      if(c.sgn() < d.sgn()) return 0;
      if(c.sgn() == -1) {
        if(gt(c.exponent, d.exponent)) return 0;
        if(ls(c.exponent, d.exponent)) return 1;
      }else {
        if(gt(c.exponent, d.exponent)) return 1;
        if(ls(c.exponent, d.exponent)) return 0;
      }
      return gt(c.base, d.base);
    }
    bool operator <(const decimale &b) const {
      decimale c = (*this), d = b;
      c.base = -c.base, d.base = -d.base;
      return c > d;
    }
    bool operator ==(const decimale &b) const {return !operator>(b) && !operator<(b);}
    bool operator !=(const decimale &b) const {return !operator==(b);}
    bool operator >=(const decimale &b) const {return !operator<(b);}
    bool operator <=(const decimale &b) const {return !operator>(b);}
    
    decimale operator +(const decimale &b) const {
      if(gt(std::abs(exponent - b.exponent), 20)) {
        if(abs() > b.abs()) return (*this);
        else return b;
      }
      decimale c = (*this), d = b, res;
      for(; gt(c.exponent, d.exponent); c.exponent -= 1, c.base *= 10);
      for(; gt(d.exponent, c.exponent); d.exponent -= 1, d.base *= 10);
      res.base = c.base + d.base, res.exponent = c.exponent;
      res.shrink();
      return res;
    }
    decimale operator -(const decimale &b) const {
      decimale c = (*this), d = b;
      d.base = -d.base;
      return c + d;
    }
    decimale operator *(const decimale &b) const {return decimale(base * b.base, exponent + b.exponent);}
    decimale operator /(const decimale &b) const {return decimale(base / b.base, exponent - b.exponent);}
    
    decimale pow(const decimale &b) const {
      return decimale(std::pow(base, b.toDouble()), exponent * b.toDouble());
    }
    
    int operator <=>(const decimale &b) const {return operator-(b).sgn();}
    
    std::string format(int len) const {
      if(len > 10) throw std::invalid_argument(std::string("") + "len(which is" + itos(len) + ") > 10(decimale supports only 10 digits of precision)");
      if(exponent < 9) {return itos(i64(base * std::pow(10, exponent)));}
      decimale tmp = exponent;
      double mult = std::pow(10, len);
      int tmpb = i64(base * mult), tmpe = i64(tmp.base * mult);
      std::string pt1 = itos(tmpb), pt2 = itos(tmpe), pt3 = 'e' + itos(i64(tmp.exponent));
      pt1 = pt1.substr(0, 1) + '.' + pt1.substr(1);
      if(tmp.exponent > 1000000000) pt2 = pt2.substr(0, 1) + '.' + pt2.substr(1), pt1 = "";
    }
    
    // OK, let's begin the most torturing part, the math functions. I will probably make a mess.
    
    decimale arcsin();
    
    decimale arccos() {
      return decimale(_halfPi) - arcsin();
    }
    decimale arccosh() {
      return decimale();
    }
  };
  istream& operator >>(istream &a, decimale &x) {
    double b = 0, e = 0;
    char tmp = '\0';
    a >> b >> tmp;
    if(tmp == 'e' || tmp == 'E') a >> e;
    x = decimale(b, e);
    return a;
  }
  ostream& operator <<(ostream &a, decimale x) {
    a << x.base << 'e' << x.exponent;
    return a;
  }
  
  /**
  * Limit = F1.79e308
  * (Ea#b = aFb)
  **/
  struct decimalF {
    int type; // type = 0 -> Ea, type = 1 -> Ea#b
    double sgn, exponent, tower;
    
    void shrink() {
      for(; exponent < 1; exponent = pow(10, exponent), tower--);
    }
  };
  
#undef gt
#undef ls
#undef eq
#if _DECIMALVERSION == v1h20260413
using decimal = decimale;
#endif
}
#endif
