#pragma once

#include "Image.hpp"
#include "Sampler.hpp"
#include "Texel.hpp"

class Texture
{
public:
    Image   image;
    Sampler sampler;

    Texture() = default;
    Texture(const Image& img, const Sampler& s = Sampler{});

    int  width() const;
    int  height() const;
    bool empty() const;

    Texel sample(double u, double v) const;

private:
    static double wrap(double t, Sampler::WrapMode mode);
    Texel sampleNearest(double u, double v) const;
    Texel sampleBilinear(double u, double v) const;
};