#ifndef CHARACTER_H
#define CHARACTER_H

#include "iGraphics.h"

// Character Global Variables
extern int charX; // Adjusted starting position
extern int charY;
extern int charWidth;
extern int charHeight;

extern int charFrameIndex;
extern bool isCharMoving;
extern int lives;
extern bool isInvincible;
extern int invincibilityTimer;

// Animation Speed Control
extern int charAnimSpeed; // Adjust this to change speed (Higher = Slower)
extern int charAnimCounter;

// Jump & Bend Variables
extern bool isJumping;
extern bool isBending;
extern int jumpSpeed;        // Peak naturally at 180
extern int gravity;          // Gravity effect
extern int verticalVelocity; // Current vertical speed
extern int groundY;          // Ground level
extern int originalHeight;
extern int bendHeight;     // Reduced height for bending
extern int jumpImageIndex; // 0: Start, 1: Mid, 2: Land

// Helpers defined in CharacterCustomization.h (expected to be included in main)
extern int getSelectedCharacterImage(int frameIndex);
extern int getSelectedCharacterJumpImage(int jumpIndex);

// Movement helpers
inline void moveCharRight() {
  if (charX + charWidth < 1000) { // Screen Width Boundary (1000)
    charX += 20;                  // Increased Speed
  }
}

inline void moveCharLeft() {
  if (charX > 0) { // Left Boundary
    charX -= 20;   // Increased Speed
  }
}

inline void stopCharMovement() {
  charFrameIndex = 0; // Reset frame to stand/first image
}

// Draw character
inline void drawCharacter() {
  if (isInvincible && (invincibilityTimer / 5) % 2 == 0) {
    // Skip drawing to create blink effect
    return;
  }

  if (isJumping) {
    int currentJumpImg = 0;
    if (verticalVelocity > 0)
      currentJumpImg = 0; // jump1
    else if (verticalVelocity > -10)
      currentJumpImg = 1; // jump2
    else
      currentJumpImg = 2; // jump3

    int frame = getSelectedCharacterJumpImage(currentJumpImg);
    if (frame != -1) {
      iShowImage(charX, charY, charWidth, charHeight, frame);
    }
  } else {
    int frame = getSelectedCharacterImage(charFrameIndex);
    if (frame != -1) {
      iShowImage(charX, charY, charWidth, charHeight, frame);
    }
  }
}

// Update character movement based on key states (called by timer)
inline void updateCharacterMovement() {
  bool isMoving = false;
  if (isSpecialKeyPressed(GLUT_KEY_RIGHT) ||
      isSpecialKeyPressed(GLUT_KEY_LEFT)) {
    isMoving = true;
  }

  // Set animation speed: much faster (2) when moving, slower (6) when idle
  // This emphasizes the "motion" through image change frequency
  int currentAnimSpeed = isMoving ? 2 : 6;

  // Always animate if not jumping (constant motion, even when bending)
  if (!isJumping) {
    charAnimCounter++;
    if (charAnimCounter >= currentAnimSpeed) {
      charAnimCounter = 0;
      charFrameIndex++;
      if (charFrameIndex >= 9) { // Loop 1-8
        charFrameIndex = 1;
      }
    }
  }

  // --- JUMP LOGIC ---
  if (isJumping) {
    charY += verticalVelocity;
    // Cap height per teammate code
    if (charY > 180) {
      charY = 180;
      if (verticalVelocity > 0)
        verticalVelocity = 0;
    }
    verticalVelocity -= gravity;

    // Horizontal momentum during jump
    if (charX + charWidth < 1000) {
      charX += 12; // Reduced momentum
    }

    if (charY <= groundY) {
      charY = groundY;
      isJumping = false;
      verticalVelocity = 0;
    }
  } else {
    if (isSpecialKeyPressed(GLUT_KEY_UP)) {
      isJumping = true;
      verticalVelocity = jumpSpeed;
      if (isBending) {
        isBending = false;
        charHeight = originalHeight;
      }
    }
  }

  // --- BEND LOGIC ---
  if (!isJumping) {
    if (isSpecialKeyPressed(GLUT_KEY_DOWN)) {
      if (!isBending) {
        isBending = true;
        charHeight = bendHeight;
        charY = groundY;
      }
    } else {
      if (isBending) {
        isBending = false;
        charHeight = originalHeight;
      }
    }
  }

  // Control Mapping: Right -> Forward (Increase X), Left -> Backward (Decrease
  // X)
  if (isSpecialKeyPressed(GLUT_KEY_RIGHT)) {
    moveCharRight(); // Forward
  } else if (isSpecialKeyPressed(GLUT_KEY_LEFT)) {
    moveCharLeft(); // Backward
  }
}

inline void updateCharacterAnimation() {}

#endif
