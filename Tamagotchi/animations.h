#pragma once
#include "sprites.h"

// One step: which picture, how far to drop it (bounce), how long to hold it
struct Frame {
  const uint8_t* bitmap;
  int8_t y;
  uint16_t ms;
};

struct Animation {
  const Frame* frames;
  uint8_t count;
};

// Default: the two happy faces
const Frame happyFrames[] = {
  {smile, 0, 600}, {smile, 2, 600},
  {smile, 0, 600}, {smile, 2, 600},
  {happy, 0, 700}, {happy, 2, 700},
};

// 'n': unsure and pout
const Frame neutralFrames[] = {
  {unsure, 0, 900}, {pout, 0, 900},
};

// 'c': crying
const Frame cryFrames[] = {
  {cryA, 0, 300}, {cryB, 0, 300},
};

#define ANIM(f) { f, sizeof(f) / sizeof(f[0]) }

const Animation HAPPY   = ANIM(happyFrames);
const Animation NEUTRAL = ANIM(neutralFrames);
const Animation CRY     = ANIM(cryFrames);