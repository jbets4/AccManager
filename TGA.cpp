#include "TGA.h"
#include <iostream>
#include <algorithm>

// Read a TGA file
Image readTGA(const std::string& filename) {
    std::ifstream file(filename, std::ios::binary);
    if (!file.is_open()) { // extra check just in case
        std::cerr << "Failed to open: " << filename << std::endl;
        exit(1); // maybe use error instead?
    }

    Image image;
    file.read(reinterpret_cast<char*>(&image.header), sizeof(Header));
    int totalPixels = image.header.width * image.header.height;
    image.pixels.resize(totalPixels);
    file.read(reinterpret_cast<char*>(image.pixels.data()), totalPixels * sizeof(Pixel));
    return image;
}

// Write an image to a TGA file
void writeTGA(const std::string& filename, const Image& image) {
    std::ofstream file(filename, std::ios::binary);
    if (!file) { std::cerr << "Failed to write: " << filename << std::endl; return; }
    file.write(reinterpret_cast<const char*>(&image.header), sizeof(Header));
    file.write(reinterpret_cast<const char*>(image.pixels.data()), image.pixels.size() * sizeof(Pixel));
}

// Multiply two images channel by channel
Image multiply(const Image& top, const Image& bottom) {
    Image result = bottom;
    for (size_t i = 0; i < result.pixels.size(); i++) {
        result.pixels[i].red = clamp(static_cast<int>(std::round(
            (top.pixels[i].red / 255.0f) * (bottom.pixels[i].red / 255.0f) * 255.0f
        )));
        result.pixels[i].green = clamp(static_cast<int>(std::round(
            (top.pixels[i].green / 255.0f) * (bottom.pixels[i].green / 255.0f) * 255.0f
        )));
        result.pixels[i].blue = clamp(static_cast<int>(std::round(
            (top.pixels[i].blue / 255.0f) * (bottom.pixels[i].blue / 255.0f) * 255.0f
        )));
    }
    return result;
}

// Subtract bottom from top
Image subtract(const Image& top, const Image& bottom) {
    Image result = bottom; // just reusing memory
    for (size_t i = 0; i < result.pixels.size(); ++i) {
        result.pixels[i].red = clamp(top.pixels[i].red - bottom.pixels[i].red);
        result.pixels[i].green = clamp(top.pixels[i].green - bottom.pixels[i].green);
        result.pixels[i].blue = clamp(top.pixels[i].blue - bottom.pixels[i].blue);
    }
    return result;
}

// Screen blending
Image screen(const Image& top, const Image& bottom) {
    Image result = bottom;
    for (size_t i = 0; i < result.pixels.size(); i++) {
        result.pixels[i].red = clamp(static_cast<int>(std::round(
            (1.0f - (1.0f - top.pixels[i].red / 255.0f) * (1.0f - bottom.pixels[i].red / 255.0f)) * 255.0f
        )));
        result.pixels[i].green = clamp(static_cast<int>(std::round(
            (1.0f - (1.0f - top.pixels[i].green / 255.0f) * (1.0f - bottom.pixels[i].green / 255.0f)) * 255.0f
        )));
        result.pixels[i].blue = clamp(static_cast<int>(std::round(
            (1.0f - (1.0f - top.pixels[i].blue / 255.0f) * (1.0f - bottom.pixels[i].blue / 255.0f)) * 255.0f
        )));
    }
    return result;
}


// Overlay blend
Image overlay(const Image& top, const Image& bottom) {
    Image result = bottom;
    for (size_t i = 0; i < result.pixels.size(); i++) {
        float topRed = top.pixels[i].red / 255.0f;
        float botRed = bottom.pixels[i].red / 255.0f;
        float redBlend = (botRed <= 0.5f) ? (2 * topRed * botRed) : (1 - 2 * (1 - topRed) * (1 - botRed));
        result.pixels[i].red = clamp(static_cast<int>(std::round(redBlend * 255.0f)));

        float topGreen = top.pixels[i].green / 255.0f;
        float botGreen = bottom.pixels[i].green / 255.0f;
        float greenBlend = (botGreen <= 0.5f) ? (2 * topGreen * botGreen) : (1 - 2 * (1 - topGreen) * (1 - botGreen));
        result.pixels[i].green = clamp(static_cast<int>(std::round(greenBlend * 255.0f)));

        float topBlue = top.pixels[i].blue / 255.0f;
        float botBlue = bottom.pixels[i].blue / 255.0f;
        float blueBlend = (botBlue <= 0.5f) ? (2 * topBlue * botBlue) : (1 - 2 * (1 - topBlue) * (1 - botBlue));
        result.pixels[i].blue = clamp(static_cast<int>(std::round(blueBlend * 255.0f)));
    }
    return result;
}


// Clamp color to [0, 255]
unsigned char clamp(int value) {
    if (value < 0) return 0;
    if (value > 255) return 255;
    return static_cast<unsigned char>(value); // could simplify but leaving it verbose // human touch
}

// Combine R, G, B channels
Image combine(const Image& red, const Image& green, const Image& blue) {
    Image result = red;
    for (size_t i = 0; i < result.pixels.size(); i++) {
        result.pixels[i].green = green.pixels[i].green;
        result.pixels[i].blue = blue.pixels[i].blue;
    }
    return result;
}

// Vertical flip
Image flip(const Image& img) {
    Image result = img;
    std::vector<Pixel> temp;
    for (int i = result.pixels.size() - 1; i >= 0; i--) {
        temp.push_back(result.pixels[i]);
    }
    result.pixels = temp;
    return result;
}


// Keep only red
Image onlyRed(const Image& img) {
    Image result = img;
    for (auto& p : result.pixels) {
        p.green = 0;
        p.blue = 0;
    }
    return result;
}

Image onlyGreen(const Image& img) {
    Image result = img;
    for (auto& p : result.pixels) {
        p.red = 0;
        p.blue = 0;
    }
    return result;
}

Image onlyBlue(const Image& img) {
    Image result = img;
    for (auto& p : result.pixels) {
        p.red = 0;
        p.green = 0;
    }
    return result;
}

// Add to red
void addRed(Image& img, int value) {
    for (auto& p : img.pixels) p.red = clamp(p.red + value);
}

void addGreen(Image& img, int value) {
    for (auto& p : img.pixels) p.green = clamp(p.green + value);
}

void addBlue(Image& img, int value) {
    for (auto& p : img.pixels) p.blue = clamp(p.blue + value);
}

// Scale RGB
void scaleRed(Image& img, float factor) {
    for (auto& p : img.pixels) p.red = clamp((int)(p.red * factor));
}

void scaleGreen(Image& img, float factor) {
    for (auto& p : img.pixels) p.green = clamp((int)(p.green * factor));
}

void scaleBlue(Image& img, float factor) {
    for (auto& p : img.pixels) p.blue = clamp((int)(p.blue * factor));
}
