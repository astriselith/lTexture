#include "Image.hpp"
#include "Math.hpp"

Image::Image(int w, int h, PixelFormat fmt)
{
    resize(w, h, fmt);
}

bool Image::empty() const
{
    return width == 0 || height == 0 || pixels.empty();
}

size_t Image::byteSize() const
{
    return pixels.size();
}

size_t Image::pixelCount() const
{
    return (size_t)width * (size_t)height;
}

uint8_t* Image::data() { return pixels.data(); }
const uint8_t* Image::data() const { return pixels.data(); }

void Image::resize(int w, int h, PixelFormat fmt)
{
    width  = w;
    height = h;
    format = fmt;
    pixels.resize((size_t)w * (size_t)h * (size_t)format.bytesPerPixel());
}

void Image::clear(const Pixel& color)
{
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            setPixel(x, y, color);
}

void Image::clear(const Texel& color)
{
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            setTexel(x, y, color);
}

void Image::clear(const Color& color)
{
    for (int y = 0; y < height; ++y)
        for (int x = 0; x < width; ++x)
            setColor(x, y, color);
}

size_t Image::pixelOffset(int x, int y) const
{
    return ((size_t)y * (size_t)width + (size_t)x) * (size_t)format.bytesPerPixel();
}

double Image::readChannel(int x, int y, int channelIndex) const
{
    if (channelIndex < 0)
        return 0.0;

    const uint8_t* p = pixels.data() + pixelOffset(x, y);

    if (!format.isFloatingPoint())
    {
        return (double)p[channelIndex] / 255.0;
    }

    int bpc = format.bytesPerChannel();

    if (bpc == 2)
    {
        uint16_t raw = (uint16_t)p[channelIndex * 2]
                     | ((uint16_t)p[channelIndex * 2 + 1] << 8);

        uint16_t sign = (raw >> 15) & 0x1;
        uint16_t exp  = (raw >> 10) & 0x1F;
        uint16_t mant = raw & 0x3FF;

        if (exp == 0)
        {
            double v = (double)mant / 1024.0;
            v *= Math::pow(2.0, -14.0);
            return sign ? -v : v;
        }
        if (exp == 31)
        {
            return mant ? Math::NAN_VALUE : (sign ? -Math::INF : Math::INF);
        }

        double v = 1.0 + (double)mant / 1024.0;
        v *= Math::pow(2.0, (double)exp - 15.0);
        return sign ? -v : v;
    }

    if (bpc == 4)
    {
        uint32_t raw = (uint32_t)p[channelIndex * 4]
                     | ((uint32_t)p[channelIndex * 4 + 1] << 8)
                     | ((uint32_t)p[channelIndex * 4 + 2] << 16)
                     | ((uint32_t)p[channelIndex * 4 + 3] << 24);

        float f;
        static_assert(sizeof(float) == 4, "float must be 32-bit");
        __builtin_memcpy(&f, &raw, 4);
        return (double)f;
    }

    return 0.0;
}

void Image::writeChannel(int x, int y, int channelIndex, double v)
{
    if (channelIndex < 0)
        return;

    uint8_t* p = pixels.data() + pixelOffset(x, y);

    if (!format.isFloatingPoint())
    {
        double c = Math::clamp(v, 0.0, 1.0);
        p[channelIndex] = (uint8_t)(c * 255.0 + 0.5);
        return;
    }

    int bpc = format.bytesPerChannel();

    if (bpc == 2)
    {
        float f = (float)v;

        uint32_t bits;
        __builtin_memcpy(&bits, &f, 4);

        uint32_t sign = (bits >> 31) & 0x1;
        int32_t  exp  = (int32_t)((bits >> 23) & 0xFF) - 127;
        uint32_t mant = bits & 0x7FFFFF;

        uint16_t half;

        if (exp > 15)
        {
            half = (uint16_t)((sign << 15) | (0x1F << 10));
        }
        else if (exp < -14)
        {
            half = (uint16_t)(sign << 15);
        }
        else
        {
            uint16_t hExp  = (uint16_t)(exp + 15);
            uint16_t hMant = (uint16_t)(mant >> 13);
            half = (uint16_t)((sign << 15) | (hExp << 10) | hMant);
        }

        p[channelIndex * 2]     = (uint8_t)(half & 0xFF);
        p[channelIndex * 2 + 1] = (uint8_t)((half >> 8) & 0xFF);
        return;
    }

    if (bpc == 4)
    {
        float f = (float)v;
        uint32_t bits;
        __builtin_memcpy(&bits, &f, 4);

        p[channelIndex * 4]     = (uint8_t)(bits & 0xFF);
        p[channelIndex * 4 + 1] = (uint8_t)((bits >> 8) & 0xFF);
        p[channelIndex * 4 + 2] = (uint8_t)((bits >> 16) & 0xFF);
        p[channelIndex * 4 + 3] = (uint8_t)((bits >> 24) & 0xFF);
        return;
    }
}

Pixel Image::pixel(int x, int y) const
{
    Pixel out;
    out.format = format;
    out.channels.resize(format.channelCount());

    for (int c = 0; c < format.channelCount(); ++c)
        out.channels[c] = readChannel(x, y, c);

    return out;
}

void Image::setPixel(int x, int y, const Pixel& p)
{
    for (int c = 0; c < format.channelCount(); ++c)
        writeChannel(x, y, c, p.channels[c]);
}

Texel Image::texel(int x, int y) const
{
    Texel out;

    if (format.hasR()) out.r = readChannel(x, y, format.indexR());
    if (format.hasG()) out.g = readChannel(x, y, format.indexG());
    if (format.hasB()) out.b = readChannel(x, y, format.indexB());
    out.a = format.hasA() ? readChannel(x, y, format.indexA()) : 1.0;

    return out;
}

void Image::setTexel(int x, int y, const Texel& t)
{
    if (format.hasR()) writeChannel(x, y, format.indexR(), t.r);
    if (format.hasG()) writeChannel(x, y, format.indexG(), t.g);
    if (format.hasB()) writeChannel(x, y, format.indexB(), t.b);
    if (format.hasA()) writeChannel(x, y, format.indexA(), t.a);
}

Color Image::color(int x, int y) const
{
    Texel t = texel(x, y);
    return Color{t.r, t.g, t.b, t.a};
}

void Image::setColor(int x, int y, const Color& c)
{
    setTexel(x, y, Texel{c.r, c.g, c.b, c.a});
}

double Image::getR(int x, int y) const { return readChannel(x, y, format.indexR()); }
double Image::getG(int x, int y) const { return readChannel(x, y, format.indexG()); }
double Image::getB(int x, int y) const { return readChannel(x, y, format.indexB()); }
double Image::getA(int x, int y) const { return readChannel(x, y, format.indexA()); }

void Image::setR(int x, int y, double v) { writeChannel(x, y, format.indexR(), v); }
void Image::setG(int x, int y, double v) { writeChannel(x, y, format.indexG(), v); }
void Image::setB(int x, int y, double v) { writeChannel(x, y, format.indexB(), v); }
void Image::setA(int x, int y, double v) { writeChannel(x, y, format.indexA(), v); }

bool Image::operator==(const Image& o) const
{
    return width == o.width
        && height == o.height
        && format == o.format
        && pixels == o.pixels;
}

bool Image::operator!=(const Image& o) const
{
    return !(*this == o);
}