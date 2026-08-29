#ifndef JULIA_HPP
#define JULIA_HPP

#include "DEV_Config.h"

class JuliaSet {
public:
    void InitJuliaSet();
    void Render(UWORD xResolution, UWORD yResolution);
    void SetRender(UBYTE *image);
    void ZoomOnInterestingArea();

private:
    bool IsJuliaPoint(double x, double y, int iterations);
    double GetImprovedUniformnessOfArea(double fW, double fH, int xOffset, int yOffset, int wDiv, int hDiv);

    UBYTE *rendered = nullptr;
    double w = 4.0;
    double h = 2.0;
    double x = 0.0;
    double y = 0.0;
    UWORD renderedResX = 0;
    UWORD renderedResY = 0;
    static constexpr double panFactor = 0.05;
};

#endif
