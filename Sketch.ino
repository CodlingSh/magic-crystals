#include "globals.h"
#include "sprites.h"
#include "checkerboard.h"

Checkerboard checkerboard;

const uint16_t catppuccin[16] = {
    0xBBF, // 0  - Lavender
    0xBBF, // 1  - Lavender
    0xBBF, // 2  - Lavender
    0xBBF, // 3  - Lavender
    0x556, // 4  - Surface 2
    0x556, // 5  - Surface 2
    0x556, // 6  - Surface 2
    0x556, // 7  - Surface 2
    0x223, // 8  - Base (sky)
    0x112, // 9  - Crust (shadow)
    0xCDF, // 10 - Text
    0xE8A, // 11 - Red
    0xAD9, // 12 - Green
    0x8BF, // 13 - Blue
    0xFDA, // 14 - Yellow
    0xCAF  // 15 - Mauve
  };

void setup() {
  // put your setup code here, to run once:
  chgame.boot();
  gfx_begin(GFX_DIV2, GFX_12BPP);
  pal::init(catppuccin); 
  chgame.setFrameRate(60);

  gfx_setPaletteEntry(8, gfx_rgb(23, 41, 64));
  gfx_clear(13);

  checkerboard.updatePalette();
  checkerboard.draw();
}

uint32_t frameStart, frameTime, cpuLoad = 0;

void loop() {

  if (!chgame.nextFrame()) return;
  gfx_wait();

  frameStart = micros();
  
  checkerboard.update();

  // Display CPU usage
  char buffer[24];
  char* p = fmtStr(buffer, "CPU: ");
  p = fmtInt(p, cpuLoad);
  fmtStr(p, "%");

  text35x2(0, 0, buffer, 9);
  
  gfx_flushAsync();

  // Calculate CPU usage
  frameTime = micros() - frameStart;
  cpuLoad = (frameTime * 100) / 16667; 
}
