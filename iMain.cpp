#include "AppleHandler.h"
#include "BackgroundHandler.h"
#include "Character.h"
#include "CharacterCustomization.h"
#include "CustomizationMenu.h"
#include "IQ.h"
#include "LevelCompleteHandler.h"
#include "LifeHandler.h"
#include "MainMenu.h"
#include "ObstacleHandler.h"
#include "PauseMenu.h"
#include "SettingsMenu.h"
#include "StoryHandler.h"
#include "WeatherHandler.h" // Added WeatherHandler
#include "cave.h"
#include "iGraphics.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* -------------------- CONSTANTS -------------------- */
#define screenWidth 1000
#define screenHeight 600

/* -------------------- GLOBAL VARIABLES -------------------- */
// Game States
enum GameState {
  INTRO,
  MENU,
  CUSTOMIZATION,
  SETTINGS,
  WAIT_FOR_ENTER,  // New state: Show static Emberfall BG
  INITIAL_STORY,   // Added story states
  LEVEL_SELECTION, // New state for level picking
  LEVEL1_INTRO,
  LEVEL1_STORY,
  LEVEL2_INTRO,
  LEVEL3_INTRO,
  LEVEL4_INTRO,
  GAME,
  GAME_OVER,
  LEVEL_COMPLETE, // New State for Task 3
  NEXT_LEVEL_IQ   // New State for Task 4
};
GameState gameState = INTRO; // Reset to INTRO for production

// iGraphics.h variables
int iScreenHeight, iScreenWidth;
int iMouseX, iMouseY;
int ifft = 0;
void (*iAnimFunction[10])(void) = {0};
int iAnimCount = 0;
int iAnimDelays[10];
int iAnimPause[10];
unsigned int keyPressed[512];
unsigned int specialKeyPressed[512];

// Intro Variables
int introImage;
int introTimer = 0;

// Story Variables
int initialStoryImages[12];
int level1IntroImage;
int level2IntroImage, level3IntroImage, level4IntroImage;
int level1StoryImages[3];
int levelSelectionBG;
int level1BtnImg, level2BtnImg, level3BtnImg, level4BtnImg;
int nextBtnImg, skipBtnImg, homeBtnImg, prevBtnImg;
LevelButton lvl1Btn, lvl2Btn, lvl3Btn, lvl4Btn;

int initialStoryIndex = 0;
int level1StoryIndex = 0;
int storyTimerCount = 0;

// Life Image
int heartImg;
int heartItemImg;
HeartItem heartItems[2];
int heartsSpawnedCount = 0;
int heart1SpawnTime = 0;
int heart2SpawnTime = 0;
bool heart1Queued = false;
bool heart2Queued = false;

// Weather Variables (Task 2)
int imgIce, imgWater;
WeatherParticle weatherParticles[MAX_PARTICLES];

// Game Timer (Task 1 & 3)
int gameRunTimeSeconds = 0;

// Cave (Task 3)
int caveImg;
int caveX = -1000;
bool isCaveActive = false;
bool levelOneComplete = false;

// Level Complete & IQ Screen (Task Updated)
int levelCompleteBG;                             // lcf.bmp
int caveIQBG;                                    // cavebg.bmp
int imgNextLevel, imgRestartLevel, imgHomeLevel; // New button images

ButtonRect btnNextLevel, btnRestartLevel, btnHomeLevel;
ButtonRect btnNextIQ;        // For the button on the IQ screen
ButtonRect btnNextIQ_Level2; // Next level button for IQ screen

// Cave Logic Variables
int caveSceneBg;
int shardImg; // Added for Task 5
int wizardImgs[10];
int wizardX;
int wizardY;
int wizardIndex = 0;
// Wizard Dialogue Variables
bool isWizardTalking = false;
int wizardDialogueIndex = 0;
int wizardDialogueTimer = 0;
bool isWizardMoving = false;
int wizardTimer = 0;
bool isCharacterEntering = false;

// Cave Transition Variables
int levelChange1, levelChange2;
int dialogueBoxImg; // Added for Task 5
bool isLevelTransitioning = false;
int transitionTimer = 0;
int transitionPhase = 0;

// BackgroundHandler.h variables
int bG1, bG2, bG3, bG4;
int sbG1, sbG2, sbG3, sbG4;
int wbG1, wbG2, wbG3, wbG4;
int bGX = 0;

