#include "ImageFile.hpp"

#include <fstream>
#include <stdexcept>

Image ImageFile::load(const std::string &path,
                      int width,
                      int height,
                      PixelFormat format)
{
    Image img(width, height, format);

    std::ifstream f(path, std::ios::binary);
    if (!f.is_open())
        throw std::runtime_error("ImageFile::load: não abriu " + path);

    size_t expected = img.byteSize();
    f.read(reinterpret_cast<char *>(img.data()), (std::streamsize)expected);

    if ((std::streamsize)f.gcount() != (std::streamsize)expected)
        throw std::runtime_error("ImageFile::load: " + path + " tem menos bytes que o esperado");

    return img;
}

void ImageFile::write(const std::string &path, const Image &img)
{
    std::ofstream f(path, std::ios::binary);
    if (!f.is_open())
        throw std::runtime_error("ImageFile::write: não abriu " + path);

    f.write(reinterpret_cast<const char *>(img.data()), (std::streamsize)img.byteSize());
}