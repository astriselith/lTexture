#include "Pixel.hpp"
#include "Math.hpp"

Pixel::Pixel(PixelFormat fmt)
    : format(fmt), channels(fmt.channelCount(), 0.0)
{
    if (format.hasA())
        channels[format.indexA()] = 1.0;
}

Pixel::Pixel(PixelFormat fmt, double r)
    : format(fmt), channels(fmt.channelCount(), 0.0)
{
    if (format.hasR()) channels[format.indexR()] = r;
    if (format.hasA()) channels[format.indexA()] = 1.0;
}

Pixel::Pixel(PixelFormat fmt, double r, double g)
    : format(fmt), channels(fmt.channelCount(), 0.0)
{
    if (format.hasR()) channels[format.indexR()] = r;
    if (format.hasG()) channels[format.indexG()] = g;
    if (format.hasA()) channels[format.indexA()] = 1.0;
}

Pixel::Pixel(PixelFormat fmt, double r, double g, double b)
    : format(fmt), channels(fmt.channelCount(), 0.0)
{
    if (format.hasR()) channels[format.indexR()] = r;
    if (format.hasG()) channels[format.indexG()] = g;
    if (format.hasB()) channels[format.indexB()] = b;
    if (format.hasA()) channels[format.indexA()] = 1.0;
}

Pixel::Pixel(PixelFormat fmt, double r, double g, double b, double a)
    : format(fmt), channels(fmt.channelCount(), 0.0)
{
    if (format.hasR()) channels[format.indexR()] = r;
    if (format.hasG()) channels[format.indexG()] = g;
    if (format.hasB()) channels[format.indexB()] = b;
    if (format.hasA()) channels[format.indexA()] = a;
}

int Pixel::channelCount() const { return format.channelCount(); }
int Pixel::bytesPerPixel() const { return format.bytesPerPixel(); }

void Pixel::_sum(const Pixel& a, const Pixel& b, Pixel& out)
{
    out.format = a.format;
    out.channels.resize(a.channels.size());
    for (size_t i = 0; i < a.channels.size(); ++i)
        out.channels[i] = a.channels[i] + b.channels[i];
}

void Pixel::_sub(const Pixel& a, const Pixel& b, Pixel& out)
{
    out.format = a.format;
    out.channels.resize(a.channels.size());
    for (size_t i = 0; i < a.channels.size(); ++i)
        out.channels[i] = a.channels[i] - b.channels[i];
}

void Pixel::_mul(const Pixel& a, double s, Pixel& out)
{
    out.format = a.format;
    out.channels.resize(a.channels.size());
    for (size_t i = 0; i < a.channels.size(); ++i)
        out.channels[i] = a.channels[i] * s;
}

void Pixel::_mul(const Pixel& a, const Pixel& b, Pixel& out)
{
    out.format = a.format;
    out.channels.resize(a.channels.size());
    for (size_t i = 0; i < a.channels.size(); ++i)
        out.channels[i] = a.channels[i] * b.channels[i];
}

void Pixel::_div(const Pixel& a, double s, Pixel& out)
{
    out.format = a.format;
    out.channels.resize(a.channels.size());
    for (size_t i = 0; i < a.channels.size(); ++i)
        out.channels[i] = a.channels[i] / s;
}

void Pixel::_lerp(const Pixel& a, const Pixel& b, double t, Pixel& out)
{
    out.format = a.format;
    out.channels.resize(a.channels.size());
    for (size_t i = 0; i < a.channels.size(); ++i)
        out.channels[i] = Math::lerp(a.channels[i], b.channels[i], t);
}

void Pixel::_clamp(const Pixel& p, Pixel& out)
{
    out.format = p.format;
    out.channels.resize(p.channels.size());
    for (size_t i = 0; i < p.channels.size(); ++i)
        out.channels[i] = Math::clamp(p.channels[i], 0.0, 1.0);
}

void Pixel::_luminance(const Pixel& p, double& out)
{
    out = 0.2126 * p.getR() + 0.7152 * p.getG() + 0.0722 * p.getB();
}

