#include "Color.hpp"
#include "Math.hpp"

Color::Color(float r_, float g_, float b_, float a_)
    : r(r_), g(g_), b(b_), a(a_) {}

Color::Color(const Vector3F &v) : r(v.x), g(v.y), b(v.z), a(1.0) {}

Color::Color(const Vector4F &v) : r(v.x), g(v.y), b(v.z), a(v.w) {}

void Color::_sum(const Color &a, const Color &b, Color &out) {
  out.r = a.r + b.r;
  out.g = a.g + b.g;
  out.b = a.b + b.b;
  out.a = a.a + b.a;
}

void Color::_sub(const Color &a, const Color &b, Color &out) {
  out.r = a.r - b.r;
  out.g = a.g - b.g;
  out.b = a.b - b.b;
  out.a = a.a - b.a;
}

void Color::_mul(const Color &a, float s, Color &out) {
  out.r = a.r * s;
  out.g = a.g * s;
  out.b = a.b * s;
  out.a = a.a * s;
}

void Color::_mul(const Color &a, const Color &b, Color &out) {
  out.r = a.r * b.r;
  out.g = a.g * b.g;
  out.b = a.b * b.b;
  out.a = a.a * b.a;
}

void Color::_div(const Color &a, float s, Color &out) {
  out.r = a.r / s;
  out.g = a.g / s;
  out.b = a.b / s;
  out.a = a.a / s;
}

void Color::_neg(const Color &a, Color &out) {
  out.r = -a.r;
  out.g = -a.g;
  out.b = -a.b;
  out.a = -a.a;
}

void Color::_lerp(const Color &a, const Color &b, float t, Color &out) {
  out.r = Math::lerp(a.r, b.r, t);
  out.g = Math::lerp(a.g, b.g, t);
  out.b = Math::lerp(a.b, b.b, t);
  out.a = Math::lerp(a.a, b.a, t);
}

void Color::_clamp(const Color &c, Color &out) {
  out.r = Math::clamp(c.r, 0.0, 1.0);
  out.g = Math::clamp(c.g, 0.0, 1.0);
  out.b = Math::clamp(c.b, 0.0, 1.0);
  out.a = Math::clamp(c.a, 0.0, 1.0);
}

void Color::_luminance(const Color &c, float &out) {
  out = 0.2126 * c.r + 0.7152 * c.g + 0.0722 * c.b;
}

void Color::_saturate(Color &c) {
  c.r = Math::clamp(c.r, 0.0, 1.0);
  c.g = Math::clamp(c.g, 0.0, 1.0);
  c.b = Math::clamp(c.b, 0.0, 1.0);
  c.a = Math::clamp(c.a, 0.0, 1.0);
}

void Color::_premultiply(Color &c) {
  c.r *= c.a;
  c.g *= c.a;
  c.b *= c.a;
}

void Color::_unpremultiply(Color &c) {
  if (c.a != 0.0) {
    c.r /= c.a;
    c.g /= c.a;
    c.b /= c.a;
  }
}

void Color::_over(const Color &src, const Color &dst, Color &out) {
  float invA = 1.0 - src.a;
  out.r = src.r + dst.r * invA;
  out.g = src.g + dst.g * invA;
  out.b = src.b + dst.b * invA;
  out.a = src.a + dst.a * invA;
}

void Color::_fromHSV(float h, float s, float v, Color &out) {
  float c = v * s;
  float hp = h * 6.0;
  float x = c * (1.0 - Math::abs(Math::fmod(hp, 2.0) - 1.0));

  float r1 = 0.0, g1 = 0.0, b1 = 0.0;

  if (hp < 1.0) {
    r1 = c;
    g1 = x;
    b1 = 0.0;
  } else if (hp < 2.0) {
    r1 = x;
    g1 = c;
    b1 = 0.0;
  } else if (hp < 3.0) {
    r1 = 0.0;
    g1 = c;
    b1 = x;
  } else if (hp < 4.0) {
    r1 = 0.0;
    g1 = x;
    b1 = c;
  } else if (hp < 5.0) {
    r1 = x;
    g1 = 0.0;
    b1 = c;
  } else {
    r1 = c;
    g1 = 0.0;
    b1 = x;
  }

  float m = v - c;

  out.r = r1 + m;
  out.g = g1 + m;
  out.b = b1 + m;
  out.a = 1.0;
}

