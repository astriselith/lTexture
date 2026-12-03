#pragma once

#include "PixelFormat.hpp"
#include "Vector3.hpp"
#include "Vector4.hpp"

class Texel
{
public:
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
    double a = 1.0;

    Texel() = default;
    Texel(double r_, double g_, double b_, double a_ = 1.0);
    Texel(const Vector3& v);
    Texel(const Vector4& v);

    static void _sum(const Texel& a, const Texel& b, Texel& out);
    static void _sub(const Texel& a, const Texel& b, Texel& out);
    static void _mul(const Texel& a, double s, Texel& out);
    static void _mul(const Texel& a, const Texel& b, Texel& out);
    static void _div(const Texel& a, double s, Texel& out);
    static void _neg(const Texel& a, Texel& out);
    static void _lerp(const Texel& a, const Texel& b, double t, Texel& out);
    static void _clamp(const Texel& t, Texel& out);
    static void _luminance(const Texel& t, double& out);

    static Texel sum(const Texel& a, const Texel& b);
    static Texel sub(const Texel& a, const Texel& b);
    static Texel mul(const Texel& a, double s);
    static Texel mul(const Texel& a, const Texel& b);
    static Texel div(const Texel& a, double s);
    static Texel neg(const Texel& a);
    static Texel lerp(const Texel& a, const Texel& b, double t);
    static Texel clamp(const Texel& t);
    static double luminance(const Texel& t);

    Texel sum(const Texel& o) const;
    Texel sub(const Texel& o) const;
    Texel mul(double s) const;
    Texel mul(const Texel& o) const;
    Texel div(double s) const;
    Texel neg() const;
    Texel lerp(const Texel& o, double t) const;
    Texel clamp() const;
    double luminance() const;

    static Texel fromPixel(const class Pixel& p);
    static Texel fromVector3(const Vector3& v);
    static Texel fromVector4(const Vector4& v);
    static Vector3 toVector3(const Texel& t);
    static Vector4 toVector4(const Texel& t);

    Vector3 toVector3() const;
    Vector4 toVector4() const;

    Texel operator+(const Texel& o) const;
    Texel operator-(const Texel& o) const;
    Texel operator*(double s) const;
    Texel operator*(const Texel& o) const;
    Texel operator/(double s) const;
    Texel operator-() const;

    Texel& operator+=(const Texel& o);
    Texel& operator-=(const Texel& o);
    Texel& operator*=(double s);
    Texel& operator*=(const Texel& o);
    Texel& operator/=(double s);

    bool operator==(const Texel& o) const;
    bool operator!=(const Texel& o) const;
};