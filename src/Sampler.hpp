#pragma once

#include <cstdint>

class Sampler
{
public:
    class WrapMode
    {
    public:
        static constexpr int ID_Repeat     = 0;
        static constexpr int ID_Clamp      = 1;
        static constexpr int ID_Mirror     = 2;
        static constexpr int ID_MirrorOnce = 3;

        static const WrapMode Repeat;
        static const WrapMode Clamp;
        static const WrapMode Mirror;
        static const WrapMode MirrorOnce;

        WrapMode();
        explicit WrapMode(int v);

        int id() const;

        bool operator==(const WrapMode& o) const;
        bool operator!=(const WrapMode& o) const;

    private:
        int value = ID_Repeat;
    };

    class FilterMode
    {
    public:
        static constexpr int ID_Nearest = 0;
        static constexpr int ID_Linear  = 1;

        static const FilterMode Nearest;
        static const FilterMode Linear;

        FilterMode();
        explicit FilterMode(int v);

        int id() const;

        bool operator==(const FilterMode& o) const;
        bool operator!=(const FilterMode& o) const;

    private:
        int value = ID_Linear;
    };

    WrapMode   wrapU      = WrapMode::Repeat;
    WrapMode   wrapV      = WrapMode::Repeat;
    FilterMode minFilter  = FilterMode::Linear;
    FilterMode magFilter  = FilterMode::Linear;
    FilterMode mipFilter  = FilterMode::Linear;
    bool       useMipmaps = false;

    Sampler() = default;

    static Sampler repeat();
    static Sampler clamp();
    static Sampler nearest();

    bool operator==(const Sampler& o) const;
    bool operator!=(const Sampler& o) const;
};