#include "PixelFormat.hpp"

const PixelFormat PixelFormat::R8      {ID_R8};
const PixelFormat PixelFormat::RG8     {ID_RG8};
const PixelFormat PixelFormat::RGB8    {ID_RGB8};
const PixelFormat PixelFormat::RGBA8   {ID_RGBA8};
const PixelFormat PixelFormat::BGRA8   {ID_BGRA8};
const PixelFormat PixelFormat::ARGB8   {ID_ARGB8};
const PixelFormat PixelFormat::R16F    {ID_R16F};
const PixelFormat PixelFormat::RG16F   {ID_RG16F};
const PixelFormat PixelFormat::RGB16F  {ID_RGB16F};
const PixelFormat PixelFormat::RGBA16F {ID_RGBA16F};
const PixelFormat PixelFormat::R32F    {ID_R32F};
const PixelFormat PixelFormat::RG32F   {ID_RG32F};
const PixelFormat PixelFormat::RGB32F  {ID_RGB32F};
const PixelFormat PixelFormat::RGBA32F {ID_RGBA32F};

PixelFormat::PixelFormat() = default;

PixelFormat::PixelFormat(int v)
    : value(v) {}

int PixelFormat::id() const
{
    return value;
}

int PixelFormat::channelCount(int f)
{
    switch (f)
    {
        case ID_R8:
        case ID_R16F:
        case ID_R32F:
            return 1;

        case ID_RG8:
        case ID_RG16F:
        case ID_RG32F:
            return 2;

        case ID_RGB8:
        case ID_RGB16F:
        case ID_RGB32F:
            return 3;

        case ID_RGBA8:
        case ID_BGRA8:
        case ID_ARGB8:
        case ID_RGBA16F:
        case ID_RGBA32F:
            return 4;
    }
    return 0;
}

int PixelFormat::bytesPerChannel(int f)
{
    switch (f)
    {
        case ID_R8:
        case ID_RG8:
        case ID_RGB8:
        case ID_RGBA8:
        case ID_BGRA8:
        case ID_ARGB8:
            return 1;

        case ID_R16F:
        case ID_RG16F:
        case ID_RGB16F:
        case ID_RGBA16F:
            return 2;

        case ID_R32F:
        case ID_RG32F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return 4;
    }
    return 0;
}

int PixelFormat::bytesPerPixel(int f)
{
    return channelCount(f) * bytesPerChannel(f);
}

bool PixelFormat::isFloatingPoint(int f)
{
    switch (f)
    {
        case ID_R16F:
        case ID_RG16F:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_R32F:
        case ID_RG32F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return true;
        default:
            return false;
    }
}

bool PixelFormat::hasR(int f)
{
    switch (f)
    {
        case ID_R8:
        case ID_RG8:
        case ID_RGB8:
        case ID_RGBA8:
        case ID_BGRA8:
        case ID_ARGB8:
        case ID_R16F:
        case ID_RG16F:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_R32F:
        case ID_RG32F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return true;
        default:
            return false;
    }
}

bool PixelFormat::hasG(int f)
{
    switch (f)
    {
        case ID_RG8:
        case ID_RGB8:
        case ID_RGBA8:
        case ID_BGRA8:
        case ID_ARGB8:
        case ID_RG16F:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_RG32F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return true;
        default:
            return false;
    }
}

bool PixelFormat::hasB(int f)
{
    switch (f)
    {
        case ID_RGB8:
        case ID_RGBA8:
        case ID_BGRA8:
        case ID_ARGB8:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return true;
        default:
            return false;
    }
}

bool PixelFormat::hasA(int f)
{
    switch (f)
    {
        case ID_RGBA8:
        case ID_BGRA8:
        case ID_ARGB8:
        case ID_RGBA16F:
        case ID_RGBA32F:
            return true;
        default:
            return false;
    }
}

int PixelFormat::indexR(int f)
{
    switch (f)
    {
        case ID_R8:
        case ID_RG8:
        case ID_RGB8:
        case ID_RGBA8:
        case ID_R16F:
        case ID_RG16F:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_R32F:
        case ID_RG32F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return 0;
        case ID_BGRA8:
            return 2;
        case ID_ARGB8:
            return 1;
        default:
            return -1;
    }
}

int PixelFormat::indexG(int f)
{
    switch (f)
    {
        case ID_RG8:
        case ID_RGB8:
        case ID_RGBA8:
        case ID_BGRA8:
        case ID_RG16F:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_RG32F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return 1;
        case ID_ARGB8:
            return 2;
        default:
            return -1;
    }
}

int PixelFormat::indexB(int f)
{
    switch (f)
    {
        case ID_RGB8:
        case ID_RGBA8:
        case ID_RGB16F:
        case ID_RGBA16F:
        case ID_RGB32F:
        case ID_RGBA32F:
            return 2;
        case ID_BGRA8:
            return 0;
        case ID_ARGB8:
            return 3;
        default:
            return -1;
    }
}

int PixelFormat::indexA(int f)
{
    switch (f)
    {
        case ID_RGBA8:
        case ID_RGBA16F:
        case ID_RGBA32F:
            return 3;
        case ID_BGRA8:
            return 3;
        case ID_ARGB8:
            return 0;
        default:
            return -1;
    }
}

int PixelFormat::channelCount() const { return channelCount(value); }
int PixelFormat::bytesPerChannel() const { return bytesPerChannel(value); }
int PixelFormat::bytesPerPixel() const { return bytesPerPixel(value); }

bool PixelFormat::isFloatingPoint() const { return isFloatingPoint(value); }

bool PixelFormat::hasR() const { return hasR(value); }
bool PixelFormat::hasG() const { return hasG(value); }
bool PixelFormat::hasB() const { return hasB(value); }
bool PixelFormat::hasA() const { return hasA(value); }

int PixelFormat::indexR() const { return indexR(value); }
int PixelFormat::indexG() const { return indexG(value); }
int PixelFormat::indexB() const { return indexB(value); }
int PixelFormat::indexA() const { return indexA(value); }

bool PixelFormat::operator==(const PixelFormat& o) const
{
    return value == o.value;
}

bool PixelFormat::operator!=(const PixelFormat& o) const
{
    return !(*this == o);
}