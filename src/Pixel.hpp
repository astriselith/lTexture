#pragma once

#include <vector>
#include <cstddef>
#include "PixelFormat.hpp"
#include "Math.hpp"

class Pixel
{
public:
    PixelFormat         format;
    std::vector<double> channels;

    Pixel() = default;
    Pixel(PixelFormat fmt);
    Pixel(PixelFormat fmt, double r);
    Pixel(PixelFormat fmt, double r, double g);
    Pixel(PixelFormat fmt, double r, double g, double b);
    Pixel(PixelFormat fmt, double r, double g, double b, double a);

    static void _sum(const Pixel& a, const Pixel& b, Pixel& out);
    static void _sub(const Pixel& a, const Pixel& b, Pixel& out);
    static void _mul(const Pixel& a, double s, Pixel& out);
    static void _mul(const Pixel& a, const Pixel& b, Pixel& out);
    static void _div(const Pixel& a, double s, Pixel& out);
    static void _lerp(const Pixel& a, const Pixel& b, double t, Pixel& out);
    static void _clamp(const Pixel& p, Pixel& out);
    static void _luminance(const Pixel& p, double& out);

    static Pixel sum(const Pixel& a, const Pixel& b);
    static Pixel sub(const Pixel& a, const Pixel& b);
    static Pixel mul(const Pixel& a, double s);
    static Pixel mul(const Pixel& a, const Pixel& b);
    static Pixel div(const Pixel& a, double s);
    static Pixel lerp(const Pixel& a, const Pixel& b, double t);
    static Pixel clamp(const Pixel& p);
    static double luminance(const Pixel& p);

    Pixel sum(const Pixel& o) const;
    Pixel sub(const Pixel& o) const;
    Pixel mul(double s) const;
    Pixel mul(const Pixel& o) const;
    Pixel div(double s) const;
    Pixel lerp(const Pixel& o, double t) const;
    Pixel clamp() const;
    double luminance() const;

    double getR() const;
    double getG() const;
    double getB() const;
    double getA() const;

    void setR(double v);
    void setG(double v);
    void setB(double v);
    void setA(double v);

    bool hasR() const;
    bool hasG() const;
    bool hasB() const;
    bool hasA() const;

    int channelCount() const;
    int bytesPerPixel() const;

    Pixel operator+(const Pixel& o) const;
    Pixel operator-(const Pixel& o) const;
    Pixel operator*(double s) const;
    Pixel operator*(const Pixel& o) const;
    Pixel operator/(double s) const;
    Pixel operator-() const;

    Pixel& operator+=(const Pixel& o);
    Pixel& operator-=(const Pixel& o);
    Pixel& operator*=(double s);
    Pixel& operator*=(const Pixel& o);
    Pixel& operator/=(double s);

    bool operator==(const Pixel& o) const;
    bool operator!=(const Pixel& o) const;
};