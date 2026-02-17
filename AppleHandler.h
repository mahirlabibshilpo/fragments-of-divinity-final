#ifndef APPLEHANDLER_H
#define APPLEHANDLER_H

#include "Character.h"
#include "ObstacleHandler.h"
#include "iGraphics.h"

// Variables
struct Apple {
  int x, y;
  bool active;
};
extern Apple apples[20]; // Buffer for multiple apples

extern int applesCollected;
extern int appleImg;
extern int appleSpawnTimer;
extern bool isCaveActive;

#define APPLE_Y 120
#define APPLE_W 40
#define APPLE_H 40
#define APPLE_GAP 80

inline void loadAppleAssets() {
  appleImg = iLoadImage("scores and items\\apple.png");
}

inline void initApples() {
  for (int i = 0; i < 20; i++) {
    apples[i].active = false;
  }
  applesCollected = 0;
}

inline void updateApplePhysics() {
  // 1. Move existing apples
  int activeCount = 0;
  int rightmostX = -100;

  for (int i = 0; i < 20; i++) {
    if (apples[i].active) {
      apples[i].x -= SCROLL_SPD; // Move with background speed
      activeCount++;

      if (apples[i].x > rightmostX)
        rightmostX = apples[i].x;

      if (apples[i].x < -50) {
        apples[i].active = false;
      }
    }
  }

  // 2. Spawn Logic
  static int distSinceLastApple = 0;
  static int nextAppleGap = 300; // Initial gap

  distSinceLastApple += SCROLL_SPD;

  if (distSinceLastApple > nextAppleGap && !isCaveActive) {
    // 1. Ready to spawn a group?
    // To avoid "same frame" overlaps with Obstacles (which spawn at SCREEN_W =
    // 1000), we spawn apples further back at startX = 1300. This ensures that
    // even if an obstacle spawns NOW at 1000, we are behind it. And we check
    // existing obstacles (which are < 1300).

    int groupSize =
        3 + rand() % 4; // 3 to 6 apples (reduced slightly to fit gaps)
    int startX = SCREEN_W + 300;

	int groupWidth = (groupSize * APPLE_GAP);

    // Determine Y position based on Obstacles
    int spawnY = 120; // Default: middle reachable
    bool overlapHigh = false;
    bool overlapLow = false;

    // Check active obstacles for POTENTIAL overlap
    // We look ahead/behind. Since startX is 1300, valid obstacles are [1000,
    // ...]. We really care about obstacles that are "close" to our spawn
    // content. Obstacles move left. Apples move left. Relative position is
    // fixed. We need to check if ANY obstacle is in the range [startX -
    // Padding, startX + Width + Padding]

    for (int i = 0; i < 3; i++) {
      if (obstacles[i].active) {
        int obsLeft = obstacles[i].x;
        int obsRight = obstacles[i].x + 120;

        // Check Collision with buffer
        if (obsRight + 50 > startX && obsLeft < startX + groupWidth + 50) {
          if (obstacles[i].type == 1)
            overlapHigh = true;
          else
            overlapLow = true;
        }
      }
    }

    // Decision Logic
    if (overlapHigh && overlapLow) {
      // Blocked both ways? Delay.
      distSinceLastApple = 0;
      nextAppleGap = 220;
      return;
    } else if (overlapHigh) {
      spawnY = 50; // Low
    } else if (overlapLow) {
      spawnY = 200; // High
    } else {
      // If NO obstacle is detected, it means the coast is clear *visually*.
      // However, an obstacle *might* have just spawned at 1000 (which is <
      // startX 1300). Since 1120 < 1300, there is a gap. But we should vary the
      // height to be interesting.
      spawnY = 50 + rand() % 150;
    }

    // Spawn the group
    int spawnedCount = 0;
    for (int i = 0; i < 20; i++) {
      if (!apples[i].active) {
        apples[i].active = true;
        apples[i].x = startX + (spawnedCount * APPLE_GAP);
        apples[i].y = spawnY;

        spawnedCount++;
        if (spawnedCount >= groupSize)
          break;
      }
    }

    distSinceLastApple = 0;
    // Frequency: 220px to 500px gap
    nextAppleGap = 220 + rand() % (500 - 220 + 1);
  }
}

inline void checkAppleCollision() {
  // Character Hitbox (approximate based on refined logic)
  int cLeft = charX + 50;
  int cRight = charX + charWidth - 50;
  int cTop = charY + charHeight - 20;
  int cBottom = charY;

  for (int i = 0; i < 20; i++) {
    if (apples[i].active) {
      // AABB Collision
      if (cRight > apples[i].x && cLeft < apples[i].x + APPLE_W &&
          cTop > apples[i].y && cBottom < apples[i].y + APPLE_H) {

        apples[i].active = false;
        applesCollected++;
      }
    }
  }
}

inline void drawApples() {
  for (int i = 0; i < 20; i++) {
    if (apples[i].active) {
      iShowImage(apples[i].x, apples[i].y, APPLE_W, APPLE_H,
                 appleImg); // Render in world
    }
  }
}

inline void drawAppleScoreUI() {
  // Top Right Corner
  int uiX = SCREEN_W - 150;
  int uiY = SCREEN_H - 60;

  // Icon
  iShowImage(uiX, uiY, 50, 50, appleImg);

  // Colon
  iSetColor(255, 255, 255);
  iText(uiX + 50, uiY + 10, ":", GLUT_BITMAP_TIMES_ROMAN_24);

  // Score
  char scoreText[10];
  sprintf_s(scoreText, "%d", applesCollected);
  iText(uiX + 70, uiY + 10, scoreText, GLUT_BITMAP_TIMES_ROMAN_24);
}

#endif
