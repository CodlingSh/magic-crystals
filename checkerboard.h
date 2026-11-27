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
          gfx_setPaletteEntry(i, gfx_rgb(170, 221, 255));
        } else {
          gfx_setPaletteEntry(i, gfx_rgb(34, 85, 136));
        }
      }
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
      float distance = 0;

      for (int y = 59; y < 128; y++) {
        distance = 256.0f / (y - 40);

        for (int x = 0; x < 128; x++) {
          float worldX = (x - 63.5f) * distance / 128;

          int tileX = floorf(worldX);
          int stripZ = floorf(distance * 4);

          int color = (stripZ + tileX * 4) & 7;

          gfx_pixel(x, y, color);
        }

      }
    }
};

#endif