#ifndef OBSTACLEHANDLER_H
#define OBSTACLEHANDLER_H

#include "iGraphics.h"
#include <stdlib.h>

// Variables
extern int obs1, obs2, obs3;
extern int obstacleSpawnTimer;
extern bool isCaveActive;

// Screen dimensions needed for logic
#define SCREEN_W 1000
#define SCREEN_H 600
#ifndef SCROLL_SPD
#define SCROLL_SPD 3
#endif

struct Obstacle {
  int x, y;
  int type; // 1, 2, 3
  bool active;
};
extern Obstacle obstacles[3];

inline void loadObstacleAssets() {
  obs1 = iLoadImage("obs img\\obs1.bmp");
  obs2 = iLoadImage("obs img\\obs2.bmp");
  obs3 = iLoadImage("obs img\\obs3.bmp");
}

inline void initObstacles() {
  for (int i = 0; i < 3; i++) {
    obstacles[i].active = false;
  }
}

// Obstacle Settings
extern int obsGapMin; // Increased for better spacing variation
extern int obsGapMax;
extern int obsHighY; // Lowered from 250
extern int obsLowY;

inline void updateObstaclePhysics() {
  // 1. Update existing obstacles
  int activeCount = 0;
  for (int i = 0; i < 3; i++) {
    if (obstacles[i].active) {
      obstacles[i].x -= SCROLL_SPD;
      activeCount++;

      // If obstacle goes off screen
      if (obstacles[i].x < -150) {
        obstacles[i].active = false;
        activeCount--;
      }
    }
  }

  // 2. Distance-based Spawning Logic
  static int distSinceLast = 0;
  static int nextSpawnGap = 300; // Initial gap

  distSinceLast += SCROLL_SPD;

  // If we have fewer than 3 obstacles (Relaxed limit to prevent empty screens)
  if (activeCount < 3 && !isCaveActive) {
    if (distSinceLast > nextSpawnGap) {
      // Attempt to spawn immediately when gap is met (Removed rand % 50 check)
      for (int i = 0; i < 3; i++) {
        if (!obstacles[i].active) {
          obstacles[i].active = true;
          obstacles[i].x = SCREEN_W;
          obstacles[i].type = (rand() % 3) + 1;
          // Adjustable Y coordinates
          obstacles[i].y = (obstacles[i].type == 1) ? obsHighY : obsLowY;

          distSinceLast = 0; // Reset timer
          // Set next gap randomly
          nextSpawnGap = obsGapMin + rand() % (obsGapMax - obsGapMin + 1);
          break;
        }
      }
    }
  }
}

inline void drawObstacles() {
  for (int i = 0; i < 3; i++) {
    if (obstacles[i].active) {
      if (obstacles[i].type == 1)
        iShowImage(obstacles[i].x, obstacles[i].y, 120, 120, obs1);
      else if (obstacles[i].type == 2)
        iShowImage(obstacles[i].x, obstacles[i].y, 120, 80, obs2);
      else
        iShowImage(obstacles[i].x, obstacles[i].y, 120, 120, obs3);
    }
  }
}

#endif
