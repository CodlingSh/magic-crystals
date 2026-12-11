#ifndef CHECKERBOARD_H
#define CHECKERBOARD_H

#include "sprites.h"

class Checkerboard {
  private: 
    uint8_t phase = 0;
    uint8_t timer = 0;
    uint8_t turnFrame = 0;
    bool moving = false;//true;
    bool turning = false;
  public:

    bool isTurning() {
      return turning;
    }

    void makeTurn(bool dir) {
      // true = turn left
      // false = turn right
      if (turning) return;

      turning = true;
      moving = false;
      turnFrame = 0;
      timer = 0;
    }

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

    void drawTurn() {
      const uint8_t* sprite = turns[turnFrame];
      uint8_t row[64];

      for (int y = 0; y < 98; y++) {
        for (int x = 0; x < 64; x++) {
          uint8_t data = sprite[y * 16 + (x >> 2)];
          uint8_t shift = 6 - ((x & 3) * 2);

          uint8_t pair = (data >> shift) & 3;

          uint8_t left  = (pair & 2) ? 0 : 4;
          uint8_t right = (pair & 1) ? 0 : 4;

          row[x] = left | (right << 4);
        }

        gfx_blit(row, 0, y + 30, 128, 1, -1);
      }
    }

    void update() {
      timer++;

      if (timer >= 4) {
        if (turning) {
          drawTurn();
          turnFrame++;

          // Stop after completing turn
          if (turnFrame == 13) {
            phase = (phase + 4) & 7;
            updatePalette();
            turning = false;
            moving = true;
          }
        }
        else if (moving) {
          phase = (phase + 1) & 7;
          updatePalette();
        }

        timer = 0;
      }

    }
    
    void draw() {
      constexpr int FLOOR_START = 30;
      constexpr int HORIZON = -7;
      constexpr int DEPTH_SCALE = 400;
      constexpr int CURVATURE = 0;

      if (turning) {
        drawTurn();
        return;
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