// Character.h variables
int charX = 100;
int charY = 30;
int charWidth = 200;
int charHeight = 250;
int charFrameIndex = 1; // Start at frame 2 (Index 1)
bool isCharMoving = false;
int lives = 5;
bool isInvincible = false;
int invincibilityTimer = 0;
int charAnimSpeed = 4;
int charAnimCounter = 0;
bool isJumping = false;
bool isBending = false;
int jumpSpeed = 24;
int gravity = 2;
int verticalVelocity = 0;
int groundY = 30;
int originalHeight = 250;
int bendHeight = 130;
int jumpImageIndex = 0;

// AppleHandler.h variables
Apple apples[20];
int applesCollected = 0;
int appleImg;
int appleSpawnTimer = 0;

// ObstacleHandler.h variables
int obs1, obs2, obs3;
int obstacleSpawnTimer = 0;
Obstacle obstacles[3];
int obsGapMin = 400;
int obsGapMax = 700;
int obsHighY = 180;
int obsLowY = 30;

// MainMenu.h variables
int mainMenuBG;
int btnStart, btnSettings, btnCustomization, btnExit;
Button bStart, bSettings, bCustomization, bExit;

// PauseMenu.h variables
bool isGamePaused = false;
int pauseBtnImage;
int pauseFrameImage;
int btnContinue, btnRestart, btnSettingsPause, btnExitPause;
PauseButton bPause, bContinue, bRestart, bSettingsP, bExitP;
int frameX, frameY, frameW, frameH;

// SettingsMenu.h variables
bool isMusicOn = true;
bool isSoundOn = true;
int previousState = -1;
int settingsBG, settingsFrame, crossImage;
int btnMusic, btnSound, btnExitSettings;
int sFrameW = 600;
int sFrameH = 600;
int sFrameX = (1000 - 600) / 2;
int sFrameY = (600 - 600) / 2;
SettingsButton bMusic, bSound, bBackSettings;

// CustomizationMenu.h variables
int customMenuBG;
int btnWeather, btnCharCustom;
int selectedWeather = 0;
int selectedCharacter = 1;
int customSubState = 0;
int imgCharSubBG, imgWeatherSubBG;
int btnCharCstm, btnWeatherCstm;
CustomButton bCharCstm, bWeatherCstm, bBack;
SelectButton selChar[3], selWeather[3];

// CharacterCustomization.h variables
int arynWalk[10];
int kaelWalk[10];
int leoraWalk[10];
int arynJump[3];
int kaelJump[3];
int leoraJump[3];

/* -------------------- LOGIC FUNCTIONS -------------------- */

void resetGame() {
  charX = 100;
  charY = groundY;
  lives = 5;
  isInvincible = false;
  invincibilityTimer = 0;
  initObstacles();
  initApples();

  gameRunTimeSeconds = 0;
  isCaveActive = false;
  caveX = -1000;
  levelOneComplete = false;

  heartsSpawnedCount = 0;
  heart1SpawnTime = 0;
  heart2SpawnTime = 0;
  heart1Queued = false;
  heart2Queued = false;
  for (int i = 0; i < 2; i++)
    heartItems[i].active = false;

  gameState = GAME;
}

void updateCavePhysics() {
  if (!isGamePaused && gameState == GAME && isCaveActive) {
    if (caveX > 650) {
      caveX -= 3;
    } else {
      // Cave is "on sight" on the right side - stop BG and move character
      if (charX < caveX + 50) {
        charX += 5;
        // Basic animation while moving automatically
        charAnimCounter++;
        if (charAnimCounter >= charAnimSpeed) {
          charAnimCounter = 0;
          charFrameIndex++;
          if (charFrameIndex >= 9) // Loop 1-8 (Images 2-9)
            charFrameIndex = 1;
        }
      } else {
        levelOneComplete = true;
        gameState = LEVEL_COMPLETE;
      }
    }
  }
}

