#pragma once

#include "Vector3.hpp"
#include "Vector4.hpp"

class Color
{
public:
    double r = 0.0;
    double g = 0.0;
    double b = 0.0;
    double a = 1.0;

    Color() = default;
    Color(double r_, double g_, double b_, double a_ = 1.0);
    Color(const Vector3& v);
    Color(const Vector4& v);

    static void _sum(const Color& a, const Color& b, Color& out);
    static void _sub(const Color& a, const Color& b, Color& out);
    static void _mul(const Color& a, double s, Color& out);
    static void _mul(const Color& a, const Color& b, Color& out);
    static void _div(const Color& a, double s, Color& out);
    static void _neg(const Color& a, Color& out);
    static void _lerp(const Color& a, const Color& b, double t, Color& out);
    static void _clamp(const Color& c, Color& out);
    static void _luminance(const Color& c, double& out);
    static void _saturate(Color& c);
    static void _premultiply(Color& c);
    static void _unpremultiply(Color& c);
    static void _over(const Color& src, const Color& dst, Color& out);
    static void _fromHSV(double h, double s, double v, Color& out);
    static void _toHSV(const Color& c, double& h, double& s, double& v);
    static void _fromVector3(const Vector3& v, Color& out);
    static void _fromVector4(const Vector4& v, Color& out);
    static void _toVector3(const Color& c, Vector3& out);
    static void _toVector4(const Color& c, Vector4& out);
    static void _toArray(const Color& c, double* arr);

    static Color sum(const Color& a, const Color& b);
    static Color sub(const Color& a, const Color& b);
    static Color mul(const Color& a, double s);
    static Color mul(const Color& a, const Color& b);
    static Color div(const Color& a, double s);
    static Color neg(const Color& a);
    static Color lerp(const Color& a, const Color& b, double t);
    static Color clamp(const Color& c);
    static double luminance(const Color& c);
    static Color saturated(const Color& c);
    static Color premultiplied(const Color& c);
    static Color unpremultiplied(const Color& c);
    static Color over(const Color& src, const Color& dst);
    static Color fromHSV(double h, double s, double v);
    static void  toHSV(const Color& c, double& h, double& s, double& v);
    static Color fromVector3(const Vector3& v);
    static Color fromVector4(const Vector4& v);
    static Vector3 toVector3(const Color& c);
    static Vector4 toVector4(const Color& c);
    static double* toArray(const Color& c);

    Color sum(const Color& o) const;
    Color sub(const Color& o) const;
    Color mul(double s) const;
    Color mul(const Color& o) const;
    Color div(double s) const;
    Color neg() const;
    Color lerp(const Color& o, double t) const;
    Color clamp() const;
    double luminance() const;
    Color saturated() const;
    Color premultiplied() const;
    Color unpremultiplied() const;
    Color over(const Color& dst) const;

    void toHSV(double& h, double& s, double& v) const;
    Vector3 toVector3() const;
    Vector4 toVector4() const;
    double* toArray() const;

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
    Color operator*(double s) const;
    Color operator*(const Color& o) const;
    Color operator/(double s) const;
    Color operator-() const;

    Color& operator+=(const Color& o);
    Color& operator-=(const Color& o);
    Color& operator*=(double s);
    Color& operator*=(const Color& o);
    Color& operator/=(double s);

    bool operator==(const Color& o) const;
    bool operator!=(const Color& o) const;
};