// em Texture/main.cpp
#include <cstdio>
#include "Image.hpp"
#include "Texture.hpp"
#include "Math.hpp"

int main()
{
    Image img(8, 8, PixelFormat::RGBA8);

    for (int y = 0; y < 8; ++y)
        for (int x = 0; x < 8; ++x)
            img.setPixel(x, y, Pixel{PixelFormat::RGBA8,
                                     (double)x / 7.0,
                                     (double)y / 7.0,
                                     0.0,
                                     1.0});

    Sampler s;
    s.magFilter = Sampler::FilterMode::Linear;
    s.wrapU = Sampler::WrapMode::Clamp;
    s.wrapV = Sampler::WrapMode::Clamp;

    Texture tex(img, s);

    // Amostra bilinear no centro
    Pixel p = tex.sample(0.5, 0.5);
    std::printf("sample(0.5, 0.5): r=%.3f g=%.3f b=%.3f a=%.3f\n",
                p.getR(), p.getG(), p.getB(), p.getA());

    // Amostra nos cantos
    Pixel p00 = tex.sample(0.0, 0.0);
    Pixel p11 = tex.sample(1.0, 1.0);
    std::printf("canto 00: r=%.3f g=%.3f\n", p00.getR(), p00.getG());
    std::printf("canto 11: r=%.3f g=%.3f\n", p11.getR(), p11.getG());

    // Wrap repeat
    Sampler sr = s;
    sr.wrapU = Sampler::WrapMode::Repeat;
    Texture texR(img, sr);
    Pixel pw = texR.sample(1.5, 1.5);
    std::printf("wrap repeat (1.5, 1.5): r=%.3f g=%.3f\n", pw.getR(), pw.getG());

    return 0;
}