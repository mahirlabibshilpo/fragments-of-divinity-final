#ifndef MAINMENU_H
#define MAINMENU_H

#include "iGraphics.h"

// Asset Variables
extern int mainMenuBG;
extern int btnStart, btnSettings, btnCustomization, btnExit;

// Button Dimensions
struct Button {
  int x, y;
  int w, h;
};
extern Button bStart, bSettings, bCustomization, bExit;

inline void loadMainMenuAssets() {
  // Loading Background
  // Note: Paths are relative to the project/executable location.
  // Based on "images fod" folder structure.
  mainMenuBG = iLoadImage("images fod\\menu\\main menu\\demo1.jpg");

  // Loading Buttons
  btnStart =
      iLoadImage("images fod\\menu\\main menu\\buttons\\start button.png");
  btnSettings =
      iLoadImage("images fod\\menu\\main menu\\buttons\\settings button.png");
  btnCustomization = iLoadImage(
      "images fod\\menu\\main menu\\buttons\\customization button.png");
  btnExit = iLoadImage("images fod\\menu\\main menu\\buttons\\exit button.png");

  // Initializing Button Positions (Scaled for 1000x600)
  // Original X~200 -> 330. Original Y~250 -> 375.
  // Sizes 220x45 -> 360x65 approx

  int bw = 360;
  int bh = 65;
  int bx = 320; // Centered-ish

  bStart.w = bw;
  bStart.h = bh;
  bStart.x = bx;
  bStart.y = 375;

  bCustomization.w = bw;
  bCustomization.h = bh;
  bCustomization.x = bx;
  bCustomization.y = 300;

  bSettings.w = bw;
  bSettings.h = bh;
  bSettings.x = bx;
  bSettings.y = 225;

  bExit.w = bw;
  bExit.h = bh;
  bExit.x = bx;
  bExit.y = 150;
}

inline void drawMainMenu() {
  iShowImage(0, 0, 1000, 600, mainMenuBG);

  // Draw Buttons
  // Using iShowImage for buttons since they are loaded as textures
  // Use iShowImage with alpha if PNGs have transparency (iGraphics handles this
  // if iLoadImage uses stbi)
  iShowImage(bStart.x, bStart.y, bStart.w, bStart.h, btnStart);
  iShowImage(bCustomization.x, bCustomization.y, bCustomization.w,
             bCustomization.h, btnCustomization);
  iShowImage(bSettings.x, bSettings.y, bSettings.w, bSettings.h, btnSettings);
  iShowImage(bExit.x, bExit.y, bExit.w, bExit.h, btnExit);
}

// Returns the state to switch to, or -1 if no change
// 1: PLAY (GAME), 2: SETTINGS (placeholder), 3: CUSTOMIZATION, 4: EXIT
inline int handleMainMenuMouse(int mx, int my) {
  if (mx >= bStart.x && mx <= bStart.x + bStart.w && my >= bStart.y &&
      my <= bStart.y + bStart.h) {
    return 1; // Start Game
  }
  if (mx >= bCustomization.x && mx <= bCustomization.x + bCustomization.w &&
      my >= bCustomization.y && my <= bCustomization.y + bCustomization.h) {
    return 3;
  }
  if (mx >= bSettings.x && mx <= bSettings.x + bSettings.w &&
      my >= bSettings.y && my <= bSettings.y + bSettings.h) {
    return 2;
  }
  if (mx >= bExit.x && mx <= bExit.x + bExit.w && my >= bExit.y &&
      my <= bExit.y + bExit.h) {
    exit(0);
  }
  return -1;
}

#endif
