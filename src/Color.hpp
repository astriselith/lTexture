#pragma once

#include "Vector3.hpp"
#include "Vector4.hpp"

class Color
{
public:
    float r = 0.0;
    float g = 0.0;
    float b = 0.0;
    float a = 1.0;

    Color() = default;
    Color(float r_, float g_, float b_, float a_ = 1.0);
    Color(const Vector3F& v);
    Color(const Vector4F& v);

    static void _sum(const Color& a, const Color& b, Color& out);
    static void _sub(const Color& a, const Color& b, Color& out);
    static void _mul(const Color& a, float s, Color& out);
    static void _mul(const Color& a, const Color& b, Color& out);
    static void _div(const Color& a, float s, Color& out);
    static void _neg(const Color& a, Color& out);
    static void _lerp(const Color& a, const Color& b, float t, Color& out);
    static void _clamp(const Color& c, Color& out);
    static void _luminance(const Color& c, float& out);
    static void _saturate(Color& c);
    static void _premultiply(Color& c);
    static void _unpremultiply(Color& c);
    static void _over(const Color& src, const Color& dst, Color& out);
    static void _fromHSV(float h, float s, float v, Color& out);
    static void _toHSV(const Color& c, float& h, float& s, float& v);
    static void _fromVector3(const Vector3F& v, Color& out);
    static void _fromVector4(const Vector4F& v, Color& out);
    static void _toVector3(const Color& c, Vector3F& out);
    static void _toVector4(const Color& c, Vector4F& out);
    static void _toArray(const Color& c, float* arr);

    static Color sum(const Color& a, const Color& b);
    static Color sub(const Color& a, const Color& b);
    static Color mul(const Color& a, float s);
    static Color mul(const Color& a, const Color& b);
    static Color div(const Color& a, float s);
    static Color neg(const Color& a);
    static Color lerp(const Color& a, const Color& b, float t);
    static Color clamp(const Color& c);
    static float luminance(const Color& c);
    static Color saturated(const Color& c);
    static Color premultiplied(const Color& c);
    static Color unpremultiplied(const Color& c);
    static Color over(const Color& src, const Color& dst);
    static Color fromHSV(float h, float s, float v);
    static void  toHSV(const Color& c, float& h, float& s, float& v);
    static Color fromVector3(const Vector3F& v);
    static Color fromVector4(const Vector4F& v);
    static Vector3F toVector3(const Color& c);
    static Vector4F toVector4(const Color& c);
    static float* toArray(const Color& c);

    Color sum(const Color& o) const;
    Color sub(const Color& o) const;
    Color mul(float s) const;
    Color mul(const Color& o) const;
    Color div(float s) const;
    Color neg() const;
    Color lerp(const Color& o, float t) const;
    Color clamp() const;
    float luminance() const;
    Color saturated() const;
    Color premultiplied() const;
    Color unpremultiplied() const;
    Color over(const Color& dst) const;

    void toHSV(float& h, float& s, float& v) const;
    Vector3F toVector3() const;
    Vector4F toVector4() const;
    float* toArray() const;

    static Color black();
    static Color white();
    static Color red();
    static Color green();
    static Color blue();
    static Color yellow();
    static Color cyan();
    static Color magenta();
    static Color gray();
    static Color transparent();

    Color operator+(const Color& o) const;
    Color operator-(const Color& o) const;
    Color operator*(float s) const;
    Color operator*(const Color& o) const;
    Color operator/(float s) const;
    Color operator-() const;

    Color& operator+=(const Color& o);
    Color& operator-=(const Color& o);
    Color& operator*=(float s);
    Color& operator*=(const Color& o);
    Color& operator/=(float s);

    bool operator==(const Color& o) const;
    bool operator!=(const Color& o) const;
};