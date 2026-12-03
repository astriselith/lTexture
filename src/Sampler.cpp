#include "Sampler.hpp"

const Sampler::WrapMode Sampler::WrapMode::Repeat    {ID_Repeat};
const Sampler::WrapMode Sampler::WrapMode::Clamp     {ID_Clamp};
const Sampler::WrapMode Sampler::WrapMode::Mirror    {ID_Mirror};
const Sampler::WrapMode Sampler::WrapMode::MirrorOnce{ID_MirrorOnce};

Sampler::WrapMode::WrapMode() = default;

Sampler::WrapMode::WrapMode(int v)
    : value(v) {}

int Sampler::WrapMode::id() const
{
    return value;
}

bool Sampler::WrapMode::operator==(const WrapMode& o) const
{
    return value == o.value;
}

bool Sampler::WrapMode::operator!=(const WrapMode& o) const
{
    return !(*this == o);
}

const Sampler::FilterMode Sampler::FilterMode::Nearest {ID_Nearest};
const Sampler::FilterMode Sampler::FilterMode::Linear  {ID_Linear};

Sampler::FilterMode::FilterMode() = default;

Sampler::FilterMode::FilterMode(int v)
    : value(v) {}

int Sampler::FilterMode::id() const
{
    return value;
}

bool Sampler::FilterMode::operator==(const FilterMode& o) const
{
    return value == o.value;
}

bool Sampler::FilterMode::operator!=(const FilterMode& o) const
{
    return !(*this == o);
}

Sampler Sampler::repeat()
{
    return Sampler{};
}

Sampler Sampler::clamp()
{
    Sampler s;
    s.wrapU = WrapMode::Clamp;
    s.wrapV = WrapMode::Clamp;
    return s;
}

Sampler Sampler::nearest()
{
    Sampler s;
    s.minFilter = FilterMode::Nearest;
    s.magFilter = FilterMode::Nearest;
    return s;
}

bool Sampler::operator==(const Sampler& o) const
{
    return wrapU == o.wrapU
        && wrapV == o.wrapV
        && minFilter == o.minFilter
        && magFilter == o.magFilter
        && mipFilter == o.mipFilter
        && useMipmaps == o.useMipmaps;
}

bool Sampler::operator!=(const Sampler& o) const
{
    return !(*this == o);
}