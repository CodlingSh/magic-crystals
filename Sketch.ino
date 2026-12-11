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
    0x111, // 9  - black
    0xCDF, // 10 - Text
    0xE8A, // 11 - Red
    0x99A, // Gray  - Shirt
    0x865, // Brown - Hair
    0xFCA, // Peach - Skin
    0x77B, // Blue  - Pants
  };

void setup() {
  // put your setup code here, to run once:
  chgame.boot();
  gfx_begin(GFX_DIV2, GFX_12BPP);
  pal::init(catppuccin); 
  chgame.setFrameRate(60);

  gfx_setPaletteEntry(8, gfx_rgb(23, 41, 64));
  gfx_clear(13);

  checkerboard.draw();
  checkerboard.updatePalette();
}

uint32_t frameStart, frameTime, cpuLoad, cpuMax = 0;

void loop() {
  bool wasTurning;

  if (!chgame.nextFrame()) return;

  gfx_wait();
  chgame.pollButtons();

  // Turn on button press
  if (chgame.pressed(RIGHT_BUTTON) && !checkerboard.isTurning()) {
    checkerboard.makeTurn(true);
  }

  frameStart = micros();
  
  wasTurning = checkerboard.isTurning();
  checkerboard.update();

  if (wasTurning && !checkerboard.isTurning()) {
    checkerboard.draw();
  }

  Gfx.drawSprite(playerSpr, 53, 90, 22, 30, 0);
  

  monitorCPU();

  gfx_flushAsync();  
}

void monitorCPU() {
  // Clear the top 10 rows using palette index 13
  memset(gfx_fb, 0xDD, 64 * 10);

  // Display CPU usage
  char buffer[24];
  char* p = fmtStr(buffer, "CPU: ");
  p = fmtInt(p, cpuMax);
  fmtStr(p, "%");

  text35x2(0, 0, buffer, 9);

  // Calculate CPU usage
  frameTime = micros() - frameStart;
  cpuLoad = (frameTime * 100) / 16667;

  // Calculate Max CPU load
  if (cpuLoad > cpuMax) {
    cpuMax = cpuLoad;
  }
}
