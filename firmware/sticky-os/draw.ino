// The Draw app: quick scribbles with a finger. The ink is its own picture in
// PSRAM, laid out as the canvas is, and copied under the status bar and the
// toolbar on each redraw. It is meant as a sticky note, not a document: it is
// written to flash once it is left alone (so it is still there after a sleep or
// a restart), and Save puts a PNG on the microSD card's /drawings folder.

static const int DRAW_TOOL_H = 60;  // the toolbar at the bottom
enum { DRAW_THIN, DRAW_THICK, DRAW_ERASE, DRAW_PENS };
static const int DRAW_RADIUS[DRAW_PENS] = {2, 5, 16};
enum { DRAW_B_UNDO, DRAW_B_PEN, DRAW_B_CLEAR, DRAW_B_SAVE, DRAW_BUTTONS };
static const char *const DRAW_FILE = "/draw.bin";  // on LittleFS: one byte of rotation, then the picture

static GFXcanvas1 *drawInk;  // NW x NH, drawn with the screen's rotation
static uint8_t *drawBefore;  // the picture before the last stroke or Clear (Undo)
static uint8_t *drawStart;   // the picture as the stroke under the finger found it
static int drawStartRotation;
static bool drawStroking;
static int drawBeforeRotation = -1;  // drawRotation as it was then
static bool drawHasBefore, drawUnsaved, drawScreenDirty;
static int drawPen = DRAW_THIN;

// What the finger on the glass is doing.
enum { DRAW_UP, DRAW_STROKE, DRAW_BAR, DRAW_TOOL, DRAW_IGNORE };
static int drawFinger = DRAW_UP;
static int drawX0, drawY0, drawX, drawY;
static uint8_t drawId;
static uint32_t drawSeen, drawDownAt;
static uint32_t drawPressAt;  // the touch's first sample, by the sampler's clock
static bool drawSwallow;  // something came over the screen with the finger down: drop the rest of its touch

static const size_t DRAW_BYTES = NW / 8 * NH;