void Color::_toHSV(const Color &c, float &h, float &s, float &v) {
  float mx = Math::max(c.r, Math::max(c.g, c.b));
  float mn = Math::min(c.r, Math::min(c.g, c.b));
  float d = mx - mn;

  v = mx;

  if (mx == 0.0) {
    s = 0.0;
    h = 0.0;
    return;
  }

  s = d / mx;

  if (d == 0.0) {
    h = 0.0;
    return;
  }

  if (mx == c.r)
    h = Math::fmod((c.g - c.b) / d, 6.0);
  else if (mx == c.g)
    h = (c.b - c.r) / d + 2.0;
  else
    h = (c.r - c.g) / d + 4.0;

  h /= 6.0;
  if (h < 0.0)
    h += 1.0;
}

void Color::_fromVector3(const Vector3F &v, Color &out) {
  out = Color{v.x, v.y, v.z, 1.0};
}

void Color::_fromVector4(const Vector4F &v, Color &out) {
  out = Color{v.x, v.y, v.z, v.w};
}

void Color::_toVector3(const Color &c, Vector3F &out) {
  out = Vector3F{static_cast<float>(c.r), static_cast<float>(c.g),
                 static_cast<float>(c.b)};
}

void Color::_toVector4(const Color &c, Vector4F &out) {
  out = Vector4F{static_cast<float>(c.r), static_cast<float>(c.g),
                 static_cast<float>(c.b), static_cast<float>(c.a)};
}

void Color::_toArray(const Color &c, float *arr) {
  arr[0] = c.r;
  arr[1] = c.g;
  arr[2] = c.b;
  arr[3] = c.a;
}

Color Color::sum(const Color &a, const Color &b) {
  Color out;
  Color::_sum(a, b, out);
  return out;
}
Color Color::sub(const Color &a, const Color &b) {
  Color out;
  Color::_sub(a, b, out);
  return out;
}
Color Color::mul(const Color &a, float s) {
  Color out;
  Color::_mul(a, s, out);
  return out;
}
Color Color::mul(const Color &a, const Color &b) {
  Color out;
  Color::_mul(a, b, out);
  return out;
}
Color Color::div(const Color &a, float s) {
  Color out;
  Color::_div(a, s, out);
  return out;
}
Color Color::neg(const Color &a) {
  Color out;
  Color::_neg(a, out);
  return out;
}
Color Color::lerp(const Color &a, const Color &b, float t) {
  Color out;
  Color::_lerp(a, b, t, out);
  return out;
}
Color Color::clamp(const Color &c) {
  Color out;
  Color::_clamp(c, out);
  return out;
}
float Color::luminance(const Color &c) {
  float out;
  Color::_luminance(c, out);
  return out;
}
Color Color::saturated(const Color &c) {
  Color out = c;
  Color::_saturate(out);
  return out;
}
Color Color::premultiplied(const Color &c) {
  Color out = c;
  Color::_premultiply(out);
  return out;
}
Color Color::unpremultiplied(const Color &c) {
  Color out = c;
  Color::_unpremultiply(out);
  return out;
}
Color Color::over(const Color &src, const Color &dst) {
  Color out;
  Color::_over(src, dst, out);
  return out;
}
Color Color::fromHSV(float h, float s, float v) {
  Color out;
  Color::_fromHSV(h, s, v, out);
  return out;
}
void Color::toHSV(const Color &c, float &h, float &s, float &v) {
  Color::_toHSV(c, h, s, v);
}
Color Color::fromVector3(const Vector3F &v) {
  Color out;
  Color::_fromVector3(v, out);
  return out;
}
Color Color::fromVector4(const Vector4F &v) {
  Color out;
  Color::_fromVector4(v, out);
  return out;
}
Vector3F Color::toVector3(const Color &c) {
  Vector3F out;
  Color::_toVector3(c, out);
  return out;
}
Vector4F Color::toVector4(const Color &c) {
  Vector4F out;
  Color::_toVector4(c, out);
  return out;
}
float *Color::toArray(const Color &c) {
  float *arr = new float[4];
  Color::_toArray(c, arr);
  return arr;
}