Pixel Pixel::sum(const Pixel& a, const Pixel& b) { Pixel out; Pixel::_sum(a, b, out); return out; }
Pixel Pixel::sub(const Pixel& a, const Pixel& b) { Pixel out; Pixel::_sub(a, b, out); return out; }
Pixel Pixel::mul(const Pixel& a, double s) { Pixel out; Pixel::_mul(a, s, out); return out; }
Pixel Pixel::mul(const Pixel& a, const Pixel& b) { Pixel out; Pixel::_mul(a, b, out); return out; }
Pixel Pixel::div(const Pixel& a, double s) { Pixel out; Pixel::_div(a, s, out); return out; }
Pixel Pixel::lerp(const Pixel& a, const Pixel& b, double t) { Pixel out; Pixel::_lerp(a, b, t, out); return out; }
Pixel Pixel::clamp(const Pixel& p) { Pixel out; Pixel::_clamp(p, out); return out; }
double Pixel::luminance(const Pixel& p) { double out; Pixel::_luminance(p, out); return out; }

Pixel Pixel::sum(const Pixel& o) const { return Pixel::sum(*this, o); }
Pixel Pixel::sub(const Pixel& o) const { return Pixel::sub(*this, o); }
Pixel Pixel::mul(double s) const { return Pixel::mul(*this, s); }
Pixel Pixel::mul(const Pixel& o) const { return Pixel::mul(*this, o); }
Pixel Pixel::div(double s) const { return Pixel::div(*this, s); }
Pixel Pixel::lerp(const Pixel& o, double t) const { return Pixel::lerp(*this, o, t); }
Pixel Pixel::clamp() const { return Pixel::clamp(*this); }
double Pixel::luminance() const { return Pixel::luminance(*this); }

double Pixel::getR() const
{
    int i = format.indexR();
    if (i < 0) return 0.0;
    return channels[i];
}

double Pixel::getG() const
{
    int i = format.indexG();
    if (i < 0) return 0.0;
    return channels[i];
}

double Pixel::getB() const
{
    int i = format.indexB();
    if (i < 0) return 0.0;
    return channels[i];
}

double Pixel::getA() const
{
    int i = format.indexA();
    if (i < 0) return 1.0;
    return channels[i];
}

void Pixel::setR(double v)
{
    int i = format.indexR();
    if (i < 0) return;
    channels[i] = v;
}

void Pixel::setG(double v)
{
    int i = format.indexG();
    if (i < 0) return;
    channels[i] = v;
}

void Pixel::setB(double v)
{
    int i = format.indexB();
    if (i < 0) return;
    channels[i] = v;
}

void Pixel::setA(double v)
{
    int i = format.indexA();
    if (i < 0) return;
    channels[i] = v;
}

bool Pixel::hasR() const { return format.hasR(); }
bool Pixel::hasG() const { return format.hasG(); }
bool Pixel::hasB() const { return format.hasB(); }
bool Pixel::hasA() const { return format.hasA(); }

Pixel Pixel::operator+(const Pixel& o) const { return Pixel::sum(*this, o); }
Pixel Pixel::operator-(const Pixel& o) const { return Pixel::sub(*this, o); }
Pixel Pixel::operator*(double s) const { return Pixel::mul(*this, s); }
Pixel Pixel::operator*(const Pixel& o) const { return Pixel::mul(*this, o); }
Pixel Pixel::operator/(double s) const { return Pixel::div(*this, s); }

Pixel Pixel::operator-() const
{
    Pixel out = *this;
    for (auto& c : out.channels) c = -c;
    return out;
}

Pixel& Pixel::operator+=(const Pixel& o) { Pixel::_sum(*this, o, *this); return *this; }
Pixel& Pixel::operator-=(const Pixel& o) { Pixel::_sub(*this, o, *this); return *this; }
Pixel& Pixel::operator*=(double s) { Pixel::_mul(*this, s, *this); return *this; }
Pixel& Pixel::operator*=(const Pixel& o) { Pixel::_mul(*this, o, *this); return *this; }
Pixel& Pixel::operator/=(double s) { Pixel::_div(*this, s, *this); return *this; }

bool Pixel::operator==(const Pixel& o) const
{
    if (format != o.format) return false;
    if (channels.size() != o.channels.size()) return false;
    for (size_t i = 0; i < channels.size(); ++i)
        if (channels[i] != o.channels[i]) return false;
    return true;
}

bool Pixel::operator!=(const Pixel& o) const
{
    return !(*this == o);
}