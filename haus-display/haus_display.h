// Haus Display – Darstellung der Inhalte, die die Haus Visualisierung schickt (API-Aktion haus_daten, Protokoll siehe
// README / DISPLAY_PROTOKOLL.md im Repository ha-haus-visualisierung). Die Integration liefert fertige Texte, Farben und
// Icons; hier wird nur gezeichnet. Eingebunden über esphome: includes; die Widgets meldet basis.yaml beim Start an (hd::reg_*).
#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstring>
#include <type_traits>
#include <ArduinoJson.h>

namespace hd {

static const int PROTOKOLL = 1;  // muss zu PROTOCOL in display.py der Integration passen

// Zuletzt empfangene Bereiche (bereich → JSON-Text), z. B. für „Gute Nacht“ nach einem Tipp
static std::map<std::string, std::string> DATA;
inline const std::string &get(const char *bereich) {
  static const std::string empty;
  auto it = DATA.find(bereich);
  return it == DATA.end() ? empty : it->second;
}

struct IconDef { const char *name; const char *utf8; };
// Erzeugt mit tools/icons.py aus @mdi/font 7.4.47: Name → UTF-8 des Codepoints
static const IconDef ICONS[] = {
    {"airplane", "\xf3\xb0\x80\x9d"},
    {"alarm-light", "\xf3\xb0\x9e\x8f"},
    {"alert", "\xf3\xb0\x80\xa6"},
    {"alert-circle", "\xf3\xb0\x80\xa8"},
    {"arrow-left", "\xf3\xb0\x81\x8d"},
    {"battery-70", "\xf3\xb0\x82\x80"},
    {"bell-alert", "\xf3\xb0\xb5\x99"},
    {"bottle-wine-outline", "\xf3\xb1\x8c\x90"},
    {"calendar", "\xf3\xb0\x83\xad"},
    {"calendar-clock", "\xf3\xb0\x83\xb0"},
    {"chart-donut", "\xf3\xb0\x9e\xaf"},
    {"check", "\xf3\xb0\x84\xac"},
    {"check-circle-outline", "\xf3\xb0\x97\xa1"},
    {"circle-outline", "\xf3\xb0\x9d\xa6"},
    {"close", "\xf3\xb0\x85\x96"},
    {"currency-eur", "\xf3\xb0\x86\xad"},
    {"door-open", "\xf3\xb0\xa0\x9c"},
    {"flash", "\xf3\xb0\x89\x81"},
    {"garage-open-variant", "\xf3\xb1\x8b\x94"},
    {"help-circle-outline", "\xf3\xb0\x98\xa5"},
    {"home", "\xf3\xb0\x8b\x9c"},
    {"home-account", "\xf3\xb0\xa0\xa6"},
    {"home-export-outline", "\xf3\xb0\xbe\x9b"},
    {"home-lightning-bolt", "\xf3\xb1\xa4\x83"},
    {"leaf", "\xf3\xb0\x8c\xaa"},
    {"lightbulb", "\xf3\xb0\x8c\xb5"},
    {"lightbulb-on", "\xf3\xb0\x9b\xa8"},
    {"lock-alert", "\xf3\xb0\xa3\xae"},
    {"lock-open-variant", "\xf3\xb0\xbf\x86"},
    {"newspaper-variant-outline", "\xf3\xb1\x80\x84"},
    {"power-plug-outline", "\xf3\xb1\x90\xa5"},
    {"recycle", "\xf3\xb0\x91\x8c"},
    {"shield-check", "\xf3\xb0\x95\xa5"},
    {"shield-home", "\xf3\xb0\x9a\x8a"},
    {"sofa-outline", "\xf3\xb1\x95\xad"},
    {"solar-power-variant", "\xf3\xb1\xa9\xb3"},
    {"speaker-play", "\xf3\xb1\xad\xb2"},
    {"thermometer", "\xf3\xb0\x94\x8f"},
    {"transmission-tower", "\xf3\xb0\xb4\xbe"},
    {"trash-can-outline", "\xf3\xb0\xa9\xba"},
    {"tree-outline", "\xf3\xb0\xb9\xa9"},
    {"update", "\xf3\xb0\x9a\xb0"},
    {"view-dashboard", "\xf3\xb0\x95\xae"},
    {"washing-machine", "\xf3\xb0\x9c\xaa"},
    {"water-percent", "\xf3\xb0\x96\x8e"},
    {"weather-cloudy", "\xf3\xb0\x96\x90"},
    {"weather-fog", "\xf3\xb0\x96\x91"},
    {"weather-hail", "\xf3\xb0\x96\x92"},
    {"weather-lightning", "\xf3\xb0\x96\x93"},
    {"weather-lightning-rainy", "\xf3\xb0\x99\xbe"},
    {"weather-night", "\xf3\xb0\x96\x94"},
    {"weather-partly-cloudy", "\xf3\xb0\x96\x95"},
    {"weather-pouring", "\xf3\xb0\x96\x96"},
    {"weather-rainy", "\xf3\xb0\x96\x97"},
    {"weather-snowy", "\xf3\xb0\x96\x98"},
    {"weather-snowy-rainy", "\xf3\xb0\x99\xbf"},
    {"weather-sunny", "\xf3\xb0\x96\x99"},
    {"weather-windy", "\xf3\xb0\x96\x9d"},
    {"weather-windy-variant", "\xf3\xb0\x96\x9e"},
    {"window-open-variant", "\xf3\xb1\x87\x9c"}
};

// ---------- Hilfen ----------
// id(widget) ist je nach Widget ein lv_obj_t* oder ein ESPHome-Objekt mit ->obj
inline lv_obj_t *O(lv_obj_t *p) { return p; }
template <class T> inline lv_obj_t *O(T *p) { return p->obj; }

inline const char *icon(const char *name) {
  if (name != nullptr)
    for (const auto &i : ICONS)
      if (std::strcmp(i.name, name) == 0) return i.utf8;
  for (const auto &i : ICONS)
    if (std::strcmp(i.name, "help-circle-outline") == 0) return i.utf8;
  return "?";
}

inline lv_color_t color(const char *hex, lv_color_t fallback) {
  if (hex == nullptr || hex[0] != '#' || std::strlen(hex) != 7) return fallback;
  return lv_color_hex(std::strtoul(hex + 1, nullptr, 16));
}

const lv_color_t C_TEXT = lv_color_hex(0xeef2f8), C_DIM = lv_color_hex(0xa3a9b4), C_WARM = lv_color_hex(0xffc457),
                 C_ACCENT = lv_color_hex(0x5aa0ff), C_OK = lv_color_hex(0x4fd18b), C_ALERT = lv_color_hex(0xff6b5b);

inline void text(lv_obj_t *o, const char *s) {
  if (o == nullptr) return;
  const char *cur = lv_label_get_text(o);
  if (cur == nullptr || std::strcmp(cur, s ? s : "") != 0) lv_label_set_text(o, s ? s : "");
}
inline void show(lv_obj_t *o, bool on) {
  if (o == nullptr) return;
  if (on) lv_obj_remove_flag(o, LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN);
}
inline void fg(lv_obj_t *o, lv_color_t c) { if (o) lv_obj_set_style_text_color(o, c, 0); }

// ---------- angemeldete Widgets ----------
struct Tile { lv_obj_t *box, *icon, *name, *value, *sub, *bar, *under; };
struct Row { lv_obj_t *box, *icon, *name, *sub, *btn, *btn_label; };
struct Room { lv_obj_t *box, *name, *temp, *hum; };

static Tile TILES[4];
static std::string TILE_KEY[4];   // Art der Kachel ("k"), entscheidet, was ein Tipp tut
static Row GN[5];
static Room ROOMS[8];
static lv_obj_t *DOCK[4];          // start, energie, klima, haus
static lv_obj_t *MODE_BTN[4];      // zuhause, nacht, abwesend, urlaub
static lv_obj_t *ALERT_LBL[4];

// Zustand, den die Tipp-Aktionen brauchen
static std::string GN_TARGET[5];
static std::string HINT_TARGET;
static int GN_OPEN = 0;
static std::string MODE = "zuhause";
static std::string PENDING_MODE;   // gewünschter Modus, solange der Gute-Nacht-Check offen ist
static bool NIGHT = false;
static int BRIGHT_DAY = 80, BRIGHT_NIGHT = 10;
static bool WAKE = true, HINT_ON = true;
static int ALARMS_SEEN = 0;
static bool UPDATING = false;      // Update über das Netz läuft: Meldung nicht überschreiben

inline void reg_tile(int k, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *name, lv_obj_t *value, lv_obj_t *sub, lv_obj_t *bar, lv_obj_t *under) {
  TILES[k] = {box, ic, name, value, sub, bar, under};
}
inline void reg_row(int i, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *name, lv_obj_t *sub, lv_obj_t *btn, lv_obj_t *bl) {
  GN[i] = {box, ic, name, sub, btn, bl};
}
inline void reg_room(int i, lv_obj_t *box, lv_obj_t *name, lv_obj_t *temp, lv_obj_t *hum) { ROOMS[i] = {box, name, temp, hum}; }

// ---------- Bereiche zeichnen ----------
inline bool parse(const std::string &s, JsonDocument &doc) {
  if (s.empty()) return false;
  return !deserializeJson(doc, s);
}

/** einstellungen: Seiten im Dock, Helligkeit, Hinweis. Liefert die gewünschte Helligkeit in %. */
// Dock: aktive Seite hervorheben (Fläche hell, Symbol blau, Text weiß), die anderen grau
inline void dock(int active) {
  for (int k = 0; k < 4; k++) {
    lv_obj_t *b = DOCK[k];
    if (b == nullptr) continue;
    bool on = k == active;
    lv_obj_set_style_bg_color(b, lv_color_hex(0xffffff), 0);
    lv_obj_set_style_bg_opa(b, on ? LV_OPA_10 : LV_OPA_TRANSP, 0);
    uint32_t n = lv_obj_get_child_count(b);
    for (uint32_t j = 0; j < n; j++)
      fg(lv_obj_get_child(b, j), on ? (j == 0 ? C_ACCENT : C_TEXT) : C_DIM);
  }
}
inline int apply_settings(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc)) return -1;
  static const char *KEYS[4] = {"start", "energie", "klima", "haus"};
  JsonArray pages = doc["seiten"].as<JsonArray>();
  for (int k = 0; k < 4; k++) {
    bool on = k == 0;
    for (JsonVariant p : pages)
      if (std::strcmp(p.as<const char *>() ? p.as<const char *>() : "", KEYS[k]) == 0) on = true;
    show(DOCK[k], on);
  }
  BRIGHT_DAY = doc["hell_tag"] | 80;
  BRIGHT_NIGHT = doc["hell_nacht"] | 10;
  WAKE = doc["wecken"] | true;
  HINT_ON = doc["hinweis"] | true;
  NIGHT = doc["nacht"] | false;
  return NIGHT ? BRIGHT_NIGHT : BRIGHT_DAY;
}