// The picture, made (and read back from flash) when first needed.
static bool drawBegin() {
  if (drawInk) return true;
  GFXcanvas1 *c = new GFXcanvas1(NW, NH);
  uint8_t *before = (uint8_t *)heap_caps_malloc(DRAW_BYTES, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  uint8_t *start = (uint8_t *)heap_caps_malloc(DRAW_BYTES, MALLOC_CAP_SPIRAM | MALLOC_CAP_8BIT);
  if (!c || !c->getBuffer() || !before || !start) {
    delete c;
    free(before);
    free(start);
    return false;
  }
  c->fillScreen(PAPER);
  File f = LittleFS.exists(DRAW_FILE) ? LittleFS.open(DRAW_FILE, "r") : File();
  if (f && f.size() == DRAW_BYTES + 1) {
    int turn = f.read();
    if (turn >= 0 && turn < 4 && f.read(c->getBuffer(), DRAW_BYTES) == DRAW_BYTES) drawRotation = turn;
    else c->fillScreen(PAPER);
  }
  if (f) f.close();
  drawBefore = before;
  drawStart = start;
  drawInk = c;
  return true;
}

// Onto flash: before a deep sleep, which forgets PSRAM, after Clear, and from drawTick().
static void drawSync() {
  if (!drawInk || !drawUnsaved) return;
  drawUnsaved = false;
  if (drawRotation < 0) {  // cleared: nothing to bring back
    LittleFS.remove(DRAW_FILE);
    return;
  }
  File f = LittleFS.open(DRAW_FILE, "w");
  bool ok = f && f.write((uint8_t)drawRotation) == 1 && f.write(drawInk->getBuffer(), DRAW_BYTES) == DRAW_BYTES;
  if (f) f.close();
  if (!ok) {
    LittleFS.remove(DRAW_FILE);
    Serial.println("draw: couldn't keep the drawing on flash");
  }
}

// From loop(): a restart (an update, a reset) doesn't pass through a sleep, so
// also written on leaving Draw, or after half a minute with no finger.
static void drawTick() {
  bool here = screen == SCREEN_APP && app == APP_DRAW;
  if (drawUnsaved && drawFinger == DRAW_UP && (!here || millis() - drawSeen > 30000)) drawSync();
}

// Draw is what the finger writes on: nothing is over it.
static bool drawActive() {
  return screen == SCREEN_APP && app == APP_DRAW && !setupMode && !updScreen && !revertNotice && !okMenuOpen && !pickOpen &&
         !lockedNow && !lockPadUp;
}

static int drawButtonAt(int x) { return constrain(x * DRAW_BUTTONS / W, 0, DRAW_BUTTONS - 1); }

static void drawToolbar() {
  int y = H - DRAW_TOOL_H;
  canvas->fillRect(0, y, W, DRAW_TOOL_H, PAPER);
  canvas->drawFastHLine(0, y, W, INK);
  static const StrId PEN_LABELS[DRAW_PENS] = {S_DRAW_THIN, S_DRAW_THICK, S_DRAW_ERASER};
  const StrId labels[DRAW_BUTTONS] = {S_DRAW_UNDO, PEN_LABELS[drawPen], S_DRAW_CLEAR, S_DRAW_SAVE};
  for (int i = 0; i < DRAW_BUTTONS; i++) {
    int left = i * W / DRAW_BUTTONS, right = (i + 1) * W / DRAW_BUTTONS;
    canvas->drawRoundRect(left + 6, y + 8, right - left - 12, DRAW_TOOL_H - 16, 10, INK);
    textCentre((left + right) / 2, y + 36, &FreeSansBold9pt7b, T(labels[i]));
  }
}

// The whole screen: the ink, then the bar over its top and the toolbar over its foot.
static void drawDrawApp() {
  if (!drawBegin()) {
    textCentre(W / 2, H / 2, &FreeSans12pt7b, T(S_OUT_OF_MEMORY));
    return;
  }
  // Turned since it was drawn: the screen goes back the way the ink is.
  if (drawRotation >= 0 && drawRotation != rotation) setRotation(drawRotation);
  memcpy(canvas->getBuffer(), drawInk->getBuffer(), DRAW_BYTES);
  drawBar();
  drawToolbar();
}

// A round nib dragged from one point to the next, kept between the bar and the toolbar.
static void drawSegment(int x0, int y0, int x1, int y1) {
  int r = DRAW_RADIUS[drawPen];
  uint16_t colour = drawPen == DRAW_ERASE ? PAPER : INK;
  int top = BAR_H + r, bottom = H - DRAW_TOOL_H - r - 1;
  drawInk->setRotation(rotation);  // x, y are the screen's
  y0 = constrain(y0, top, bottom);
  y1 = constrain(y1, top, bottom);
  int steps = max(abs(x1 - x0), abs(y1 - y0)), gap = max(1, r / 3);
  for (int i = 0; i < steps; i += gap) drawInk->fillCircle(x0 + (x1 - x0) * i / steps, y0 + (y1 - y0) * i / steps, r, colour);
  drawInk->fillCircle(x1, y1, r, colour);
  drawUnsaved = drawScreenDirty = true;
}

static void drawKeep() {
  memcpy(drawBefore, drawInk->getBuffer(), DRAW_BYTES);
  drawBeforeRotation = drawRotation;
  drawHasBefore = true;
}

// The stroke is over: an Undo step, unless it changed nothing (the eraser on bare paper).
static void drawStrokeDone() {
  if (!drawStroking) return;
  drawStroking = false;
  if (!memcmp(drawStart, drawInk->getBuffer(), DRAW_BYTES)) return;
  std::swap(drawStart, drawBefore);
  drawBeforeRotation = drawStartRotation;
  drawHasBefore = true;
}

static bool drawBlank() {
  const uint8_t *p = drawInk->getBuffer();
  for (size_t i = 0; i < DRAW_BYTES; i++)
    if (p[i] != 0xFF) return false;
  return true;
}

// The drawing alone, without the bar or the toolbar, as a PNG on the card.
static void drawExport() {
  if (drawBlank()) return;  // nothing to save
  if (!cardMount()) return shotSay(T(S_SHOT_NO_CARD), "");
  std::vector<uint8_t> png;
  bool ok = shotPngMono(drawInk->getBuffer(), NW, NH, drawRotation < 0 ? rotation : drawRotation, png);
  String name;
  if (!ok || !cardSavePng("drawings", png, name)) {
    return shotSay(T(S_DRAW_FAILED), "");
  }
  Serial.printf("draw: drawings/%s, %u bytes\n", name.c_str(), (unsigned)png.size());
  shotSay(T(S_DRAW_SAVED), "drawings/" + name);
}

static void drawButton(int b) {
  beep(2600, 30);
  switch (b) {
    case DRAW_B_UNDO: {  // again puts it back
      if (!drawHasBefore) return;
      uint8_t *ink = drawInk->getBuffer();
      for (size_t i = 0; i < DRAW_BYTES; i++) std::swap(ink[i], drawBefore[i]);
      std::swap(drawRotation, drawBeforeRotation);
      drawUnsaved = true;
      break;
    }
    case DRAW_B_PEN: drawPen = (drawPen + 1) % DRAW_PENS; break;
    case DRAW_B_CLEAR:
      if (drawBlank()) {  // empty already: clean the ghosts, keep what Undo has
        drawRotation = -1;
        return render(true);
      }
      drawKeep();
      drawInk->fillScreen(PAPER);
      drawRotation = -1;
      drawUnsaved = true;
      drawSync();  // now: a restart mustn't bring back what was cleared
      return render(true);  // a full refresh: no ghosts of what was there
    case DRAW_B_SAVE: return drawExport();
  }
  render(false);
}

static void drawLift() {
  int was = drawFinger;
  drawFinger = DRAW_UP;
  int dy = drawY - drawY0;
  drawStrokeDone();
  if (was == DRAW_STROKE && drawPen == DRAW_ERASE && drawBlank()) drawRotation = -1;
  if (was == DRAW_BAR) {  // as everywhere: pull down for quick settings, tap for home
    if (dy > 70) openQuick();
    else if (abs(drawX - drawX0) < 40 && abs(dy) < 40) goHome();
  } else if (was == DRAW_TOOL) {
    if (dy < -70) goHome();  // up from the bottom edge
    else if (abs(drawX - drawX0) < 40 && abs(dy) < 40 && drawSeen - drawPressAt < 1000)  // not a resting hand
      drawButton(drawButtonAt(drawX0));
  }
}

// Every sample the touch task queued, in order (in the other screens loop()
// takes one a pass and only the ends of a gesture matter).
static void drawTouch() {
  if (!drawBegin()) return;
  TouchSample ts;
  while (drawActive() && touchQPop(ts)) {
    if (ts.count <= 0) {
      drawLift();
      continue;
    }
    int x, y;
    touchToScreen(ts.p, x, y);
    // A pause with no lift, or another finger first in the report: not one line.
    bool down = drawFinger == DRAW_UP || ts.at - drawSeen > 150;
    bool other = !down && ts.p.id != drawId;
    lastActivity = millis();
    drawSeen = ts.at;
    drawId = ts.p.id;
    if (down || other) {
      bool bar = y < BAR_H + 10, tool = y >= H - DRAW_TOOL_H;  // the bar's tap area, as tap()
      // The other finger only carries a line on, on the paper: a resting palm
      // never presses a button, and Undo still takes back the whole stroke.
      if (other && (drawFinger != DRAW_STROKE || bar || tool)) {
        drawFinger = DRAW_IGNORE;
        continue;
      }
      if (down) {
        drawStrokeDone();  // if its lift was missed
        drawPressAt = ts.at;
        touchDowns++;
      }
      drawX0 = drawX = x;
      drawY0 = drawY = y;
      drawDownAt = millis();
      if (bar) drawFinger = DRAW_BAR;
      else if (tool) drawFinger = DRAW_TOOL;
      else {
        drawFinger = DRAW_STROKE;
        if (down) {
          memcpy(drawStart, drawInk->getBuffer(), DRAW_BYTES);
          drawStartRotation = drawRotation;
          drawStroking = true;
          if (drawPen != DRAW_ERASE && drawRotation < 0) drawRotation = rotation;
        }
        drawSegment(x, y, x, y);
      }
      continue;
    }
    if (drawFinger == DRAW_STROKE) drawSegment(drawX, drawY, x, y);
    drawX = x;
    drawY = y;
  }
  // No report for a while: the finger is off the glass.
  if (drawFinger != DRAW_UP && millis() - drawSeen > 150) drawLift();
  // Onto the screen as soon as the panel can take it (a moment into a new stroke, so it isn't one dot).
  if (drawScreenDirty && drawActive() && panelIdle() && millis() - drawDownAt > 60) {
    drawScreenDirty = false;
    render(false);
  }
}

// Something else is on screen. A finger still down was drawing or pressing here:
// what is left of that touch mustn't act on what came over it.
static void drawLeave() {
  if (drawFinger != DRAW_UP) {
    drawFinger = DRAW_UP;
    drawSwallow = true;
    drawStrokeDone();
  }
  if (!drawSwallow) return;
  TouchSample ts;
  while (touchQPop(ts)) {
    drawSeen = ts.at;
    if (ts.count <= 0) {
      drawSwallow = false;
      return;
    }
  }
  if (millis() - drawSeen > 150) drawSwallow = false;
}

static void drawAppIcon(int cx, int cy, int s) {  // a pencil over a squiggle
  int r = s / 2, t = max(3, s / 16);
  thickLine(cx - r / 4, cy + r / 4, cx + r * 3 / 4, cy - r * 3 / 4, t * 3);
  canvas->fillTriangle(cx - r * 2 / 3, cy + r * 2 / 3, cx - r * 2 / 5, cy + r / 6, cx - r / 6, cy + r * 2 / 5, INK);
  int x = cx - r / 4, y = cy + r * 3 / 4;
  thickLine(x, y, x + r / 3, y - r / 6, t);
  thickLine(x + r / 3, y - r / 6, x + r * 2 / 3, y + r / 8, t);
  thickLine(x + r * 2 / 3, y + r / 8, x + r, y - r / 8, t);
}
