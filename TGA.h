#ifndef PROJECT2_TGA_H
#define PROJECT2_TGA_H

#include <fstream>
#include <vector>

// Header data for .tga files
#pragma pack(push, 1)
struct Header {
    char idLength;
    char colorMapType;
    char dataTypeCode;
    short colorMapOrigin;
    short colorMapLength;
    char colorMapDepth;
    short xOrigin;
    short yOrigin;
    short width;
    short height;
    char bitsPerPixel;
    char imageDescriptor;
};
#pragma pack(pop)

// Pixel in BGR format
struct Pixel {
    unsigned char blue;
    unsigned char green;
    unsigned char red;
};

// Image data struct
struct Image {
    Header header;
    std::vector<Pixel> pixels;
};

// File I/O
Image readTGA(const std::string& filename);
void writeTGA(const std::string& filename, const Image& image);

// Blending
Image multiply(const Image& top, const Image& bottom);
Image subtract(const Image& top, const Image& bottom);
Image screen(const Image& top, const Image& bottom);
Image overlay(const Image& top, const Image& bottom);

// Clamp helper
unsigned char clamp(int value);

// Milestone 2 funcs
Image combine(const Image& red, const Image& green, const Image& blue);
Image flip(const Image& img);
void addRed(Image& img, int value);
void addGreen(Image& img, int value);
void addBlue(Image& img, int value);
void scaleRed(Image& img, float factor);
void scaleGreen(Image& img, float factor);
void scaleBlue(Image& img, float factor);
Image onlyRed(const Image& img);
Image onlyGreen(const Image& img);
Image onlyBlue(const Image& img);

#endif // PROJECT2_TGA_H

