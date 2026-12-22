#include "DEV_Config.h"
#include <random>

class MandelbrotSet {
public:
    bool Render(UWORD width, UWORD height);

private:
    static constexpr int SignatureSize = 20 * 12;
    static constexpr int HistorySize = 6;
    std::mt19937 random{std::random_device{}()};
    int initialView = 0;
    UBYTE history[HistorySize][SignatureSize];
    int historyCount = 0;
    int nextSignature = 0;
};
