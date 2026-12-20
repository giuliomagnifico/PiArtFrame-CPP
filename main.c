#include <stdlib.h>
#include <signal.h>
#include "EPD_Test.h"
#include "EPD_7in5_V2.h"
#include <time.h>
#include <iostream>
#include <chrono>
#include <unistd.h>  // For sleep()
#include "julia.hpp"

using namespace std;
using namespace chrono;

// Define global variables
static constexpr unsigned long SecondsBetweenImages = 60 * 60;

// SIGINT Handler function
void Handler(int signo) {
    printf("\r\nHandler: exit\r\n");
    DEV_Module_Exit();
    exit(0);
}

int main(void) {
    // Register signal handler
    signal(SIGINT, Handler);

    if (DEV_Module_Init() != 0) {
        return -1;
    }

    printf("e-Paper Init...\r\n");
    EPD_7IN5_V2_Init();
    EPD_7IN5_V2_Clear();
    DEV_Delay_ms(500);

    UWORD Imagesize = ((EPD_7IN5_V2_WIDTH % 8 == 0) ? 
                        (EPD_7IN5_V2_WIDTH / 8) : 
                        (EPD_7IN5_V2_WIDTH / 8 + 1)) * EPD_7IN5_V2_HEIGHT;
    UBYTE *img = NULL;

    if ((img = (UBYTE *) malloc(Imagesize)) == NULL) {
        printf("Failed to allocate image memory...\r\n");
        return -1;
    }

    Paint_NewImage(img, EPD_7IN5_V2_WIDTH, EPD_7IN5_V2_HEIGHT, 0, WHITE);
    Paint_SelectImage(img);

    JuliaSet julia;
    auto nextRefresh = steady_clock::now();

    while (true) {
        cout << "Starting render..." << endl;
        const bool ready = julia.Render(EPD_7IN5_V2_WIDTH, EPD_7IN5_V2_HEIGHT);

        while (steady_clock::now() < nextRefresh) {
            sleep(5);
        }

        if (ready) {
            cout << "Drawing image..." << endl;
            EPD_7IN5_V2_Init();
            EPD_7IN5_V2_Clear();
            DEV_Delay_ms(500);
            EPD_7IN5_V2_Display(img);
            EPD_7IN5_V2_Sleep();
            cout << "Draw completed!" << endl;
        } else {
            cout << "No new image selected. Keeping the current image." << endl;
        }
        nextRefresh = steady_clock::now() + seconds(SecondsBetweenImages);
    }

    free(img);
    return 0;
}