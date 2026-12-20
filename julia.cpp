#include "julia.hpp"
#include "GUI_Paint.h"

#include <algorithm>
#include <cmath>
#include <iostream>

namespace {
constexpr int PreviewWidth = 100;
constexpr int PreviewHeight = 60;
constexpr int MaxAttempts = 12;

struct View {
    double real;
    double imaginary;
    double x;
    double y;
    double width;
};

bool isBlack(double real, double imaginary, const View &view, int iterations) {
    for (int i = 0; i < iterations; ++i) {
        const double realSquared = real * real;
        const double imaginarySquared = imaginary * imaginary;
        if (realSquared + imaginarySquared > 4.0) {
            return false;
        }
        imaginary = 2.0 * real * imaginary + view.imaginary;
        real = realSquared - imaginarySquared + view.real;
    }
    return real * real + imaginary * imaginary <= 4.0;
}

void render(const View &view, int width, int height, double aspectRatio,
            int iterations, UBYTE *preview) {
    const double viewHeight = view.width / aspectRatio;
    const double left = view.x - view.width / 2.0;
    const double top = view.y - viewHeight / 2.0;
    const double dx = view.width / width;
    const double dy = viewHeight / height;

    for (int y = 0; y < height; ++y) {
        const double imaginary = top + (y + 0.5) * dy;
        for (int x = 0; x < width; ++x) {
            const bool black = isBlack(left + (x + 0.5) * dx, imaginary, view, iterations);
            if (preview) {
                preview[y * width + x] = black;
            } else {
                Paint_SetPixel(x, y, black ? BLACK : WHITE);
            }
        }
    }
}

bool hasDetail(const UBYTE *preview) {
    int black = 0;
    int edges = 0;
    for (int y = 0; y < PreviewHeight; ++y) {
        for (int x = 0; x < PreviewWidth; ++x) {
            const int index = y * PreviewWidth + x;
            black += preview[index];
            if ((x > 0 && preview[index] != preview[index - 1]) ||
                (y > 0 && preview[index] != preview[index - PreviewWidth])) {
                ++edges;
            }
        }
    }
    const int pixels = PreviewWidth * PreviewHeight;
    return black >= pixels * 5 / 100 && black <= pixels * 85 / 100 &&
           edges >= 60 && edges <= pixels / 5;
}
}

bool JuliaSet::Render(UWORD width, UWORD height) {
    const double aspectRatio = static_cast<double>(width) / height;
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    UBYTE preview[PreviewWidth * PreviewHeight];

    for (int attempt = 0; attempt < MaxAttempts; ++attempt) {
        // Explore the region favored by the original framing.
        const View view{-0.8, 0.145, -1.5 + unit(random), -0.5 + unit(random),
                        0.85 * std::pow(0.08, unit(random))};

        const int iterations = 48 + static_cast<int>(42 * std::max(0.0, std::log10(3.2 / view.width)));
        render(view, PreviewWidth, PreviewHeight, aspectRatio, iterations, preview);
        if (!hasDetail(preview)) {
            continue;
        }

        UBYTE signature[SignatureSize];
        for (int y = 0; y < 12; ++y) {
            for (int x = 0; x < 20; ++x) {
                int black = 0;
                for (int dy = 0; dy < 5; ++dy) {
                    for (int dx = 0; dx < 5; ++dx) {
                        black += preview[(y * 5 + dy) * PreviewWidth + x * 5 + dx];
                    }
                }
                signature[y * 20 + x] = black;
            }
        }

        bool similar = false;
        for (int i = 0; i < historyCount; ++i) {
            int difference = 0;
            for (int j = 0; j < SignatureSize; ++j) {
                difference += std::abs(signature[j] - history[i][j]);
            }
            if (difference < SignatureSize * 2) {
                similar = true;
                break;
            }
        }
        if (similar) {
            continue;
        }

        render(view, width, height, aspectRatio, iterations, nullptr);
        std::cout << "Selected Julia view: x=" << view.x << " y=" << view.y
                  << " width=" << view.width << std::endl;
        std::copy(signature, signature + SignatureSize, history[nextSignature]);
        nextSignature = (nextSignature + 1) % HistorySize;
        if (historyCount < HistorySize) ++historyCount;
        return true;
    }
    return false;
}
