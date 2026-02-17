#ifndef BACKGROUNDHANDLER_H
#define BACKGROUNDHANDLER_H

#include "iGraphics.h"

// Variables
extern int selectedWeather;

extern int bG1, bG2, bG3, bG4;
extern int sbG1, sbG2, sbG3, sbG4;
extern int wbG1, wbG2, wbG3, wbG4;

extern int bGX; // background X position

// Screen dimensions needed for logic (Redefining or assuming these match iMain)
// Ideally pass these or define in a common header. For now, matching iMain.
#define SCREEN_W 1000
#define SCREEN_H 600
#ifndef SCROLL_SPD
#define SCROLL_SPD 3
#endif

inline void loadBackgroundAssets() {
  // Rainy (Default/Existing)
  bG1 = iLoadImage("background img\\bG1.bmp");
  bG2 = iLoadImage("background img\\bG2.bmp");
  bG3 = iLoadImage("background img\\bG3.bmp");
  bG4 = iLoadImage("background img\\bG4.bmp");

  // Summer
  sbG1 = iLoadImage("background img\\sbG1.bmp");
  sbG2 = iLoadImage("background img\\sbG2.bmp");
  sbG3 = iLoadImage("background img\\sbG3.bmp");
  sbG4 = iLoadImage("background img\\sbG4.bmp");

  // Winter
  wbG1 = iLoadImage("background img\\wbG1.bmp");
  wbG2 = iLoadImage("background img\\wbG2.bmp");
  wbG3 = iLoadImage("background img\\wbG3.bmp");
  wbG4 = iLoadImage("background img\\wbG4.bmp");
}

inline void autoScrollRecursive() {
  bGX -= SCROLL_SPD; // move background left
  // wrap for infinite scrolling
  if (bGX <= -3 * SCREEN_W)
    bGX = 0;
}

inline void drawBackground() {
  if (selectedWeather == 0) { // Summer
    iShowImage(bGX, 0, SCREEN_W, SCREEN_H, sbG1);
    iShowImage(bGX + SCREEN_W, 0, SCREEN_W, SCREEN_H, sbG2);
    iShowImage(bGX + 2 * SCREEN_W, 0, SCREEN_W, SCREEN_H, sbG3);
    iShowImage(bGX + 3 * SCREEN_W, 0, SCREEN_W, SCREEN_H, sbG4);
  } else if (selectedWeather == 1) { // Rainy
    iShowImage(bGX, 0, SCREEN_W, SCREEN_H, bG1);
    iShowImage(bGX + SCREEN_W, 0, SCREEN_W, SCREEN_H, bG2);
    iShowImage(bGX + 2 * SCREEN_W, 0, SCREEN_W, SCREEN_H, bG3);
    iShowImage(bGX + 3 * SCREEN_W, 0, SCREEN_W, SCREEN_H, bG4);
  } else if (selectedWeather == 2) { // Winter
    iShowImage(bGX, 0, SCREEN_W, SCREEN_H, wbG1);
    iShowImage(bGX + SCREEN_W, 0, SCREEN_W, SCREEN_H, wbG2);
    iShowImage(bGX + 2 * SCREEN_W, 0, SCREEN_W, SCREEN_H, wbG3);
    iShowImage(bGX + 3 * SCREEN_W, 0, SCREEN_W, SCREEN_H, wbG4);
  }
}

#endif
