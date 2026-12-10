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

    Texel sample(float u, float v) const;

private:
    static float wrap(float t, Sampler::WrapMode mode);
    Texel sampleNearest(float u, float v) const;
    Texel sampleBilinear(float u, float v) const;
};