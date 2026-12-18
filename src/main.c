/// @file main.c
/// @brief Attempt at recreating the renderer that Tsoding made in this video: https://www.youtube.com/watch?v=hKXsGZGeOic
///        Modified to support quad rendering and added some helper structs/functions

#include <stdio.h>
#define _USE_MATH_DEFINES //? corecrt requires this in order to use defined macros like M_PI
#include <math.h>
#undef _USE_MATH_DEFINES
#include <signal.h>

//? usleep isn't available on clang-windows, so took a reimplementation from stackoverflow (see: `./vendor/usleep.c`)
#include "usleep.c"
#include "render.h"

//? QoL macros
#define RGB "\033[48;2;%d;%d;%dm"
#define RESET "\033[0m"
#define SETY "\033[%dA"
#define SETX "\033[%dD"
#define SHOW_CURSOR "\033[?25h"
#define HIDE_CURSOR "\033[?25l"
#define CLEAR_TERMINAL "\033[2J\033[H"

//? Handle <C+c> gracefully
static void handle_sigint(int signal_number) {
    printf(SHOW_CURSOR);
    printf(RESET);
    printf(CLEAR_TERMINAL);
    printf("Exited program with <C+c>.\n");
    exit(signal_number);
}

static int clamp(int value, int min, int max) {
    if(value > max) return max;
    if(value < min) return min;
    return value;
}

int main(void) {
    //? register SIGINT handler
    signal(SIGINT, handle_sigint);

    //? resolution variables
    int scale = 5;
    int width = 20 * scale;
    int height = 10 * scale;

    //? define points
    Point2D TL = (Point2D){
        0,
        0,
        (Color24){ 255,   0,   0 } //? red
    };
    Point2D TR = (Point2D){
        width,
        0,
        (Color24){   0, 255,   0 } //? blue
    };
    Point2D BR = (Point2D){
        width,
        height,
        (Color24){   0,   0, 255 } //? green
    };
    Point2D BL = (Point2D){
        0,
        height,
        (Color24){ 100, 100,   0 } //? orange
    };

    //? define triangles
    Triangle tri1 = (Triangle) { &TL, &TR, &BR }; //? 1-2-3 triangle
    Triangle tri2 = (Triangle) { &TL, &BR, &BL }; //? 1-3-4 triangle

    int frames_elapsed = 0;

    // --- Render Loop ---
    for(;;) {
        printf(HIDE_CURSOR);
        // --- Render Step ---
        for (int y = 0; y < height; ++y) {
            for (int x = 0; x < width; ++x) {
                //? build current point for convenience
                Point2D current_point = (Point2D){x, y};

                //? trilinear interpolation between 3 points of the quad
                TriLerpData tlerp1 = trilerp(current_point, tri1);
                TriLerpData tlerp2 = trilerp(current_point, tri2);
                
                //? verify that the system of equations is correct
                if (!verify_trilerp(tlerp1) && !verify_trilerp(tlerp2)) {
                    printf(" ");
                    continue;
                }

                //? set color channels
                if(in_bounds(current_point, tri1)) { //? inside tri1
                    int red_channel = tlerp1.u1 * TL.c.r + tlerp1.u2 * TR.c.r + tlerp1.u3 * BR.c.r;
                    int green_channel = tlerp1.u1 * TL.c.g + tlerp1.u2 * TR.c.g + tlerp1.u3 * BR.c.g;
                    int blue_channel = tlerp1.u1 * TL.c.b + tlerp1.u2 * TR.c.b + tlerp1.u3 * BR.c.b;
                    printf(RGB " " RESET, red_channel, green_channel, blue_channel);
                } else if(in_bounds(current_point, tri2)) { //? inside tri2
                    int red_channel = tlerp2.u1 * TL.c.r + tlerp2.u2 * BR.c.r + tlerp2.u3 * BL.c.r;
                    int green_channel = tlerp2.u1 * TL.c.g + tlerp2.u2 * BR.c.g + tlerp2.u3 * BL.c.g;
                    int blue_channel = tlerp2.u1 * TL.c.b + tlerp2.u2 * BR.c.b + tlerp2.u3 * BL.c.b;
                    printf(RGB " " RESET, red_channel, green_channel, blue_channel);
                } else { //? outside of quad
                    printf(" ");
                    continue;
                }
            }
            printf("\n"); //? begin drawing next line
        }
        //? reset cursor position
        printf(SETY, height);
        printf(SETX, width);

        //? reset terminal color
        printf(RESET);

        //? animate colors
        TL.c = (Color24){ clamp(TL.c.r - (5 * roundf(sinf(frames_elapsed * M_PI / (255 / 5)))), 0, 255), 0, 0 };

        //? animate positions
        TL.x = clamp(TL.x + 2, 0, width - 10);
        TR.y = clamp(TR.y + 1, 0, height - 10);
        BR.x = clamp(BR.x - 2, 5, width);
        BL.y = clamp(BL.y - 1, 5, height);

        //? frame time delay
        usleep(16*1000);
        frames_elapsed++;
    }

    //! Unreachable
    printf(SHOW_CURSOR);
    return 0;
}