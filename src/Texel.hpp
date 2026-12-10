#pragma once

#include "Vector3.hpp"
#include "Vector4.hpp"

class Texel
{
public:
    float r = 0.0;
    float g = 0.0;
    float b = 0.0;
    float a = 1.0;

    Texel() = default;
    Texel(float r_, float g_, float b_, float a_ = 1.0);
    Texel(const Vector3F& v);
    Texel(const Vector4F& v);

    static void _sum(const Texel& a, const Texel& b, Texel& out);
    static void _sub(const Texel& a, const Texel& b, Texel& out);
    static void _mul(const Texel& a, float s, Texel& out);
    static void _mul(const Texel& a, const Texel& b, Texel& out);
    static void _div(const Texel& a, float s, Texel& out);
    static void _neg(const Texel& a, Texel& out);
    static void _lerp(const Texel& a, const Texel& b, float t, Texel& out);
    static void _clamp(const Texel& t, Texel& out);
    static void _luminance(const Texel& t, float& out);

    static Texel sum(const Texel& a, const Texel& b);
    static Texel sub(const Texel& a, const Texel& b);
    static Texel mul(const Texel& a, float s);
    static Texel mul(const Texel& a, const Texel& b);
    static Texel div(const Texel& a, float s);
    static Texel neg(const Texel& a);
    static Texel lerp(const Texel& a, const Texel& b, float t);
    static Texel clamp(const Texel& t);
    static float luminance(const Texel& t);

    Texel sum(const Texel& o) const;
    Texel sub(const Texel& o) const;
    Texel mul(float s) const;
    Texel mul(const Texel& o) const;
    Texel div(float s) const;
    Texel neg() const;
    Texel lerp(const Texel& o, float t) const;
    Texel clamp() const;
    float luminance() const;

    static Texel fromPixel(const class Pixel& p);
    static Texel fromVector3(const Vector3F& v);
    static Texel fromVector4(const Vector4F& v);
    static Vector3F toVector3(const Texel& t);
    static Vector4F toVector4(const Texel& t);

    Vector3F toVector3() const;
    Vector4F toVector4() const;

    Texel operator+(const Texel& o) const;
    Texel operator-(const Texel& o) const;
    Texel operator*(float s) const;
    Texel operator*(const Texel& o) const;
    Texel operator/(float s) const;
    Texel operator-() const;

    Texel& operator+=(const Texel& o);
    Texel& operator-=(const Texel& o);
    Texel& operator*=(float s);
    Texel& operator*=(const Texel& o);
    Texel& operator/=(float s);

    bool operator==(const Texel& o) const;
    bool operator!=(const Texel& o) const;
};