void globalTimerLogic() {
  if (gameState == INTRO) {
    introTimer++;
    if (introTimer >= 3) {
      gameState = MENU;
    }
  }

  if (gameState == INITIAL_STORY) {
    storyTimerCount++;
    if (storyTimerCount >= 5) {
      storyTimerCount = 0;
      initialStoryIndex++;
      if (initialStoryIndex >= 12) {
        gameState = LEVEL_SELECTION;
        storyTimerCount = 0;
      }
    }
  } else if (gameState == LEVEL_SELECTION) {
    // No timer progression for level selection screen itself
  } else if (gameState == LEVEL1_INTRO) {
    storyTimerCount++;
    if (storyTimerCount >= 3) {
      gameState = LEVEL1_STORY;
      storyTimerCount = 0;
      level1StoryIndex = 0;
    }
  } else if (gameState == LEVEL2_INTRO || gameState == LEVEL3_INTRO ||
             gameState == LEVEL4_INTRO) {
    // Disable automatic transition to gameplay for levels 2, 3, and 4
    // storyTimerCount++;
    // if (storyTimerCount >= 3) {
    //   resetGame();
    //   storyTimerCount = 0;
    // }
  } else if (gameState == LEVEL1_STORY) {
    storyTimerCount++;
    if (storyTimerCount >= 5) {
      storyTimerCount = 0;
      level1StoryIndex++;
      if (level1StoryIndex >= 3) {
        resetGame();
      }
    }
  }

  if (gameState == GAME && !isGamePaused && !levelOneComplete) {
    gameRunTimeSeconds++;
    if (gameRunTimeSeconds >= 120 && !isCaveActive) {
      isCaveActive = true;
      caveX = 1000;
      for (int i = 0; i < 3; i++) {
        obstacles[i].active = false;
        obstacles[i].x = -200;
      }
    }
  }
}

void checkCollision() {
  if (gameState != GAME || isGamePaused || isInvincible || levelOneComplete)
    return;
  for (int i = 0; i < 3; i++) {
    if (obstacles[i].active) {
      int obsHitW = 100;
      int obsHitH =
          (obstacles[i].type == 2) ? 70 : 100; // Lower hitbox for type 2

      if (charX + charWidth - 70 > obstacles[i].x + 20 &&
          charX + 70 < obstacles[i].x + obsHitW &&
          charY + charHeight - 50 > obstacles[i].y &&
          charY < obstacles[i].y + obsHitH) {

        lives--;
        if (lives <= 0) {
          gameState = GAME_OVER;
        } else {
          isInvincible = true;
          invincibilityTimer = 60;
        }
      }
    }
  }
}

/* -------------------- WRAPPERS -------------------- */
void autoScrollRecursiveWrapper() {
  if (!isGamePaused && gameState == GAME && !levelOneComplete &&
      (!isCaveActive || caveX > 650)) {
    autoScrollRecursive();
  }
}

void updateObstaclePhysicsWrapper() {
  if (!isGamePaused && gameState == GAME && !levelOneComplete) {
    updateObstaclePhysics();
  }
}

void updateCharacterMovementWrapper() {
  if (!isGamePaused && gameState == GAME) {
    if (!isCaveActive || caveX > 650) {
      updateCharacterMovement();
    }
    if (isInvincible) {
      invincibilityTimer--;
      if (invincibilityTimer <= 0) {
        isInvincible = false;
      }
    }
  }
}

void updateApplesWrapper() {
  if (!isGamePaused && gameState == GAME && !levelOneComplete) {
    updateApplePhysics();
    checkAppleCollision();
  }
}

void updateWeatherWrapper() {
  if (!isGamePaused && gameState == GAME && !levelOneComplete) {
    updateWeatherPhysics();
  }
}

void updateHeartWrapper() {
  if (!isGamePaused && gameState == GAME && !levelOneComplete) {
    updateHeartLogic();
  }
}

void updateWizardWrapper() {
  if (gameState == NEXT_LEVEL_IQ) {
    updateWizardLogic();
  }
}