inline void apply_head(const std::string &s, lv_obj_t *w_icon, lv_obj_t *w_temp, lv_obj_t *w_more, lv_obj_t *w_chip,
                       lv_obj_t *m_icon, lv_obj_t *m_name) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  JsonObject w = doc["wetter"];
  show(w_chip, !w.isNull());
  if (!w.isNull()) {
    text(w_icon, icon(w["i"]));
    text(w_temp, w["t"] | "");
    text(w_more, w["morgen"] | "");
  }
  JsonObject m = doc["modus"];
  text(m_icon, icon(m["i"] | "home"));
  fg(m_icon, color(m["f"], C_OK));
  text(m_name, m["n"] | "");
  MODE = m["k"] | "zuhause";
  for (int k = 0; k < 4; k++) {
    static const char *MODES[4] = {"zuhause", "nacht", "abwesend", "urlaub"};
    if (MODE_BTN[k]) {
      if (MODE == MODES[k]) lv_obj_add_state(MODE_BTN[k], LV_STATE_CHECKED);
      else lv_obj_remove_state(MODE_BTN[k], LV_STATE_CHECKED);
    }
  }
}

// Tipp auf Kachel k: 1/2/3 = Seite Energie/Klima/Haus öffnen (nur wenn im Dock eingeschaltet), 0 = an die Integration melden
inline int tile_page(int k, lv_obj_t *dock_en, lv_obj_t *dock_kl, lv_obj_t *dock_haus) {
  const std::string &key = TILE_KEY[k];
  auto on = [](lv_obj_t *b) { return b && !lv_obj_has_flag(b, LV_OBJ_FLAG_HIDDEN); };
  if ((key == "pv_jetzt" || key == "energie_heute" || key == "strompreis") && on(dock_en)) return 1;
  if (key == "klima_mittel" && on(dock_kl)) return 2;
  if ((key == "meldungen" || key == "geraete") && on(dock_haus)) return 3;
  return 0;
}

