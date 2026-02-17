#ifndef CHARACTERCUSTOMIZATION_H
#define CHARACTERCUSTOMIZATION_H

#include "iGraphics.h"
#include <stdio.h>

// Defined in CustomizationMenu.h
extern int selectedCharacter;

// Variables to store image assets for each character
extern int arynWalk[10];
extern int kaelWalk[10];
extern int leoraWalk[10];

extern int arynJump[3];
extern int kaelJump[3];
extern int leoraJump[3];

// Load all character assets at startup
inline void loadCharacterCustomizationAssets() {
  char filename[100];

  // Load Aryn Images (aryn1.png to aryn10.png)
  for (int i = 0; i < 10; i++) {
    sprintf_s(filename, "aryn\\aryn%d.png", i + 1);
    arynWalk[i] = iLoadImage(filename);
  }
  for (int i = 0; i < 3; i++) {
    sprintf_s(filename, "aryn\\arynjump%d.png", i + 1);
    arynJump[i] = iLoadImage(filename);
  }

  // Load Default Character Images (Frame1.png to Frame10.png)
  for (int i = 0; i < 10; i++) {
    sprintf_s(filename, "Character\\Frame%d.png", i + 1);
    kaelWalk[i] = iLoadImage(filename);
  }
  for (int i = 0; i < 3; i++) {
    sprintf_s(filename, "Character\\kaerojump%d.png", i + 1);
    kaelJump[i] = iLoadImage(filename);
  }

  // Load Leora Images (leora1.png to leora10.png)
  for (int i = 0; i < 10; i++) {
    sprintf_s(filename, "Leora\\leora%d.png", i + 1);
    leoraWalk[i] = iLoadImage(filename);
  }
  for (int i = 0; i < 3; i++) {
    sprintf_s(filename, "Leora\\leorajump%d.png", i + 1);
    leoraJump[i] = iLoadImage(filename);
  }
}

// Helper to get the correct frame based on selection
// selectedCharacter is defined in CustomizationMenu.h
// 0: Aryn, 1: Kael, 2: Leora
inline int getSelectedCharacterImage(int frameIndex) {
  if (frameIndex < 0 || frameIndex >= 10)
    return -1; // Safety check

  if (selectedCharacter == 0) {
    return arynWalk[frameIndex];
  } else if (selectedCharacter == 1) {
    return kaelWalk[frameIndex];
  } else if (selectedCharacter == 2) {
    return leoraWalk[frameIndex];
  }
  return kaelWalk[frameIndex]; // Fallback
}

inline int getSelectedCharacterJumpImage(int jumpIndex) {
  if (jumpIndex < 0 || jumpIndex >= 3)
    return -1;

  if (selectedCharacter == 0) {
    return arynJump[jumpIndex];
  } else if (selectedCharacter == 1) {
    return kaelJump[jumpIndex];
  } else if (selectedCharacter == 2) {
    return leoraJump[jumpIndex];
  }
  return kaelJump[jumpIndex];
}

#endif
