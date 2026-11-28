#ifndef CHECKERBOARD_H
#define CHECKERBOARD_H

class Checkerboard {
  private: 
    uint8_t phase = 0;
    uint8_t timer = 0;
    bool moving = true;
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
      for (int y = 60; y < 128; y++) {

        int depth = y - 40;
        int stripZ = 1024 / depth;

        for (int x = 0; x < 128; x++) {

          int numerator = 2 * x - 127;

          if (numerator < 0)
            numerator -= depth - 1;

          int tileX = numerator / depth;
          int color = (stripZ + tileX * 4) & 7;

          gfx_pixel(x, y, color);
        }
      }
    }

};

#endif