/* -------------------- DRAW FUNCTION -------------------- */
void iDraw() {
  iClear();

  if (gameState == INTRO) {
    iShowImage(0, 0, screenWidth, screenHeight, introImage);
  } else if (gameState == MENU) {
    drawMainMenu();
  } else if (gameState == CUSTOMIZATION) {
    drawCustomizationMenu();
  } else if (gameState == SETTINGS) {
    drawSettingsMenu();
  } else if (gameState == INITIAL_STORY) {
    drawInitialStory();
  } else if (gameState == LEVEL_SELECTION) {
    drawLevelSelection();
  } else if (gameState == LEVEL1_INTRO) {
    drawLevel1Intro();
  } else if (gameState == LEVEL2_INTRO) {
    drawLevel2Intro();
  } else if (gameState == LEVEL3_INTRO) {
    drawLevel3Intro();
  } else if (gameState == LEVEL4_INTRO) {
    drawLevel4Intro();
  } else if (gameState == LEVEL1_STORY) {
    drawLevel1Story();
  } else if (gameState == GAME || gameState == LEVEL_COMPLETE ||
             gameState == GAME_OVER) {
    drawBackground();
    drawApples();
    drawObstacles();

    if (isCaveActive) {
      iShowImage(caveX, 30, 350, 350, caveImg);
    }

    drawCharacter();
    drawWeatherEffects();
    drawLivesUI();
    drawAppleScoreUI();

    if (gameState == GAME) {
      drawPauseMenu();
    } else if (gameState == GAME_OVER) {
      iSetColor(255, 0, 0);
      iText(screenWidth / 2.0 - 50, screenHeight / 2.0, (char *)"GAME OVER",
            GLUT_BITMAP_TIMES_ROMAN_24);
      iSetColor(255, 255, 255);
      iText(screenWidth / 2.0 - 80, screenHeight / 2.0 - 30,
            (char *)"Press 'R' to Retry", GLUT_BITMAP_HELVETICA_18);
    } else if (gameState == LEVEL_COMPLETE) {
      drawLevelComplete();
    }
  } else if (gameState == NEXT_LEVEL_IQ) {
    drawCave();
    if (isLevelTransitioning)
      return;
    if (!isWizardMoving) {
      drawIQ();
    }

    // Draw buttons only after answering
    if (iqAnswered) {
      // Home Button Removed per user request
      iShowImage(btnNextIQ_Level2.x, btnNextIQ_Level2.y, btnNextIQ_Level2.w,
                 btnNextIQ_Level2.h, imgNextLevel);
    }
  }
}

/* -------------------- INPUT FUNCTIONS -------------------- */
void iMouseMove(int mx, int my) {}
void iPassiveMouseMove(int mx, int my) {}

void iMouse(int button, int state, int mx, int my) {
  if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
    if (gameState == GAME) {
      int pauseAction = handlePauseMenuMouse(mx, my);
      if (pauseAction == 2) {
        resetGame();
      } else if (pauseAction == 3) {
        previousState = GAME;
        gameState = SETTINGS;
      } else if (pauseAction == 4) {
        gameState = LEVEL_SELECTION;
      }
      return;
    }

    if (gameState == MENU) {
      int result = handleMainMenuMouse(mx, my);
      if (result == 1) {
        gameState = INITIAL_STORY;
        initialStoryIndex = 0;
        storyTimerCount = 0;
      } else if (result == 3)
        gameState = CUSTOMIZATION;
      else if (result == 2) {
        previousState = MENU;
        gameState = SETTINGS;
      }
    } else if (gameState == SETTINGS) {
      int result = handleSettingsMenuMouse(mx, my);
      if (result != -1) {
        if (result == MENU)
          gameState = MENU;
        else if (result == GAME)
          gameState = GAME;
      }
    } else if (gameState == CUSTOMIZATION) {
      int result = handleCustomizationMouse(mx, my);
      if (result == 1)
        gameState = GAME;
      else if (result == 0)
        gameState = MENU;
    } else if (gameState == INITIAL_STORY) {
      if (handleHomeButtonMouse(mx, my)) {
        gameState = MENU;
        return;
      }
      int action = handleStoryMouse(mx, my);
      if (action == 1) {
        initialStoryIndex++;
        storyTimerCount = 0;
        if (initialStoryIndex >= 12) {
          gameState = LEVEL_SELECTION;
          storyTimerCount = 0;
        }
      } else if (action == 2) {
        gameState = LEVEL_SELECTION;
        storyTimerCount = 0;
      } else if (action == 3) {
        if (initialStoryIndex > 0) {
          initialStoryIndex--;
          storyTimerCount = 0;
        }
      }
    } else if (gameState == LEVEL_SELECTION) {
      if (handleHomeButtonMouse(mx, my)) {
        gameState = MENU;
        return;
      }
      int action = handleLevelSelectionMouse(mx, my);
      if (action == 1) {
        gameState = LEVEL1_INTRO;
        storyTimerCount = 0;
      } else if (action == 2) {
        gameState = LEVEL2_INTRO;
        storyTimerCount = 0;
      } else if (action == 3) {
        gameState = LEVEL3_INTRO;
        storyTimerCount = 0;
      } else if (action == 4) {
        gameState = LEVEL4_INTRO;
      }
    } else if (gameState == LEVEL1_INTRO) {
      if (handleHomeButtonMouse(mx, my)) {
        gameState = MENU;
        return;
      }
      int action = handleStoryMouse(mx, my);
      if (action == 1) { // Next
        gameState = LEVEL1_STORY;
        storyTimerCount = 0;
        level1StoryIndex = 0;
      } else if (action == 2) { // Skip
        resetGame();
      } else if (action == 3) { // Previous
        gameState = LEVEL_SELECTION;
        storyTimerCount = 0;
      }
    } else if (gameState == LEVEL2_INTRO || gameState == LEVEL3_INTRO ||
               gameState == LEVEL4_INTRO) {
      if (handleHomeButtonMouse(mx, my)) {
        gameState = MENU;
        return;
      }
      int action = handleStoryMouse(mx, my);
      if (action == 3) { // Previous
        gameState = LEVEL_SELECTION;
        storyTimerCount = 0;
      }
    } else if (gameState == LEVEL1_STORY) {
      int action = handleStoryMouse(mx, my);
      if (action == 1) {
        level1StoryIndex++;
        if (level1StoryIndex >= 3) {
          resetGame();
        }
      } else if (action == 2) {
        resetGame();
      }
    } else if (gameState == LEVEL_COMPLETE) {
      int action = handleLevelCompleteMouse(mx, my);
      if (action == 1) {
        gameState = NEXT_LEVEL_IQ;
        initCaveState();
        initIQ();
      } else if (action == 2)
        resetGame();
      else if (action == 3)
        gameState = MENU;
    } else if (gameState == NEXT_LEVEL_IQ) {
      if (isLevelTransitioning) {
        int result = handleCaveTransitionClick(mx, my);
        if (result == 1) {
          gameState = LEVEL2_INTRO;
          storyTimerCount = 0;
        }
        return;
      }
      if (!isWizardMoving && !isCharacterEntering) { // Wait for char too
        handleIQClick(mx, my);
      }
      int action = handleNextLevelIQMouse(mx, my);
      // Action 3 (Home) removed (ignored)
      if (iqAnswered && action == 4) {
        // Start Level Transition in Cave Scene
        isLevelTransitioning = true;
        transitionPhase = 1;
        // Do NOT switch to LEVEL2_INTRO yet. Wait for transitions.
      }
    }
  }
}

