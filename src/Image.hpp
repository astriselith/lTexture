#pragma once

#include <vector>
#include <cstdint>
#include <cstddef>
#include "PixelFormat.hpp"
#include "Pixel.hpp"
#include "Texel.hpp"
#include "Color.hpp"

class Image
{
public:
    int                  width  = 0;
    int                  height = 0;
    PixelFormat          format;
    std::vector<uint8_t> pixels;

    Image() = default;
    Image(int w, int h, PixelFormat fmt);

    bool   empty() const;
    size_t byteSize() const;
    size_t pixelCount() const;

    uint8_t*       data();
    const uint8_t* data() const;

    void resize(int w, int h, PixelFormat fmt);
    void clear(const Pixel& color);
    void clear(const Texel& color);
    void clear(const Color& color);

    Pixel pixel(int x, int y) const;
    void  setPixel(int x, int y, const Pixel& p);

    Texel texel(int x, int y) const;
    void  setTexel(int x, int y, const Texel& t);

    Color color(int x, int y) const;
    void  setColor(int x, int y, const Color& c);

    double getR(int x, int y) const;
    double getG(int x, int y) const;
    double getB(int x, int y) const;
    double getA(int x, int y) const;

    void setR(int x, int y, double v);
    void setG(int x, int y, double v);
    void setB(int x, int y, double v);
    void setA(int x, int y, double v);

    bool operator==(const Image& o) const;
    bool operator!=(const Image& o) const;

private:
    size_t pixelOffset(int x, int y) const;
    double readChannel(int x, int y, int channelIndex) const;
    void   writeChannel(int x, int y, int channelIndex, double v);
};