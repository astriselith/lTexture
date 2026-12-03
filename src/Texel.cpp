#include "Texel.hpp"
#include "Pixel.hpp"
#include "Math.hpp"

Texel::Texel(double r_, double g_, double b_, double a_)
    : r(r_), g(g_), b(b_), a(a_) {}

Texel::Texel(const Vector3& v) : r(v.x), g(v.y), b(v.z), a(1.0) {}
Texel::Texel(const Vector4& v) : r(v.x), g(v.y), b(v.z), a(v.w) {}

void Texel::_sum(const Texel& a, const Texel& b, Texel& out)
{
    out.r = a.r + b.r;
    out.g = a.g + b.g;
    out.b = a.b + b.b;
    out.a = a.a + b.a;
}

void Texel::_sub(const Texel& a, const Texel& b, Texel& out)
{
    out.r = a.r - b.r;
    out.g = a.g - b.g;
    out.b = a.b - b.b;
    out.a = a.a - b.a;
}

void Texel::_mul(const Texel& a, double s, Texel& out)
{
    out.r = a.r * s;
    out.g = a.g * s;
    out.b = a.b * s;
    out.a = a.a * s;
}

void Texel::_mul(const Texel& a, const Texel& b, Texel& out)
{
    out.r = a.r * b.r;
    out.g = a.g * b.g;
    out.b = a.b * b.b;
    out.a = a.a * b.a;
}

void Texel::_div(const Texel& a, double s, Texel& out)
{
    out.r = a.r / s;
    out.g = a.g / s;
    out.b = a.b / s;
    out.a = a.a / s;
}

void Texel::_neg(const Texel& a, Texel& out)
{
    out.r = -a.r;
    out.g = -a.g;
    out.b = -a.b;
    out.a = -a.a;
}

void Texel::_lerp(const Texel& a, const Texel& b, double t, Texel& out)
{
    out.r = Math::lerp(a.r, b.r, t);
    out.g = Math::lerp(a.g, b.g, t);
    out.b = Math::lerp(a.b, b.b, t);
    out.a = Math::lerp(a.a, b.a, t);
}

void Texel::_clamp(const Texel& t, Texel& out)
{
    out.r = Math::clamp(t.r, 0.0, 1.0);
    out.g = Math::clamp(t.g, 0.0, 1.0);
    out.b = Math::clamp(t.b, 0.0, 1.0);
    out.a = Math::clamp(t.a, 0.0, 1.0);
}

void Texel::_luminance(const Texel& t, double& out)
{
    out = 0.2126 * t.r + 0.7152 * t.g + 0.0722 * t.b;
}

Texel Texel::sum(const Texel& a, const Texel& b) { Texel out; Texel::_sum(a, b, out); return out; }
Texel Texel::sub(const Texel& a, const Texel& b) { Texel out; Texel::_sub(a, b, out); return out; }
Texel Texel::mul(const Texel& a, double s) { Texel out; Texel::_mul(a, s, out); return out; }
Texel Texel::mul(const Texel& a, const Texel& b) { Texel out; Texel::_mul(a, b, out); return out; }
Texel Texel::div(const Texel& a, double s) { Texel out; Texel::_div(a, s, out); return out; }
Texel Texel::neg(const Texel& a) { Texel out; Texel::_neg(a, out); return out; }
Texel Texel::lerp(const Texel& a, const Texel& b, double t) { Texel out; Texel::_lerp(a, b, t, out); return out; }
Texel Texel::clamp(const Texel& t) { Texel out; Texel::_clamp(t, out); return out; }
double Texel::luminance(const Texel& t) { double out; Texel::_luminance(t, out); return out; }

Texel Texel::sum(const Texel& o) const { return Texel::sum(*this, o); }
Texel Texel::sub(const Texel& o) const { return Texel::sub(*this, o); }
Texel Texel::mul(double s) const { return Texel::mul(*this, s); }
Texel Texel::mul(const Texel& o) const { return Texel::mul(*this, o); }
Texel Texel::div(double s) const { return Texel::div(*this, s); }
Texel Texel::neg() const { return Texel::neg(*this); }
Texel Texel::lerp(const Texel& o, double t) const { return Texel::lerp(*this, o, t); }
Texel Texel::clamp() const { return Texel::clamp(*this); }
double Texel::luminance() const { return Texel::luminance(*this); }

Texel Texel::fromPixel(const Pixel& p)
{
    return Texel{p.getR(), p.getG(), p.getB(), p.getA()};
}

Texel Texel::fromVector3(const Vector3& v) { return Texel{v.x, v.y, v.z, 1.0}; }
Texel Texel::fromVector4(const Vector4& v) { return Texel{v.x, v.y, v.z, v.w}; }

Vector3 Texel::toVector3(const Texel& t) { return Vector3{t.r, t.g, t.b}; }
Vector4 Texel::toVector4(const Texel& t) { return Vector4{t.r, t.g, t.b, t.a}; }

Vector3 Texel::toVector3() const { return Texel::toVector3(*this); }
Vector4 Texel::toVector4() const { return Texel::toVector4(*this); }

Texel Texel::operator+(const Texel& o) const { return Texel::sum(*this, o); }
Texel Texel::operator-(const Texel& o) const { return Texel::sub(*this, o); }
Texel Texel::operator*(double s) const { return Texel::mul(*this, s); }
Texel Texel::operator*(const Texel& o) const { return Texel::mul(*this, o); }
Texel Texel::operator/(double s) const { return Texel::div(*this, s); }
Texel Texel::operator-() const { return Texel::neg(*this); }

Texel& Texel::operator+=(const Texel& o) { Texel::_sum(*this, o, *this); return *this; }
Texel& Texel::operator-=(const Texel& o) { Texel::_sub(*this, o, *this); return *this; }
Texel& Texel::operator*=(double s) { Texel::_mul(*this, s, *this); return *this; }
Texel& Texel::operator*=(const Texel& o) { Texel::_mul(*this, o, *this); return *this; }
Texel& Texel::operator/=(double s) { Texel::_div(*this, s, *this); return *this; }

bool Texel::operator==(const Texel& o) const
{
    return r == o.r && g == o.g && b == o.b && a == o.a;
}

bool Texel::operator!=(const Texel& o) const
{
    return !(*this == o);
}