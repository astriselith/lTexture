#pragma once

#include <string>
#include "Image.hpp"
#include "PixelFormat.hpp"

class ImageFile
{
public:
    static Image load(const std::string &path,
                      int width,
                      int height,
                      PixelFormat format);

    static void write(const std::string &path, const Image &img);
};