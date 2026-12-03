#pragma once

class PixelFormat
{
public:
    static constexpr int ID_R8      = 9;
    static constexpr int ID_RG8     = 16;
    static constexpr int ID_RGB8    = 23;
    static constexpr int ID_RGBA8   = 37;
    static constexpr int ID_BGRA8   = 44;
    static constexpr int ID_ARGB8   = 51;
    static constexpr int ID_R16F    = 95;
    static constexpr int ID_RG16F   = 96;
    static constexpr int ID_RGB16F  = 97;
    static constexpr int ID_RGBA16F = 98;
    static constexpr int ID_R32F    = 100;
    static constexpr int ID_RG32F   = 103;
    static constexpr int ID_RGB32F  = 106;
    static constexpr int ID_RGBA32F = 109;

    static const PixelFormat R8;
    static const PixelFormat RG8;
    static const PixelFormat RGB8;
    static const PixelFormat RGBA8;
    static const PixelFormat BGRA8;
    static const PixelFormat ARGB8;
    static const PixelFormat R16F;
    static const PixelFormat RG16F;
    static const PixelFormat RGB16F;
    static const PixelFormat RGBA16F;
    static const PixelFormat R32F;
    static const PixelFormat RG32F;
    static const PixelFormat RGB32F;
    static const PixelFormat RGBA32F;

    PixelFormat();
    explicit PixelFormat(int v);

    int id() const;

    static int channelCount(int f);
    static int bytesPerChannel(int f);
    static int bytesPerPixel(int f);
    static bool isFloatingPoint(int f);
    static bool hasR(int f);
    static bool hasG(int f);
    static bool hasB(int f);
    static bool hasA(int f);
    static int indexR(int f);
    static int indexG(int f);
    static int indexB(int f);
    static int indexA(int f);

    int channelCount() const;
    int bytesPerChannel() const;
    int bytesPerPixel() const;
    bool isFloatingPoint() const;
    bool hasR() const;
    bool hasG() const;
    bool hasB() const;
    bool hasA() const;
    int indexR() const;
    int indexG() const;
    int indexB() const;
    int indexA() const;

    bool operator==(const PixelFormat& o) const;
    bool operator!=(const PixelFormat& o) const;

private:
    int value = ID_RGBA8;
};