inline void apply_tiles(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  JsonArray arr = doc.as<JsonArray>();
  for (int k = 0; k < 4; k++) {
    Tile &t = TILES[k];
    if (k >= (int) arr.size()) { show(t.box, false); continue; }
    JsonObject o = arr[k];
    TILE_KEY[k] = o["k"] | "";
    show(t.box, true);
    text(t.icon, icon(o["i"]));
    fg(t.icon, color(o["f"], C_DIM));
    text(t.name, o["n"] | "");
    text(t.value, o["v"] | "");
    fg(t.value, color(o["vf"], C_TEXT));
    text(t.sub, o["s"] | "");
    text(t.under, o["u"] | "");
    int b = o["b"] | -1;
    show(t.bar, b >= 0);
    if (b >= 0 && t.bar) {
      lv_bar_set_value(t.bar, b, LV_ANIM_OFF);
      lv_obj_set_style_bg_color(t.bar, color(o["bf"], C_OK), LV_PART_INDICATOR);
    }
    bool hot = o["hot"] | false;
    lv_obj_set_style_border_color(t.box, hot ? lv_color_hex(0xf2c230) : lv_color_hex(0xffffff), 0);
    lv_obj_set_style_border_opa(t.box, hot ? LV_OPA_COVER : 23, 0);
    lv_obj_set_style_border_width(t.box, hot ? 2 : 1, 0);
  }
}

