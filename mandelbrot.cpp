#include "mandelbrot.hpp"
#include "GUI_Paint.h"

#include <algorithm>
#include <cmath>
#include <iterator>

namespace {
constexpr int PreviewWidth = 100;
constexpr int PreviewHeight = 60;
constexpr int MaxAttempts = 15;
constexpr int AttemptsPerZone = 3;

struct View {
    double x;
    double y;
    double width;
};

constexpr View OriginalViews[] = {
    {-1.399, 0.013, 0.024},
    {-1.394, 0.014, 0.026},
    {-1.402, 0.006, 0.020},
};

constexpr View AdditionalViews[] = {
    {-1.352458, 0.065328, 0.016840},
    {-1.251328, 0.111929, 0.022588},
    {-1.195898, 0.184353, 0.017312},
    {-0.145339, 0.842542, 0.017470},
};

bool isBlack(double x, double y, int iterations) {
    double real = x;
    double imaginary = y;
    for (int i = 0; i < iterations; ++i) {
        const double nextReal = real * real - imaginary * imaginary + x;
        imaginary = 2.0 * real * imaginary + y;
        real = nextReal;
        if (real * real + imaginary * imaginary > 4.0) {
            return false;
        }
    }
    return true;
}

void render(const View &view, int width, int height, double aspectRatio,
            int iterations, UBYTE *preview) {
    const double viewHeight = view.width / aspectRatio;
    const double left = view.x - view.width / 2.0;
    const double top = view.y - viewHeight / 2.0;
    const double dx = view.width / width;
    const double dy = viewHeight / height;

    for (int y = 0; y < height; ++y) {
        const double imaginary = top + y * dy;
        for (int x = 0; x < width; ++x) {
            const bool black = isBlack(left + x * dx, imaginary, iterations);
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

bool MandelbrotSet::Render(UWORD width, UWORD height) {
    static int zones[] = {0, 1, 2, 3, 4};
    constexpr int ZoneCount = std::size(zones);
    static_assert(ZoneCount == 1 + std::size(AdditionalViews));
    static int nextZone = ZoneCount;
    static int lastZone = -1;

    const double aspectRatio = static_cast<double>(width) / height;
    std::uniform_real_distribution<double> unit(0.0, 1.0);
    std::uniform_int_distribution<int> pickOriginal(0, std::size(OriginalViews) - 1);
    UBYTE preview[PreviewWidth * PreviewHeight];

    if (nextZone == ZoneCount) {
        do {
            std::shuffle(zones, zones + ZoneCount, random);
        } while (zones[0] == lastZone);
        nextZone = 0;
    }

    for (int attempt = 0; attempt < MaxAttempts; ++attempt) {
        if (attempt > 0 && attempt % AttemptsPerZone == 0) {
            std::rotate(zones + nextZone, zones + nextZone + 1, zones + ZoneCount);
            if (nextZone == 0 && zones[0] == lastZone) {
                std::rotate(zones, zones + 1, zones + ZoneCount);
            }
        }
        const int zone = zones[nextZone];
        View view = zone == 0 ? OriginalViews[pickOriginal(random)] : AdditionalViews[zone - 1];
        // Explore around the branch-like regions chosen for the frame.
        view.x += (unit(random) - 0.5) * view.width * 0.8;
        view.y += (unit(random) - 0.5) * view.width * 0.5;
        view.width *= std::pow(2.0, 2.0 * unit(random) - 1.0);

        const int iterations =
            115 + static_cast<int>(42 * std::max(0.0, std::log10(0.024 / view.width)));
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
        lastZone = zone;
        ++nextZone;
        std::copy(signature, signature + SignatureSize, history[nextSignature]);
        nextSignature = (nextSignature + 1) % HistorySize;
        if (historyCount < HistorySize) {
            ++historyCount;
        }
        return true;
    }
    return false;
}

void explore_branch_like_areas(double & zoom_factor, double & pan_x, double & pan_y) {

	if(zoom_factor > 1000.0) {

		pan_x += 0.01 * ((rand() % 2 == 0) ? 1 : -1);
		pan_y += 0.01 * ((rand() % 2 == 0) ? 1 : -1);
	} else {

		zoom_factor *= 0.9;
	}
}

int max_iterations(double zoom_level, double escape_time_gradient) {
	if(zoom_level > 800.0) {

		if(escape_time_gradient > 0.5) { 
			return 1500; 
		}
		return 1000; 
	}

	if(zoom_level < 100.0 && escape_time_gradient < 0.1) {
		return 100; 
	}
	return 500; 
}
