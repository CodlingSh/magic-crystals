#include "globals.h"
#include "checkerboard.h"

Checkerboard checkerboard;

void setup() {
  // put your setup code here, to run once:
  chgame.boot();
  gfx_begin(GFX_DIV2, GFX_12BPP);
  // pal::init(); 
  chgame.setFrameRate(60);

  gfx_setPaletteEntry(8, gfx_rgb(23, 41, 64));
  gfx_clear(8);

  checkerboard.updatePalette();
  checkerboard.draw();
}

void loop() {
  // put your main code here, to run repeatedly:
  if (!chgame.nextFrame()) return;

  // pal::tick();
  gfx_wait();
  // pal::commit();
  checkerboard.update();
  // checkerboard.draw();
  gfx_flushAsync(); 
}