Color Color::sum(const Color &o) const { return Color::sum(*this, o); }
Color Color::sub(const Color &o) const { return Color::sub(*this, o); }
Color Color::mul(float s) const { return Color::mul(*this, s); }
Color Color::mul(const Color &o) const { return Color::mul(*this, o); }
Color Color::div(float s) const { return Color::div(*this, s); }
Color Color::neg() const { return Color::neg(*this); }
Color Color::lerp(const Color &o, float t) const {
  return Color::lerp(*this, o, t);
}
Color Color::clamp() const { return Color::clamp(*this); }
float Color::luminance() const { return Color::luminance(*this); }
Color Color::saturated() const { return Color::saturated(*this); }
Color Color::premultiplied() const { return Color::premultiplied(*this); }
Color Color::unpremultiplied() const { return Color::unpremultiplied(*this); }
Color Color::over(const Color &dst) const { return Color::over(*this, dst); }
void Color::toHSV(float &h, float &s, float &v) const {
  Color::toHSV(*this, h, s, v);
}
Vector3F Color::toVector3() const { return Color::toVector3(*this); }
Vector4F Color::toVector4() const { return Color::toVector4(*this); }
float *Color::toArray() const { return Color::toArray(*this); }

Color Color::black() { return Color{0.0, 0.0, 0.0, 1.0}; }
Color Color::white() { return Color{1.0, 1.0, 1.0, 1.0}; }
Color Color::red() { return Color{1.0, 0.0, 0.0, 1.0}; }
Color Color::green() { return Color{0.0, 1.0, 0.0, 1.0}; }
Color Color::blue() { return Color{0.0, 0.0, 1.0, 1.0}; }
Color Color::yellow() { return Color{1.0, 1.0, 0.0, 1.0}; }
Color Color::cyan() { return Color{0.0, 1.0, 1.0, 1.0}; }
Color Color::magenta() { return Color{1.0, 0.0, 1.0, 1.0}; }
Color Color::gray() { return Color{0.5, 0.5, 0.5, 1.0}; }
Color Color::transparent() { return Color{0.0, 0.0, 0.0, 0.0}; }

Color Color::operator+(const Color &o) const { return Color::sum(*this, o); }
Color Color::operator-(const Color &o) const { return Color::sub(*this, o); }
Color Color::operator*(float s) const { return Color::mul(*this, s); }
Color Color::operator*(const Color &o) const { return Color::mul(*this, o); }
Color Color::operator/(float s) const { return Color::div(*this, s); }
Color Color::operator-() const { return Color::neg(*this); }

Color &Color::operator+=(const Color &o) {
  Color::_sum(*this, o, *this);
  return *this;
}
Color &Color::operator-=(const Color &o) {
  Color::_sub(*this, o, *this);
  return *this;
}
Color &Color::operator*=(float s) {
  Color::_mul(*this, s, *this);
  return *this;
}
Color &Color::operator*=(const Color &o) {
  Color::_mul(*this, o, *this);
  return *this;
}
Color &Color::operator/=(float s) {
  Color::_div(*this, s, *this);
  return *this;
}

bool Color::operator==(const Color &o) const {
  return r == o.r && g == o.g && b == o.b && a == o.a;
}

bool Color::operator!=(const Color &o) const { return !(*this == o); }