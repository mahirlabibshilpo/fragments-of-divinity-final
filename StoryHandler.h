#ifndef STORYHANDLER_H
#define STORYHANDLER_H

#include "iGraphics.h"
#include <stdio.h>

// Story Asset Handles
extern int initialStoryImages[12];
extern int level1IntroImage;
extern int level2IntroImage, level3IntroImage, level4IntroImage;
extern int level1StoryImages[3];
extern int levelSelectionBG;
extern int level1BtnImg, level2BtnImg, level3BtnImg, level4BtnImg;
extern int nextBtnImg, skipBtnImg, homeBtnImg, prevBtnImg;

struct LevelButton {
  int x, y, w, h;
};
extern LevelButton lvl1Btn, lvl2Btn, lvl3Btn, lvl4Btn;

// Story State
extern int initialStoryIndex;
extern int level1StoryIndex;
extern int storyTimerCount;

// Button dimensions and position (Lower Right Corner)
// Screen 1000x600
#define btnStoryW 180
#define btnStoryH 55
#define nextBtnX 820
#define nextBtnY 80
#define prevBtnX 20
#define prevBtnY 20
#define skipBtnX 820
#define skipBtnY 20
#define homeBtnX 20
#define homeBtnY 500
#define homeBtnW 80
#define homeBtnH 80

// Note: Function definitions are kept here for simplicity as per user's small
// header pattern, but relying on iGraphics.h being included in iMain.cpp before
// this file.

inline void loadStoryAssets() {
  char path[100];

  // Initial Story
  for (int i = 0; i < 12; i++) {
    sprintf_s(path, "story\\initial story\\%d.png", i + 1);
    initialStoryImages[i] = iLoadImage(path);
  }

  // Level 1 Intro
  level1IntroImage = iLoadImage("story\\level 1\\frontpage.png");

  // Other Level Intros
  level2IntroImage = iLoadImage("story\\level 2\\frontpage2.png");
  level3IntroImage = iLoadImage("story\\level 3\\frontpage3.png");
  level4IntroImage = iLoadImage("story\\level 4\\frontpage4.png");

  // Level 1 Story
  for (int i = 0; i < 3; i++) {
    sprintf_s(path, "story\\level 1\\%d.png", i + 1);
    level1StoryImages[i] = iLoadImage(path);
  }

  // Level Selection Assets
  levelSelectionBG = iLoadImage("story\\level btn bg.png");
  level1BtnImg = iLoadImage("story\\l1 btn.png");
  level2BtnImg = iLoadImage("story\\l2 btn.png");
  level3BtnImg = iLoadImage("story\\l3 btn.png");
  level4BtnImg = iLoadImage("story\\l4 btn.png");

  // Buttons
  nextBtnImg = iLoadImage("story\\next button.png");
  skipBtnImg = iLoadImage("story\\skip button.png");
  homeBtnImg = iLoadImage("story\\home icon button.png");
  prevBtnImg = iLoadImage("story\\previous button.png");

  // Initialize Level Selection Buttons
  lvl1Btn.w = 330;
  lvl1Btn.h = 100;
  lvl1Btn.x = 300 - lvl1Btn.w / 2;
  lvl1Btn.y = 425 - lvl1Btn.h / 2;

  lvl2Btn.w = 330;
  lvl2Btn.h = 100;
  lvl2Btn.x = 300 - lvl2Btn.w / 2;
  lvl2Btn.y = 175 - lvl2Btn.h / 2;

  lvl3Btn.w = 330;
  lvl3Btn.h = 100;
  lvl3Btn.x = 700 - lvl3Btn.w / 2;
  lvl3Btn.y = 425 - lvl3Btn.h / 2;

  lvl4Btn.w = 330;
  lvl4Btn.h = 180;
  lvl4Btn.x = 700 - lvl4Btn.w / 2;
  lvl4Btn.y = 175 - lvl4Btn.h / 2;
}

inline void drawHomeButton() {
  iShowImage(homeBtnX, homeBtnY, homeBtnW, homeBtnH, homeBtnImg);
}

inline void drawLevelSelection() {
  iShowImage(0, 0, 1000, 600, levelSelectionBG);
  drawHomeButton();

  // Four buttons with individual dimensions
  iShowImage(lvl1Btn.x, lvl1Btn.y, lvl1Btn.w, lvl1Btn.h, level1BtnImg);
  iShowImage(lvl2Btn.x, lvl2Btn.y, lvl2Btn.w, lvl2Btn.h, level2BtnImg);
  iShowImage(lvl3Btn.x, lvl3Btn.y, lvl3Btn.w, lvl3Btn.h, level3BtnImg);
  iShowImage(lvl4Btn.x, lvl4Btn.y, lvl4Btn.w, lvl4Btn.h, level4BtnImg);
}

