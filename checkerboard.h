#ifndef CHECKERBOARD_H
#define CHECKERBOARD_H

#include "sprites.h"

class Checkerboard {
  private: 
    uint8_t phase = 0;
    uint8_t timer = 0;
    bool moving = false;//true;
    bool turning = false;
  public:

    void updatePalette() {
      for (uint8_t i = 0; i < 8; i++) {
        if ((i + phase) % 8 < 4) {
          pal::setFx(i, 0xBBF);
        } else {
          pal::setFx(i, 0x556);
        }
      }

      pal::commit();
    }

    void update() {
      timer++;

      if (timer >= 4 && moving) {
        timer = 0;
        phase = (phase + 1) % 8;
        updatePalette();
      }
    }
    
    void draw() {
      constexpr int FLOOR_START = 30;
      constexpr int HORIZON = -7;
      constexpr int DEPTH_SCALE = 400;
      constexpr int CURVATURE = 0;

      if (turning) {
        moving = false;
        gfx_blit(, x, y, width, height, transparent);
      }

      
      for (int y = FLOOR_START; y < 128; y++) {
        int depth = y - HORIZON;
        int stripZ = (DEPTH_SCALE * 4) / depth;
        int denominator = 256 * depth;

        for (int x = 0; x < 128; x++) {
          int dx = 2 * x - 127;
          int floorStart = FLOOR_START + (dx * dx * CURVATURE) / 16384;

          if (y < floorStart) continue;

          int numerator = dx * DEPTH_SCALE;

          if (numerator < 0)
            numerator -= denominator - 1;
            
          int tileX = numerator / denominator;
          int color = (stripZ + tileX * 4) & 7;

          gfx_pixel(x, y, color);
        }
      }
      
    }

};

#endif