inline void apply_hint(const std::string &s, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *title, lv_obj_t *sub, lv_obj_t *btn, lv_obj_t *bl) {
  JsonDocument doc;
  bool ok = parse(s, doc) && doc.is<JsonObject>();
  show(box, ok && HINT_ON);
  if (!ok) { HINT_TARGET.clear(); return; }
  lv_color_t c = color(doc["f"], C_WARM);
  text(ic, icon(doc["i"]));
  fg(ic, c);
  lv_obj_set_style_border_color(box, c, 0);
  lv_obj_set_style_bg_color(box, c, 0);
  text(title, doc["n"] | "");
  text(sub, doc["s"] | "");
  const char *k = doc["knopf"] | "";
  show(btn, k[0] != 0);
  text(bl, k);
  HINT_TARGET = doc["ziel"] | "";
}

inline void apply_energy(const std::string &s, lv_obj_t *pv, lv_obj_t *grid, lv_obj_t *grid_n, lv_obj_t *bat, lv_obj_t *bat_n,
                         lv_obj_t *house, lv_obj_t *l_pv, lv_obj_t *l_grid, lv_obj_t *l_bat, lv_obj_t *l_house,
                         lv_obj_t *k0n, lv_obj_t *k0v, lv_obj_t *k1n, lv_obj_t *k1v, lv_obj_t *k2n, lv_obj_t *k2v,
                         lv_obj_t *none) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  bool has = doc["pv"].is<const char *>();
  show(none, !has);
  text(pv, doc["pv"] | "–");
  text(grid, doc["netz"] | "–");
  text(grid_n, doc["netz_n"] | "Netz");
  text(bat, doc["akku"] | "–");
  text(bat_n, doc["akku_n"] | "Akku");
  text(house, doc["haus"] | "–");
  JsonObject f = doc["fluss"];
  lv_obj_t *lines[4] = {l_pv, l_grid, l_bat, l_house};
  const char *keys[4] = {"pv", "netz", "akku", "haus"};
  for (int i = 0; i < 4; i++)
    if (lines[i]) lv_obj_set_style_line_opa(lines[i], (f[keys[i]] | 0) != 0 ? LV_OPA_COVER : 60, 0);
  lv_obj_t *kn[3] = {k0n, k1n, k2n}, *kv[3] = {k0v, k1v, k2v};
  JsonArray kpi = doc["kpi"].as<JsonArray>();
  for (int i = 0; i < 3; i++) {
    text(kn[i], i < (int) kpi.size() ? (kpi[i][0] | "") : "");
    text(kv[i], i < (int) kpi.size() ? (kpi[i][1] | "") : "");
  }
}

