#include "Texture.hpp"
#include "Math.hpp"

Texture::Texture(const Image& img, const Sampler& s)
    : image(img), sampler(s) {}

int  Texture::width() const { return image.width; }
int  Texture::height() const { return image.height; }
bool Texture::empty() const { return image.empty(); }

double Texture::wrap(double t, Sampler::WrapMode mode)
{
    switch (mode.id())
    {
        case Sampler::WrapMode::ID_Repeat:
            return t - Math::floor(t);

        case Sampler::WrapMode::ID_Clamp:
            return Math::clamp(t, 0.0, 1.0);

        case Sampler::WrapMode::ID_Mirror:
        {
            double t2 = t - 2.0 * Math::floor(t * 0.5);
            return t2 > 1.0 ? 2.0 - t2 : t2;
        }

        case Sampler::WrapMode::ID_MirrorOnce:
        {
            if (t < -1.0 || t > 1.0)
                t = Math::clamp(t, -1.0, 1.0);
            return t < 0.0 ? -t : t;
        }
    }
    return t;
}

Texel Texture::sampleNearest(double u, double v) const
{
    int x = (int)(u * image.width);
    int y = (int)(v * image.height);

    if (x < 0) x = 0;
    if (y < 0) y = 0;
    if (x >= image.width)  x = image.width  - 1;
    if (y >= image.height) y = image.height - 1;

    return image.texel(x, y);
}

Texel Texture::sampleBilinear(double u, double v) const
{
    double xf = u * image.width  - 0.5;
    double yf = v * image.height - 0.5;

    int x0 = (int)Math::floor(xf);
    int y0 = (int)Math::floor(yf);
    int x1 = x0 + 1;
    int y1 = y0 + 1;

    double tx = xf - (double)x0;
    double ty = yf - (double)y0;

    auto fetch = [&](int x, int y) -> Texel {
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= image.width)  x = image.width  - 1;
        if (y >= image.height) y = image.height - 1;
        return image.texel(x, y);
    };

    Texel c00 = fetch(x0, y0);
    Texel c10 = fetch(x1, y0);
    Texel c01 = fetch(x0, y1);
    Texel c11 = fetch(x1, y1);

    Texel top = Texel::lerp(c00, c10, tx);
    Texel bot = Texel::lerp(c01, c11, tx);

    return Texel::lerp(top, bot, ty);
}

Texel Texture::sample(double u, double v) const
{
    u = wrap(u, sampler.wrapU);
    v = wrap(v, sampler.wrapV);

    if (sampler.magFilter.id() == Sampler::FilterMode::ID_Nearest)
        return sampleNearest(u, v);

    return sampleBilinear(u, v);
}