inline void drawInitialStory() {
  if (initialStoryIndex < 12) {
    iShowImage(0, 0, 1000, 600, initialStoryImages[initialStoryIndex]);
    drawHomeButton();

    // Draw Buttons in lower right
    iShowImage(nextBtnX, nextBtnY, btnStoryW, btnStoryH, nextBtnImg);
    iShowImage(prevBtnX, prevBtnY, btnStoryW, btnStoryH, prevBtnImg);
    iShowImage(skipBtnX, skipBtnY, btnStoryW, btnStoryH, skipBtnImg);
  }
}

inline void drawLevel1Intro() {
  iShowImage(0, 0, 1000, 600, level1IntroImage);
  drawHomeButton();

  // Draw Navigation Buttons
  iShowImage(nextBtnX, nextBtnY, btnStoryW, btnStoryH, nextBtnImg);
  iShowImage(prevBtnX, prevBtnY, btnStoryW, btnStoryH, prevBtnImg);
  iShowImage(skipBtnX, skipBtnY, btnStoryW, btnStoryH, skipBtnImg);
}

inline void drawLevel2Intro() {
  iShowImage(0, 0, 1000, 600, level2IntroImage);
  drawHomeButton();

  // Draw Navigation Buttons
  iShowImage(nextBtnX, nextBtnY, btnStoryW, btnStoryH, nextBtnImg);
  iShowImage(prevBtnX, prevBtnY, btnStoryW, btnStoryH, prevBtnImg);
  iShowImage(skipBtnX, skipBtnY, btnStoryW, btnStoryH, skipBtnImg);
}

inline void drawLevel3Intro() {
  iShowImage(0, 0, 1000, 600, level3IntroImage);
  drawHomeButton();

  // Draw Navigation Buttons
  iShowImage(nextBtnX, nextBtnY, btnStoryW, btnStoryH, nextBtnImg);
  iShowImage(prevBtnX, prevBtnY, btnStoryW, btnStoryH, prevBtnImg);
  iShowImage(skipBtnX, skipBtnY, btnStoryW, btnStoryH, skipBtnImg);
}

inline void drawLevel4Intro() {
  iShowImage(0, 0, 1000, 600, level4IntroImage);
  drawHomeButton();

  // Draw Navigation Buttons
  iShowImage(nextBtnX, nextBtnY, btnStoryW, btnStoryH, nextBtnImg);
  iShowImage(prevBtnX, prevBtnY, btnStoryW, btnStoryH, prevBtnImg);
  iShowImage(skipBtnX, skipBtnY, btnStoryW, btnStoryH, skipBtnImg);
}

inline void drawLevel1Story() {
  if (level1StoryIndex < 3) {
    iShowImage(0, 0, 1000, 600, level1StoryImages[level1StoryIndex]);

    // Draw Buttons
    iShowImage(nextBtnX, nextBtnY, btnStoryW, btnStoryH, nextBtnImg);
    iShowImage(skipBtnX, skipBtnY, btnStoryW, btnStoryH, skipBtnImg);
  }
}

inline int handleStoryMouse(int mx, int my) {
  if (mx >= nextBtnX && mx <= nextBtnX + btnStoryW && my >= nextBtnY &&
      my <= nextBtnY + btnStoryH) {
    return 1; // Next
  }
  if (mx >= prevBtnX && mx <= prevBtnX + btnStoryW && my >= prevBtnY &&
      my <= prevBtnY + btnStoryH) {
    return 3; // Previous
  }
  if (mx >= skipBtnX && mx <= skipBtnX + btnStoryW && my >= skipBtnY &&
      my <= skipBtnY + btnStoryH) {
    return 2; // Skip
  }
  return 0;
}

inline int handleLevelSelectionMouse(int mx, int my) {
  // L1
  if (mx >= lvl1Btn.x && mx <= lvl1Btn.x + lvl1Btn.w && my >= lvl1Btn.y &&
      my <= lvl1Btn.y + lvl1Btn.h)
    return 1;
  // L2
  if (mx >= lvl2Btn.x && mx <= lvl2Btn.x + lvl2Btn.w && my >= lvl2Btn.y &&
      my <= lvl2Btn.y + lvl2Btn.h)
    return 2;
  // L3
  if (mx >= lvl3Btn.x && mx <= lvl3Btn.x + lvl3Btn.w && my >= lvl3Btn.y &&
      my <= lvl3Btn.y + lvl3Btn.h)
    return 3;
  // L4
  if (mx >= lvl4Btn.x && mx <= lvl4Btn.x + lvl4Btn.w && my >= lvl4Btn.y &&
      my <= lvl4Btn.y + lvl4Btn.h)
    return 4;

  return 0;
}

inline int handleHomeButtonMouse(int mx, int my) {
  if (mx >= homeBtnX && mx <= homeBtnX + homeBtnW && my >= homeBtnY &&
      my <= homeBtnY + homeBtnH) {
    return 1;
  }
  return 0;
}

#endif
