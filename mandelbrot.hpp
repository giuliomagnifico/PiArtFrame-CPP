#include "DEV_Config.h"
#include <random>

class MandelbrotSet {
public:
    bool Render(UWORD width, UWORD height);

private:
    static constexpr int SignatureSize = 20 * 12;
    static constexpr int HistorySize = 6;
    static constexpr int ZoneCount = 5;
    int zones[ZoneCount] = {0, 1, 2, 3, 4};
    int nextZone = ZoneCount;
    int lastZone = -1;
    std::mt19937 random{std::random_device{}()};
    UBYTE history[HistorySize][SignatureSize];
    int historyCount = 0;
    int nextSignature = 0;
};
