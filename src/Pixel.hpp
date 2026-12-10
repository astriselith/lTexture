#pragma once

#include <vector>
#include "PixelFormat.hpp"

class Pixel
{
public:
    PixelFormat         format;
    std::vector<float> channels;

    Pixel() = default;
    Pixel(PixelFormat fmt);
    Pixel(PixelFormat fmt, float r);
    Pixel(PixelFormat fmt, float r, float g);
    Pixel(PixelFormat fmt, float r, float g, float b);
    Pixel(PixelFormat fmt, float r, float g, float b, float a);

    static void _sum(const Pixel& a, const Pixel& b, Pixel& out);
    static void _sub(const Pixel& a, const Pixel& b, Pixel& out);
    static void _mul(const Pixel& a, float s, Pixel& out);
    static void _mul(const Pixel& a, const Pixel& b, Pixel& out);
    static void _div(const Pixel& a, float s, Pixel& out);
    static void _lerp(const Pixel& a, const Pixel& b, float t, Pixel& out);
    static void _clamp(const Pixel& p, Pixel& out);
    static void _luminance(const Pixel& p, float& out);

    static Pixel sum(const Pixel& a, const Pixel& b);
    static Pixel sub(const Pixel& a, const Pixel& b);
    static Pixel mul(const Pixel& a, float s);
    static Pixel mul(const Pixel& a, const Pixel& b);
    static Pixel div(const Pixel& a, float s);
    static Pixel lerp(const Pixel& a, const Pixel& b, float t);
    static Pixel clamp(const Pixel& p);
    static float luminance(const Pixel& p);

    Pixel sum(const Pixel& o) const;
    Pixel sub(const Pixel& o) const;
    Pixel mul(float s) const;
    Pixel mul(const Pixel& o) const;
    Pixel div(float s) const;
    Pixel lerp(const Pixel& o, float t) const;
    Pixel clamp() const;
    float luminance() const;

    float getR() const;
    float getG() const;
    float getB() const;
    float getA() const;

    void setR(float v);
    void setG(float v);
    void setB(float v);
    void setA(float v);

    bool hasR() const;
    bool hasG() const;
    bool hasB() const;
    bool hasA() const;

    int channelCount() const;
    int bytesPerPixel() const;

    Pixel operator+(const Pixel& o) const;
    Pixel operator-(const Pixel& o) const;
    Pixel operator*(float s) const;
    Pixel operator*(const Pixel& o) const;
    Pixel operator/(float s) const;
    Pixel operator-() const;

    Pixel& operator+=(const Pixel& o);
    Pixel& operator-=(const Pixel& o);
    Pixel& operator*=(float s);
    Pixel& operator*=(const Pixel& o);
    Pixel& operator/=(float s);

    bool operator==(const Pixel& o) const;
    bool operator!=(const Pixel& o) const;
};