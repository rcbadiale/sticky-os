// The home screen's apps, for the setup app: which are shown, and Show / Hide, the same switch as
// Settings > Home screen apps on the board. Built-in apps by a fixed id (their APP_* never change),
// installed ones by their package id, in the home screen's order.
//   home_list                      -> "home":[{"id","name","shown","builtin"}...]
//   home_set {"app":id,"shown":b}  -> the same list, after the change
// Settings isn't listed (always shown), nor the slots with no app of their own (SD apps, the
// built-in ClujBus's).

static const char *const APP_IDS[] = {"clock", "weather", "calendar", "notes", "timer", "photos", "claude", "settings", "about",
                                      "quote", "recipes", "games", "books", "bus", "qr", "clujbus-builtin", "sdapps", "climate", "draw"};
static_assert(sizeof APP_IDS / sizeof APP_IDS[0] == APP_COUNT, "an id for each App");

static bool homeListed(int a) { return a != APP_SETTINGS && a != APP_SDAPPS && a != APP_CLUJBUS; }

static String homeListJson() {
  sdScan();
  String s = ",\"home\":[";
  bool first = true;
  auto add = [&](const char *id, const char *name, bool shown, bool builtin) {
    if (!first) s += ",";
    first = false;
    s += String("{\"id\":") + pj::esc(id) + ",\"name\":" + pj::esc(name) + ",\"shown\":" + (shown ? "true" : "false") +
         ",\"builtin\":" + (builtin ? "true" : "false") + "}";
  };
  for (int a : APP_ORDER) {
    if (a == APP_SETTINGS)  // installed apps go before Settings, as on the home screen
      for (int k = 0; k < sdPkgTotal(); k++) add(sdPkgs[k].id, sdPkgName(k), appShown(APP_PKG + k), false);
    if (homeListed(a)) add(APP_IDS[a], APP_NAMES[a], appShown(a), true);
  }
  return s + "]";
}

static bool homeOp(const String &op, const pj::Val &doc, bool readOnly, bool &ok, String &rest) {
  if (op != "home_list" && op != "home_set") return false;
  if (op == "home_list") return ok = true, rest = homeListJson(), true;
  if (readOnly) return ok = false, rest = ",\"error\":\"read-only\"", true;
  pj::Val v;
  String id;
  bool shown = true;
  if (!pj::member(doc, "app", v) || !pj::str(v, id) || !pj::member(doc, "shown", v) || !pj::boolean(v, shown))
    return ok = false, rest = ",\"error\":\"app and shown\"", true;
  bool done = false;
  for (int a = 0; a < APP_COUNT && !done; a++)
    if (homeListed(a) && id == APP_IDS[a]) {
      if (shown) settings.hidden &= ~(1u << a);
      else settings.hidden |= 1u << a;
      settingsSave();
      Serial.printf("settings: %s %s (setup app)\n", APP_NAMES[a], shown ? "shown" : "hidden");
      done = true;
    }
  if (!done) {
    sdScan();
    int k = sdFind(id.c_str());
    if (k >= 0) sdPkgSetHidden(k, !shown), done = true;
  }
  if (!done) return ok = false, rest = ",\"error\":" + pj::esc("no app " + id + " on this board"), true;
  if (!setupMode && screen == SCREEN_HOME) render(false);
  ok = true, rest = homeListJson();
  return true;
}

// An app's id for buttons.* ("app:weather"): a built-in one's APP_IDS, an installed one's package id.
static const char *appIdOf(int a) {
  if (a >= APP_PKG) return a - APP_PKG < sdPkgTotal() ? sdPkgs[a - APP_PKG].id : "";
  return a >= 0 && a < APP_COUNT ? APP_IDS[a] : "";
}

// An "app:<id>" action's app: a built-in one that can be on Home (not Settings' empty slots), or an
// installed one by its package id (APP_PKG + its place). -1: none on this board.
static int appById(const char *id) {
  for (int a = 0; a < APP_COUNT; a++)
    if ((homeListed(a) || a == APP_SETTINGS) && !strcmp(id, APP_IDS[a])) return a;
  int k = sdFind(id);
  return k >= 0 ? APP_PKG + k : -1;
}