void iKeyboard(unsigned char key) {
  if (gameState == INTRO && key == '\r') {
    loadMainMenuAssets();
    gameState = MENU;
  }
  if (gameState == SETTINGS && (key == 'm' || key == 'M')) {
    if (previousState != -1)
      gameState = (GameState)previousState;
    else
      gameState = MENU;
  }
  if (gameState == GAME_OVER && (key == 'r' || key == 'R')) {
    resetGame();
  }
}

void iSpecialKeyboard(unsigned char key) {}
void fixedUpdate() {}

/* -------------------- MAIN FUNCTION -------------------- */
int main() {
  iInitialize(screenWidth, screenHeight, (char *)"Fragment of Divinity");
  srand((unsigned int)time(NULL));

  initObstacles();
  introImage = iLoadImage((char *)"images fod\\menu\\intro.png");
  loadBackgroundAssets();
  loadObstacleAssets();
  loadCharacterCustomizationAssets();
  loadMainMenuAssets();
  loadCustomizationAssets();
  loadPauseMenuAssets();
  loadSettingsAssets();
  loadAppleAssets();
  loadLifeAssets();
  loadStoryAssets();
  loadWeatherAssets();
  caveImg = iLoadImage((char *)"background img\\cave.bmp");
  loadLevelCompleteAssets();
  loadCaveAssets();

  iSetTimer(30, autoScrollRecursiveWrapper);
  iSetTimer(30, updateObstaclePhysicsWrapper);
  iSetTimer(30, checkCollision);
  iSetTimer(30, updateCharacterMovementWrapper);
  iSetTimer(30, updateApplesWrapper);
  iSetTimer(30, updateWeatherWrapper);
  iSetTimer(30, updateHeartWrapper);
  iSetTimer(30, updateCavePhysics);
  iSetTimer(30, updateWizardWrapper);
  iSetTimer(1000, globalTimerLogic);

  iStart();
  return 0;
}