inline void apply_rooms(const std::string &s, lv_obj_t *none) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  JsonArray arr = doc.as<JsonArray>();
  show(none, arr.size() == 0);
  for (int i = 0; i < 8; i++) {
    Room &r = ROOMS[i];
    if (i >= (int) arr.size()) { show(r.box, false); continue; }
    JsonObject o = arr[i];
    show(r.box, true);
    bool w = o["w"] | false;
    text(r.name, o["n"] | "");
    text(r.temp, o["t"] | "");
    text(r.hum, o["h"] | "");
    fg(r.hum, w ? C_WARM : C_DIM);
  }
}

inline void apply_goodnight(const std::string &s, lv_obj_t *sub, lv_obj_t *more, lv_obj_t *go_label) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  GN_OPEN = doc["n"] | 0;
  text(sub, doc["txt"] | "");
  JsonArray p = doc["p"].as<JsonArray>();
  int extra = (doc["mehr"] | 0) + ((int) p.size() > 5 ? (int) p.size() - 5 : 0);
  if (extra > 0) {
    char buf[40];
    snprintf(buf, sizeof(buf), "+ %d weitere im Panel", extra);
    text(more, buf);
  } else text(more, "");
  for (int i = 0; i < 5; i++) {
    Row &r = GN[i];
    if (i >= (int) p.size()) { show(r.box, false); GN_TARGET[i].clear(); continue; }
    JsonObject o = p[i];
    show(r.box, true);
    text(r.icon, icon(o["i"]));
    text(r.name, o["n"] | "");
    text(r.sub, o["s"] | "");
    const char *k = o["knopf"] | "";
    show(r.btn, k[0] != 0);
    text(r.btn_label, k);
    GN_TARGET[i] = o["ziel"] | "";
  }
  const char *want = PENDING_MODE == "abwesend" ? "abwesend" : "Nacht";
  char buf[40];
  if (GN_OPEN > 0) snprintf(buf, sizeof(buf), "Trotzdem %s", want);
  else snprintf(buf, sizeof(buf), PENDING_MODE == "abwesend" ? "Abwesend einschalten" : "Nacht einschalten");
  text(go_label, buf);
}

/** haus: Meldungen; liefert true, wenn eine neue Alarm-Meldung dazukam (Display aufwecken). */
inline bool apply_house(const std::string &s, lv_obj_t *none, lv_obj_t *appl) {
  JsonDocument doc;
  if (!parse(s, doc)) return false;
  JsonArray m = doc["meldungen"].as<JsonArray>();
  int alarms = 0;
  for (int i = 0; i < 4; i++) {
    if (i >= (int) m.size()) { show(ALERT_LBL[i], false); continue; }
    const char *lvl = m[i]["l"] | "info";
    if (std::strcmp(lvl, "alarm") == 0) alarms++;
    show(ALERT_LBL[i], true);
    std::string t = std::string("\xe2\x80\xa2 ") + (m[i]["t"] | "");
    text(ALERT_LBL[i], t.c_str());
    fg(ALERT_LBL[i], std::strcmp(lvl, "alarm") == 0 ? C_ALERT : std::strcmp(lvl, "warn") == 0 ? C_WARM : C_DIM);
  }
  show(none, m.size() == 0);
  std::string ap;
  for (JsonVariant g : doc["geraete"].as<JsonArray>()) {
    if (!ap.empty()) ap += " · ";
    ap += g.as<const char *>() ? g.as<const char *>() : "";
  }
  text(appl, ap.c_str());
  bool wake = WAKE && alarms > ALARMS_SEEN;
  ALARMS_SEEN = alarms;
  return wake;
}

// Uhr und Datum (deutsch)
inline void clock(esphome::ESPTime t, lv_obj_t *clk, lv_obj_t *date) {
  if (!t.is_valid()) return;
  static const char *WD[7] = {"Sonntag", "Montag", "Dienstag", "Mittwoch", "Donnerstag", "Freitag", "Samstag"};
  static const char *MO[12] = {"Januar", "Februar", "März", "April", "Mai", "Juni", "Juli", "August", "September", "Oktober", "November", "Dezember"};
  char buf[48];
  snprintf(buf, sizeof(buf), "%02d:%02d", t.hour, t.minute);
  text(clk, buf);
  snprintf(buf, sizeof(buf), "%s, %d. %s", WD[(t.day_of_week + 6) % 7], t.day_of_month, MO[(t.month + 11) % 12]);
  text(date, buf);
}

}  // namespace hd
