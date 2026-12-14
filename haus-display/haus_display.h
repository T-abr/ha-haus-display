// Haus Display – Darstellung der Inhalte, die die Haus Visualisierung schickt (API-Aktion haus_daten, Protokoll siehe
// README / DISPLAY_PROTOKOLL.md im Repository ha-haus-visualisierung). Die Integration liefert fertige Texte, Farben und
// Icons; hier wird nur gezeichnet. Eingebunden über esphome: includes; die Widgets meldet grundlagen.yaml beim Start an (hd::reg_*).
#pragma once
#include <string>
#include <vector>
#include <map>
#include <cstring>
#include <algorithm>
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
    {"air-conditioner", "\xf3\xb0\x80\x9b"},
    {"airplane", "\xf3\xb0\x80\x9d"},
    {"alarm-light", "\xf3\xb0\x9e\x8f"},
    {"alert", "\xf3\xb0\x80\xa6"},
    {"alert-circle", "\xf3\xb0\x80\xa8"},
    {"arrow-left", "\xf3\xb0\x81\x8d"},
    {"battery", "\xf3\xb0\x81\xb9"},
    {"battery-70", "\xf3\xb0\x82\x80"},
    {"bed", "\xf3\xb0\x8b\xa3"},
    {"bell", "\xf3\xb0\x82\x9a"},
    {"bell-alert", "\xf3\xb0\xb5\x99"},
    {"biohazard", "\xf3\xb0\x82\xa7"},
    {"blinds", "\xf3\xb0\x82\xac"},
    {"bottle-wine-outline", "\xf3\xb1\x8c\x90"},
    {"calendar", "\xf3\xb0\x83\xad"},
    {"calendar-clock", "\xf3\xb0\x83\xb0"},
    {"car", "\xf3\xb0\x84\x8b"},
    {"cctv", "\xf3\xb0\x9e\xae"},
    {"ceiling-light", "\xf3\xb0\x9d\xa9"},
    {"chart-donut", "\xf3\xb0\x9e\xaf"},
    {"check", "\xf3\xb0\x84\xac"},
    {"check-circle-outline", "\xf3\xb0\x97\xa1"},
    {"circle-outline", "\xf3\xb0\x9d\xa6"},
    {"close", "\xf3\xb0\x85\x96"},
    {"coffee", "\xf3\xb0\x85\xb6"},
    {"currency-eur", "\xf3\xb0\x86\xad"},
    {"desk-lamp", "\xf3\xb0\xa5\x9f"},
    {"door", "\xf3\xb0\xa0\x9a"},
    {"door-closed", "\xf3\xb0\xa0\x9b"},
    {"door-open", "\xf3\xb0\xa0\x9c"},
    {"doorbell-video", "\xf3\xb0\xa1\xa9"},
    {"eye", "\xf3\xb0\x88\x88"},
    {"fan", "\xf3\xb0\x88\x90"},
    {"fan-off", "\xf3\xb0\xa0\x9d"},
    {"fire", "\xf3\xb0\x88\xb8"},
    {"flash", "\xf3\xb0\x89\x81"},
    {"floor-lamp", "\xf3\xb0\xa3\x9d"},
    {"flower", "\xf3\xb0\x89\x8a"},
    {"garage", "\xf3\xb0\x9b\x99"},
    {"garage-open-variant", "\xf3\xb1\x8b\x94"},
    {"gate", "\xf3\xb0\x8a\x99"},
    {"gauge", "\xf3\xb0\x8a\x9a"},
    {"gesture-tap-button", "\xf3\xb1\x8a\xa8"},
    {"heat-pump", "\xf3\xb1\xa9\x83"},
    {"help-circle-outline", "\xf3\xb0\x98\xa5"},
    {"home", "\xf3\xb0\x8b\x9c"},
    {"home-account", "\xf3\xb0\xa0\xa6"},
    {"home-export-outline", "\xf3\xb0\xbe\x9b"},
    {"home-lightning-bolt", "\xf3\xb1\xa4\x83"},
    {"home-thermometer", "\xf3\xb0\xbd\x94"},
    {"home-variant", "\xf3\xb0\x8b\x9e"},
    {"lamp", "\xf3\xb0\x9a\xb5"},
    {"lan-disconnect", "\xf3\xb0\x8c\x99"},
    {"leaf", "\xf3\xb0\x8c\xaa"},
    {"led-strip-variant", "\xf3\xb1\x81\x91"},
    {"lightbulb", "\xf3\xb0\x8c\xb5"},
    {"lightbulb-group", "\xf3\xb1\x89\x93"},
    {"lightbulb-on", "\xf3\xb0\x9b\xa8"},
    {"lightbulb-outline", "\xf3\xb0\x8c\xb6"},
    {"lightning-bolt", "\xf3\xb1\x90\x8b"},
    {"lock", "\xf3\xb0\x8c\xbe"},
    {"lock-alert", "\xf3\xb0\xa3\xae"},
    {"lock-open", "\xf3\xb0\x8c\xbf"},
    {"lock-open-variant", "\xf3\xb0\xbf\x86"},
    {"molecule-co2", "\xf3\xb0\x9f\xa4"},
    {"motion-sensor", "\xf3\xb0\xb6\x91"},
    {"music", "\xf3\xb0\x9d\x9a"},
    {"newspaper-variant-outline", "\xf3\xb1\x80\x84"},
    {"palette", "\xf3\xb0\x8f\x98"},
    {"pool", "\xf3\xb0\x98\x86"},
    {"power", "\xf3\xb0\x90\xa5"},
    {"power-plug", "\xf3\xb0\x9a\xa5"},
    {"power-plug-outline", "\xf3\xb1\x90\xa5"},
    {"power-socket-eu", "\xf3\xb0\x9f\xa7"},
    {"radiator", "\xf3\xb0\x90\xb8"},
    {"recycle", "\xf3\xb0\x91\x8c"},
    {"robot-vacuum", "\xf3\xb0\x9c\x8d"},
    {"script-text", "\xf3\xb0\xaf\x82"},
    {"shield-check", "\xf3\xb0\x95\xa5"},
    {"shield-home", "\xf3\xb0\x9a\x8a"},
    {"shield-lock", "\xf3\xb0\xa6\x9d"},
    {"shower", "\xf3\xb0\xa6\xa0"},
    {"silverware-fork-knife", "\xf3\xb0\xa9\xb0"},
    {"snowflake", "\xf3\xb0\x9c\x97"},
    {"sofa", "\xf3\xb0\x92\xb9"},
    {"sofa-outline", "\xf3\xb1\x95\xad"},
    {"solar-power-variant", "\xf3\xb1\xa9\xb3"},
    {"speaker", "\xf3\xb0\x93\x83"},
    {"speaker-play", "\xf3\xb1\xad\xb2"},
    {"sprinkler", "\xf3\xb1\x81\x9f"},
    {"star", "\xf3\xb0\x93\x8e"},
    {"string-lights", "\xf3\xb1\x8a\xba"},
    {"television", "\xf3\xb0\x94\x82"},
    {"thermometer", "\xf3\xb0\x94\x8f"},
    {"thermostat", "\xf3\xb0\x8e\x93"},
    {"toggle-switch", "\xf3\xb0\x94\xa1"},
    {"toggle-switch-off-outline", "\xf3\xb0\xa8\x99"},
    {"transmission-tower", "\xf3\xb0\xb4\xbe"},
    {"trash-can-outline", "\xf3\xb0\xa9\xba"},
    {"tree-outline", "\xf3\xb0\xb9\xa9"},
    {"update", "\xf3\xb0\x9a\xb0"},
    {"view-dashboard", "\xf3\xb0\x95\xae"},
    {"washing-machine", "\xf3\xb0\x9c\xaa"},
    {"water", "\xf3\xb0\x96\x8c"},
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
    {"window-closed", "\xf3\xb0\x96\xae"},
    {"window-open-variant", "\xf3\xb1\x87\x9c"},
    {"window-shutter", "\xf3\xb1\x84\x9c"},
    {"window-shutter-open", "\xf3\xb1\x84\x9e"}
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

// LVGL kürzt mit long_mode DOT nur, wenn die Höhe feststeht; bei Höhe „Inhalt“ bricht der Text um und läuft
// über das Label darunter (z. B. langer Termin über die zweite Zeile der Kachel). Daher einzeilig festlegen.
inline void one_line(lv_obj_t *o) {
  if (lv_label_get_long_mode(o) != LV_LABEL_LONG_DOT) return;
  lv_style_value_t v;
  if (lv_obj_get_local_style_prop(o, LV_STYLE_HEIGHT, &v, 0) == LV_STYLE_RES_FOUND && v.num != LV_SIZE_CONTENT) return;
  lv_obj_set_height(o, lv_font_get_line_height(lv_obj_get_style_text_font(o, LV_PART_MAIN)));
}
inline void text(lv_obj_t *o, const char *s) {
  if (o == nullptr) return;
  one_line(o);
  const char *cur = lv_label_get_text(o);
  if (cur == nullptr || std::strcmp(cur, s ? s : "") != 0) lv_label_set_text(o, s ? s : "");
}
// Nur ändern, was sich ändert: LVGL zeichnet bei jedem Setzen eines Stils bzw. beim Ein-/Ausblenden neu,
// auch wenn der Wert gleich bleibt. Bei jedem Push kommen alle Kacheln, meist mit unveränderten Farben.
inline void show(lv_obj_t *o, bool on) {
  if (o == nullptr || lv_obj_has_flag(o, LV_OBJ_FLAG_HIDDEN) != on) return;
  if (on) lv_obj_remove_flag(o, LV_OBJ_FLAG_HIDDEN);
  else lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN);
}
inline void style_color(lv_obj_t *o, lv_style_prop_t p, lv_color_t c, lv_style_selector_t sel = 0) {
  if (o == nullptr) return;
  lv_style_value_t v;
  if (lv_obj_get_local_style_prop(o, p, &v, sel) == LV_STYLE_RES_FOUND && lv_color_eq(v.color, c)) return;
  v.color = c;
  lv_obj_set_local_style_prop(o, p, v, sel);
}
inline void style_num(lv_obj_t *o, lv_style_prop_t p, int32_t n, lv_style_selector_t sel = 0) {
  if (o == nullptr) return;
  lv_style_value_t v;
  if (lv_obj_get_local_style_prop(o, p, &v, sel) == LV_STYLE_RES_FOUND && v.num == n) return;
  v.num = n;
  lv_obj_set_local_style_prop(o, p, v, sel);
}
inline void fg(lv_obj_t *o, lv_color_t c) { style_color(o, LV_STYLE_TEXT_COLOR, c); }

// ---------- angemeldete Widgets ----------
struct Tile { lv_obj_t *box, *icon, *name, *value, *sub, *bar, *under; };
struct Row { lv_obj_t *box, *icon, *name, *sub, *btn, *btn_label; };
struct Room { lv_obj_t *box, *name, *temp, *hum; };
struct ETile { lv_obj_t *box, *icon, *name, *value, *sub; };
struct EPage { lv_obj_t *icon, *title, *empty; };
struct TRow { lv_obj_t *box, *strich, *zeit, *titel, *kal; };
static TRow TROWS[8];

static Tile TILES[4];
static std::string TILE_KEY[4];   // Art der Kachel ("k"), entscheidet, was ein Tipp tut
static Row GN[5];
static Room ROOMS[8];
static ETile ET[3][6];             // eigene Seiten: je bis zu sechs Kacheln
static EPage EP[3];
struct Luft { lv_obj_t *box, *icon, *value; };
static Luft LUFT;                  // CO₂-Ampel im Kopf der Raumseite (nur eigene Seite 1)
static lv_obj_t *DOCK[9];          // start, energie, klima, haus, eigene Seiten 1–3, termine = „Heute“ (im Dock nach haus), wetter (nach energie)
static lv_obj_t *MODE_BTN[4];      // zuhause, nacht, abwesend, urlaub
static lv_obj_t *ALERT_LBL[4];
// „Was war los?“ auf der Seite Haus (ab 0.11.0): Überschrift und bis zu vier Zeilen (Uhrzeit, Symbol, Text)
struct LosRow { lv_obj_t *box, *zeit, *icon, *text; };
static lv_obj_t *LOS_HEAD = nullptr;
static LosRow LOS[4];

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
// Bildschirmschoner
struct SvItem { lv_obj_t *box, *icon, *text; };
static lv_obj_t *SAVER = nullptr;
static SvItem SV_Z[4], SV_T[3], SV_H, SV_S;
static int SAVER_MIN = 0, SAVER_BRIGHT = 20;

// ---------- Bedienung: sofortige Rückmeldung, Stellen per langem Tippen ----------
// Je Kachel: a = Tipp schaltet (Integration), w = Helligkeit bzw. Position 0–100 (-1 = nicht stellbar), wa = "hell"|"pos"
struct Act { bool tap = false; int w = -1; std::string art; };
static Act TILE_ACT[4], ET_ACT[3][6];
inline void read_act(Act &a, JsonObject o) {
  a.tap = o["a"] | false;
  a.w = o["w"].is<int>() ? o["w"].as<int>() : -1;
  a.art = o["wa"] | "";
}
// Nach einem Tipp zeigt die Kachel sofort „…“, bis die Integration den neuen Zustand schickt (spätestens nach 4 s
// wieder der alte Text, z. B. bei Szenen, deren Zustand sich nicht ändert)
struct Pending { lv_obj_t *value = nullptr; std::string old; uint32_t until = 0; };
static Pending PEND[4];
inline void tap_feedback(lv_obj_t *value, const Act &a) {
  if (!a.tap || !value) return;
  Pending *slot = &PEND[0];
  for (auto &p : PEND) {
    if (p.value == value) { slot = &p; break; }
    if (!p.value) slot = &p;
  }
  if (slot->value != value) slot->old = lv_label_get_text(value);
  slot->value = value;
  slot->until = lv_tick_get() + 4000;
  lv_label_set_text(value, "\xe2\x80\xa6");
}
inline void pending_clear(lv_obj_t *value) {
  for (auto &p : PEND) if (p.value == value) p = Pending();
}
inline void pending_tick() {
  uint32_t now = lv_tick_get();
  for (auto &p : PEND) {
    if (p.value && (int32_t) (now - p.until) >= 0) {
      lv_label_set_text(p.value, p.old.c_str());
      p = Pending();
    }
  }
}
// Stellen (Helligkeit, Rollo-Position) im Fenster „stell“: langer Druck öffnet es, Loslassen des Reglers schickt wert:<ziel>:<0–100>
static lv_obj_t *ST_BOX = nullptr, *ST_TITLE = nullptr, *ST_VAL = nullptr, *ST_SLIDER = nullptr;
static std::string ST_ZIEL, ST_ART;
static bool LONG = false;  // langer Druck: das folgende „click“ der Kachel ignorieren
inline bool take_long() { bool l = LONG; LONG = false; return l; }
inline void stell_value(int v) {
  char buf[32];
  if (ST_ART == "pos") snprintf(buf, sizeof(buf), v <= 0 ? "zu" : v >= 100 ? "offen" : "%d %% offen", v);
  else snprintf(buf, sizeof(buf), v <= 0 ? "aus" : "%d %%", v);
  text(ST_VAL, buf);
}
inline bool stell_open(const Act &a, lv_obj_t *name, const char *ziel) {
  if (a.w < 0 || !ST_BOX) return false;
  LONG = true;
  ST_ZIEL = ziel;
  ST_ART = a.art;
  text(ST_TITLE, name ? lv_label_get_text(name) : "");
  lv_slider_set_value(ST_SLIDER, a.w, LV_ANIM_OFF);
  stell_value(a.w);
  show(ST_BOX, true);
  return true;
}
inline std::string stell_target() {
  return "wert:" + ST_ZIEL + ":" + std::to_string((int) lv_slider_get_value(ST_SLIDER));
}

inline void reg_tile(int k, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *name, lv_obj_t *value, lv_obj_t *sub, lv_obj_t *bar, lv_obj_t *under) {
  TILES[k] = {box, ic, name, value, sub, bar, under};
  // farbige Abschnitte „#rrggbb Text#“ in den Feldern vr/sr
  if (value) lv_label_set_recolor(value, true);
  if (sub) lv_label_set_recolor(sub, true);
}
inline void reg_row(int i, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *name, lv_obj_t *sub, lv_obj_t *btn, lv_obj_t *bl) {
  GN[i] = {box, ic, name, sub, btn, bl};
}
inline void reg_room(int i, lv_obj_t *box, lv_obj_t *name, lv_obj_t *temp, lv_obj_t *hum) { ROOMS[i] = {box, name, temp, hum}; }
inline void reg_trow(int i, lv_obj_t *box, lv_obj_t *strich, lv_obj_t *zeit, lv_obj_t *titel, lv_obj_t *kal) { TROWS[i] = {box, strich, zeit, titel, kal}; }
inline void reg_los(int i, lv_obj_t *box, lv_obj_t *zeit, lv_obj_t *ic, lv_obj_t *txt) { LOS[i] = {box, zeit, ic, txt}; }
inline void reg_page(int p, lv_obj_t *ic, lv_obj_t *title, lv_obj_t *empty) { EP[p] = {ic, title, empty}; }
inline void reg_luft(lv_obj_t *box, lv_obj_t *ic, lv_obj_t *value) { LUFT = {box, ic, value}; }
inline void reg_etile(int p, int k, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *name, lv_obj_t *value, lv_obj_t *sub) { ET[p][k] = {box, ic, name, value, sub}; }

// ---------- Bereiche zeichnen ----------
inline bool parse(const std::string &s, JsonDocument &doc) {
  if (s.empty()) return false;
  return !deserializeJson(doc, s);
}

// Dock: Knöpfe teilen sich die Breite, sobald mehr als vier sichtbar sind (bis zu sieben mit eigenen Seiten)
inline void dock_layout() {
  int n = 0;
  for (lv_obj_t *b : DOCK)
    if (b && !lv_obj_has_flag(b, LV_OBJ_FLAG_HIDDEN)) n++;
  int w = n <= 4 ? 92 : 464 / n - 4;
  for (lv_obj_t *b : DOCK) {
    if (b == nullptr) continue;
    lv_obj_set_width(b, w);
    uint32_t c = lv_obj_get_child_count(b);
    if (c > 1) {
      lv_obj_t *l = lv_obj_get_child(b, 1);
      lv_label_set_long_mode(l, LV_LABEL_LONG_DOT);
      lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
      lv_obj_set_width(l, w - 6);
    }
  }
}

/** einstellungen: Seiten im Dock, Helligkeit, Hinweis. Liefert die gewünschte Helligkeit in %. */
// Dock: aktive Seite hervorheben (Fläche hell, Symbol blau, Text weiß), die anderen grau
inline void dock(int active) {
  for (int k = 0; k < 9; k++) {
    lv_obj_t *b = DOCK[k];
    if (b == nullptr) continue;
    bool on = k == active;
    style_color(b, LV_STYLE_BG_COLOR, lv_color_hex(0xffffff));
    style_num(b, LV_STYLE_BG_OPA, on ? LV_OPA_10 : LV_OPA_TRANSP);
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
  bool tm = false, wx = false;  // Seite „Termine“ (ab 0.10.0) steht im Dock nach „Haus“, „Wetter“ (ab 0.11.0) nach „Energie“
  for (JsonVariant p : pages) {
    const char *k = p.as<const char *>() ? p.as<const char *>() : "";
    if (std::strcmp(k, "termine") == 0) tm = true;
    if (std::strcmp(k, "wetter") == 0) wx = true;
  }
  show(DOCK[7], tm);
  show(DOCK[8], wx);
  dock_layout();
  BRIGHT_DAY = doc["hell_tag"] | 80;
  BRIGHT_NIGHT = doc["hell_nacht"] | 10;
  WAKE = doc["wecken"] | true;
  HINT_ON = doc["hinweis"] | true;
  NIGHT = doc["nacht"] | false;
  SAVER_MIN = doc["schoner"] | 0;
  SAVER_BRIGHT = doc["schoner_hell"] | 20;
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

// Tipp auf Kachel k: 1/2/3/4/5 = Seite Energie/Klima/Haus/Heute/Wetter öffnen (nur wenn im Dock eingeschaltet), 0 = an die Integration melden
inline int tile_page(int k, lv_obj_t *dock_en, lv_obj_t *dock_kl, lv_obj_t *dock_haus) {
  const std::string &key = TILE_KEY[k];
  auto on = [](lv_obj_t *b) { return b && !lv_obj_has_flag(b, LV_OBJ_FLAG_HIDDEN); };
  if ((key == "pv_jetzt" || key == "energie_heute" || key == "strompreis") && on(dock_en)) return 1;
  if (key == "klima_mittel" && on(dock_kl)) return 2;
  if ((key == "meldungen" || key == "geraete") && on(dock_haus)) return 3;
  if (key == "morgen" && on(DOCK[7])) return 4;
  if (key == "wetter" && on(DOCK[8])) return 5;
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
    read_act(TILE_ACT[k], o);
    pending_clear(t.value);
    show(t.box, true);
    text(t.icon, icon(o["i"]));
    fg(t.icon, color(o["f"], C_DIM));
    text(t.name, o["n"] | "");
    text(t.value, o["vr"].is<const char *>() ? o["vr"].as<const char *>() : (o["v"] | ""));
    fg(t.value, color(o["vf"], C_TEXT));
    text(t.sub, o["sr"].is<const char *>() ? o["sr"].as<const char *>() : (o["s"] | ""));
    text(t.under, o["u"] | "");
    int b = o["b"] | -1;
    show(t.bar, b >= 0);
    if (b >= 0 && t.bar) {
      lv_bar_set_value(t.bar, b, LV_ANIM_OFF);
      style_color(t.bar, LV_STYLE_BG_COLOR, color(o["bf"], C_OK), LV_PART_INDICATOR);
    }
    bool hot = o["hot"] | false;
    style_color(t.box, LV_STYLE_BORDER_COLOR, hot ? lv_color_hex(0xf2c230) : lv_color_hex(0xffffff));
    style_num(t.box, LV_STYLE_BORDER_OPA, hot ? LV_OPA_COVER : 23);
    style_num(t.box, LV_STYLE_BORDER_WIDTH, hot ? 2 : 1);
  }
}

/** CO₂-Ampel der Raumseite: {i, f, v} oder fehlt; der Titel macht ihr rechts Platz */
inline void apply_luft(JsonVariant l) {
  bool on = l.is<JsonObject>() && (l["v"] | "")[0] != 0;
  show(LUFT.box, on);
  if (EP[0].title) style_num(EP[0].title, LV_STYLE_WIDTH, on ? 290 : 410);
  if (!on) return;
  lv_color_t c = color(l["f"], C_DIM);
  text(LUFT.icon, icon(l["i"] | "molecule-co2"));
  fg(LUFT.icon, c);
  text(LUFT.value, l["v"] | "");
  fg(LUFT.value, c);
}

/** eigene: bis zu drei Seiten [{n, i, l, k: [{i, f, n, v, vf, s}]}]; Seiten ohne Eintrag verschwinden aus dem Dock;
    l (nur Seite 1 = Raumseite): CO₂-Ampel {i, f, v} */
inline void apply_custom(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  JsonArray arr = doc.as<JsonArray>();
  if (arr.size() == 0) apply_luft(JsonVariant());
  for (int p = 0; p < 3; p++) {
    bool on = p < (int) arr.size();
    show(DOCK[4 + p], on);
    if (!on) continue;
    JsonObject pg = arr[p];
    if (p == 0) apply_luft(pg["l"]);
    const char *ic = icon(pg["i"] | "view-dashboard");
    if (DOCK[4 + p] && lv_obj_get_child_count(DOCK[4 + p]) > 1) {
      text(lv_obj_get_child(DOCK[4 + p], 0), ic);
      text(lv_obj_get_child(DOCK[4 + p], 1), pg["n"] | "");
    }
    text(EP[p].icon, ic);
    text(EP[p].title, pg["n"] | "");
    JsonArray ks = pg["k"].as<JsonArray>();
    show(EP[p].empty, ks.size() == 0);
    for (int k = 0; k < 6; k++) {
      ETile &t = ET[p][k];
      if (k >= (int) ks.size()) { show(t.box, false); continue; }
      JsonObject o = ks[k];
      read_act(ET_ACT[p][k], o);
      pending_clear(t.value);
      show(t.box, true);
      text(t.icon, icon(o["i"]));
      fg(t.icon, color(o["f"], C_DIM));
      text(t.name, o["n"] | "");
      text(t.value, o["v"] | "");
      fg(t.value, color(o["vf"], C_TEXT));
      text(t.sub, o["s"] | "");
    }
  }
  dock_layout();
}

// ---------- Bildschirmschoner ----------
inline bool saver_on() { return SAVER && !lv_obj_has_flag(SAVER, LV_OBJ_FLAG_HIDDEN); }
inline bool saver_due() {
  return SAVER && SAVER_MIN > 0 && !saver_on() && !UPDATING && lv_display_get_inactive_time(nullptr) >= (uint32_t) SAVER_MIN * 60000u;
}
inline void sv_item(SvItem &it, JsonVariant o, lv_color_t fallback) {
  const char *txt = o["t"] | "";
  bool on = o.is<JsonObject>() && txt[0] != 0;
  show(it.box, on);
  if (!on) return;
  text(it.icon, icon(o["i"]));
  fg(it.icon, color(o["f"], fallback));
  text(it.text, txt);
}
/** schoner: {zeile: [{i, t}], termine: [{i, f, t, hot}], hinweis: {i, t} | null, status: {i, f, t}} */
inline void apply_saver(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc) || !doc.is<JsonObject>()) return;
  JsonArray z = doc["zeile"].as<JsonArray>(), tm = doc["termine"].as<JsonArray>();
  for (int k = 0; k < 4; k++) sv_item(SV_Z[k], k < (int) z.size() ? JsonVariant(z[k]) : JsonVariant(), C_DIM);
  for (int k = 0; k < 3; k++) {
    JsonVariant o = k < (int) tm.size() ? JsonVariant(tm[k]) : JsonVariant();
    sv_item(SV_T[k], o, C_DIM);
    bool hot = o["hot"] | false;
    if (SV_T[k].text) fg(SV_T[k].text, hot ? C_WARM : C_TEXT);
  }
  sv_item(SV_H, JsonVariant(doc["hinweis"]), C_OK);
  sv_item(SV_S, JsonVariant(doc["status"]), C_OK);
}

// ---------- Klingel (wie das Overlay im Panel) ----------
static lv_obj_t *BELL = nullptr, *BELL_ICON = nullptr, *BELL_TITLE = nullptr, *BELL_SUB = nullptr, *BELL_COUNT = nullptr,
                *BELL_IMG = nullptr, *BELL_NONE = nullptr, *BELL_DOOR = nullptr, *BELL_DOOR_LBL = nullptr;
static int BELL_N = 0, BELL_CLOSED = 0;  // n der Integration; zuletzt am Display geschlossen
static long BELL_UNTIL = 0;               // Unix-Zeit, zu der das Overlay schließt
static std::string BELL_URL;              // Standbild der Kamera (von Home Assistant verkleinert)
static bool BELL_ARMED = false;           // „Tür öffnen“ einmal getippt
inline bool bell_on() { return BELL && !lv_obj_has_flag(BELL, LV_OBJ_FLAG_HIDDEN); }
inline void bell_close() {
  BELL_CLOSED = BELL_N;
  BELL_ARMED = false;
  show(BELL, false);
}
/** klingel: {n, t, s, bild, tuer, offen, bis} | null. true = klingelt neu (Display wecken, Bild laden). */
inline bool apply_bell(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc) || !doc.is<JsonObject>()) {
    show(BELL, false);
    BELL_URL.clear();
    BELL_UNTIL = 0;
    BELL_ARMED = false;
    return false;
  }
  int n = doc["n"] | 0;
  bool neu = n != BELL_N && n != BELL_CLOSED;
  text(BELL_ICON, icon("doorbell-video"));
  text(BELL_TITLE, doc["t"] | "Es klingelt");
  text(BELL_SUB, doc["s"] | "");
  BELL_URL = doc["bild"] | "";
  BELL_UNTIL = doc["bis"] | 0L;
  bool tuer = doc["tuer"] | false, offen = doc["offen"] | false;
  show(BELL_DOOR, tuer);
  if (offen) {
    BELL_ARMED = false;
    text(BELL_DOOR_LBL, "Türöffner ausgelöst");
  } else if (n != BELL_N) {
    BELL_ARMED = false;
    text(BELL_DOOR_LBL, "Tür öffnen");
  }
  if (neu) {
    show(BELL_IMG, false);  // altes Bild vom letzten Klingeln nicht zeigen
    text(BELL_NONE, BELL_URL.empty() ? "Kein Kamerabild" : "Bild wird geladen …");
    show(BELL_NONE, true);
    show(BELL, true);
  }
  BELL_N = n;
  return neu;
}
/** Jede Sekunde: „schließt in … s“; ohne Verbindung schließt das Display selbst */
inline void bell_tick(long now) {
  if (!bell_on() || BELL_UNTIL <= 0 || now < 1000000000L) return;
  long left = BELL_UNTIL - now;
  if (left < -5) { show(BELL, false); return; }
  char buf[32];
  snprintf(buf, sizeof(buf), "schließt in %ld s", left > 0 ? left : 0);
  text(BELL_COUNT, buf);
}
inline void bell_image_ready() {
  show(BELL_IMG, true);
  show(BELL_NONE, false);
}
/** „Tür öffnen“: erst scharf machen, beim zweiten Tipp auslösen (true = an die Integration melden) */
inline bool bell_door_tap() {
  if (!BELL_ARMED) {
    BELL_ARMED = true;
    text(BELL_DOOR_LBL, "Nochmal tippen zum Öffnen");
    return false;
  }
  BELL_ARMED = false;
  text(BELL_DOOR_LBL, "Tür wird geöffnet …");
  return true;
}
inline void bell_disarm() {
  if (!BELL_ARMED) return;
  BELL_ARMED = false;
  text(BELL_DOOR_LBL, "Tür öffnen");
}

// ---------- Alarm-Vollbild: offener Alarm füllt den Bildschirm, Quittieren und 1 h stumm am Gerät ----------
static lv_obj_t *ALARM = nullptr, *AL_ICON = nullptr, *AL_TITLE = nullptr, *AL_SUB = nullptr, *AL_MORE = nullptr;
static std::string ALARM_KEY;  // Schlüssel der gezeigten Meldung (k)
inline bool alarm_on() { return ALARM && !lv_obj_has_flag(ALARM, LV_OBJ_FLAG_HIDDEN); }
/** alarm: {k, t, s, i, mehr} | null. true = neue Meldung (Display wecken). */
inline bool apply_alarm(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc) || !doc.is<JsonObject>()) {
    show(ALARM, false);
    ALARM_KEY.clear();
    return false;
  }
  std::string k = doc["k"] | "";
  bool neu = k != ALARM_KEY;
  ALARM_KEY = k;
  text(AL_ICON, icon(doc["i"] | "alarm-light"));
  text(AL_TITLE, doc["t"] | "Alarm");
  text(AL_SUB, doc["s"] | "");
  int mehr = doc["mehr"] | 0;
  char buf[40] = "";
  if (mehr == 1) snprintf(buf, sizeof(buf), "+ 1 weiterer Alarm");
  else if (mehr > 1) snprintf(buf, sizeof(buf), "+ %d weitere Alarme", mehr);
  text(AL_MORE, buf);
  show(ALARM, true);
  return neu;
}
/** Ziel für „Quittieren“ (ok) bzw. „1 h stumm“ (stumm); Rückmeldung, bis die Integration den neuen Stand schickt. */
inline std::string alarm_tap(const char *act) {
  text(AL_MORE, "\xe2\x80\xa6");
  return std::string("alarm:") + act + ":" + ALARM_KEY;
}

// ---------- Wecken über Bewegungsmelder: Die Integration schickt {n, h, s}, solange der Melder an ist ----------
static int WAKE_N = 0;  // zuletzt gesehenes n
/** wecken: {n, h, s} | null. true = neues n (Display mit Helligkeit h für s Sekunden wecken). */
inline bool apply_wake(const std::string &s, int &h, int &secs) {
  JsonDocument doc;
  if (!parse(s, doc) || !doc.is<JsonObject>()) return false;
  int n = doc["n"] | 0;
  if (n == WAKE_N) return false;
  WAKE_N = n;
  h = doc["h"] | BRIGHT_DAY;
  secs = doc["s"] | 60;
  return true;
}

// ---------- Popup: kurze Meldung mit „OK“ über dem Dock ----------
static lv_obj_t *POPUP = nullptr, *PU_ICON = nullptr, *PU_TITLE = nullptr, *PU_SUB = nullptr, *PU_MORE = nullptr;
static int POPUP_N = 0;  // n des gezeigten Popups
/** popup: {n, i, f, t, s, mehr, wecken} | null. true = neues Popup, das wecken soll. */
inline bool apply_popup(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc) || !doc.is<JsonObject>()) {
    show(POPUP, false);
    return false;
  }
  int n = doc["n"] | 0;
  bool neu = n != POPUP_N;
  POPUP_N = n;
  text(PU_ICON, icon(doc["i"] | "bell-alert"));
  fg(PU_ICON, color(doc["f"], C_WARM));
  text(PU_TITLE, doc["t"] | "");
  text(PU_SUB, doc["s"] | "");
  int mehr = doc["mehr"] | 0;
  char buf[32] = "";
  if (mehr == 1) snprintf(buf, sizeof(buf), "+ 1 weitere Meldung");
  else if (mehr > 1) snprintf(buf, sizeof(buf), "+ %d weitere Meldungen", mehr);
  text(PU_MORE, buf);
  show(POPUP, true);
  return neu && (doc["wecken"] | false);
}
/** „OK“: sofort ausblenden (das nächste kommt von der Integration) und das Ziel popup:ok:<n> liefern. */
inline std::string popup_ok() {
  show(POPUP, false);
  return "popup:ok:" + std::to_string(POPUP_N);
}

// ---------- PIN-Tastenfeld (wie im Panel): Die Integration entscheidet, wann eine PIN nötig ist, und prüft sie ----------
static lv_obj_t *PIN = nullptr, *PIN_TITLE = nullptr, *PIN_DOTS = nullptr, *PIN_MSG = nullptr;
static int PIN_N = 0;               // n der Integration (neue Abfrage)
static std::string PIN_KEY, PIN_VAL;  // Einmalschlüssel, bisherige Eingabe (höchstens 8 Ziffern)
inline bool pin_on() { return PIN && !lv_obj_has_flag(PIN, LV_OBJ_FLAG_HIDDEN); }
inline void pin_dots() {
  std::string s;
  size_t n = std::max<size_t>(4, PIN_VAL.size());
  for (size_t i = 0; i < n; i++) {
    if (i) s += "  ";
    s += i < PIN_VAL.size() ? "•" : "·";
  }
  text(PIN_DOTS, s.c_str());
}
inline void pin_close() {
  PIN_VAL.clear();
  show(PIN, false);
}
/** pin: {n, t, k, f} | null. true = neue Abfrage (Display wecken). */
inline bool apply_pin(const std::string &s) {
  JsonDocument doc;
  if (!parse(s, doc) || !doc.is<JsonObject>()) {
    pin_close();
    return false;
  }
  int n = doc["n"] | 0;
  bool neu = n != PIN_N;
  PIN_N = n;
  PIN_KEY = doc["k"] | "";
  PIN_VAL.clear();  // neuer Schlüssel = neuer Versuch
  text(PIN_TITLE, doc["t"] | "Geschützte Aktion");
  text(PIN_MSG, doc["f"] | "");
  pin_dots();
  if (neu) {
    if (bell_on()) {  // „Tür wird geöffnet …“ zurücksetzen; nach richtiger PIN meldet die Klingel „Türöffner ausgelöst“
      BELL_ARMED = false;
      text(BELL_DOOR_LBL, "Tür öffnen");
    }
    show(PIN, true);
  }
  return neu;
}
/** Taste 0–9, 10 = Löschen, 11 = OK. Liefert das Ziel für die Integration (pin:<ziffern>) oder "". Jede Ziffer geht
 *  verschleiert: (Ziffer + Schlüsselziffer) mod 10, damit die PIN nicht lesbar in Home Assistant aufgezeichnet wird. */
inline std::string pin_key(int k) {
  if (k == 11) {
    if (PIN_VAL.size() < 4) return "";
    std::string z = "pin:";
    for (size_t i = 0; i < PIN_VAL.size(); i++)
      z += char('0' + (PIN_VAL[i] - '0' + (i < PIN_KEY.size() ? PIN_KEY[i] - '0' : 0)) % 10);
    PIN_VAL.clear();
    pin_dots();
    text(PIN_MSG, "Wird geprüft …");
    return z;
  }
  if (k == 10) {
    if (!PIN_VAL.empty()) PIN_VAL.pop_back();
  } else if (k >= 0 && k <= 9 && PIN_VAL.size() < 8) {
    PIN_VAL += char('0' + k);
  }
  text(PIN_MSG, "");
  pin_dots();
  return "";
}

inline void apply_hint(const std::string &s, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *title, lv_obj_t *sub, lv_obj_t *btn, lv_obj_t *bl) {
  JsonDocument doc;
  bool ok = parse(s, doc) && doc.is<JsonObject>();
  show(box, ok && HINT_ON);
  if (!ok) { HINT_TARGET.clear(); return; }
  lv_color_t c = color(doc["f"], C_WARM);
  text(ic, icon(doc["i"]));
  fg(ic, c);
  style_color(box, LV_STYLE_BORDER_COLOR, c);
  style_color(box, LV_STYLE_BG_COLOR, c);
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
    style_num(lines[i], LV_STYLE_LINE_OPA, (f[keys[i]] | 0) != 0 ? LV_OPA_COVER : 60);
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

/** termine: [{k: 1, t} | {z, t, s, f}] – Überschrift (z. B. „Morgen“) bzw. Termin (Uhrzeit, Titel, Kalender, Farbe) */
inline void apply_termine(const std::string &s, lv_obj_t *none) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  JsonArray arr = doc.as<JsonArray>();
  show(none, arr.size() == 0);
  for (int i = 0; i < 8; i++) {
    TRow &r = TROWS[i];
    if (i >= (int) arr.size()) { show(r.box, false); continue; }
    JsonObject o = arr[i];
    bool head = (o["k"] | 0) == 1;
    show(r.box, true);
    style_num(r.box, LV_STYLE_BG_OPA, head ? LV_OPA_TRANSP : 15);
    style_num(r.box, LV_STYLE_BORDER_OPA, head ? LV_OPA_TRANSP : 23);
    show(r.strich, !head);
    if (!head) style_color(r.strich, LV_STYLE_BG_COLOR, color(o["f"], C_ACCENT));
    text(r.zeit, head ? "" : (o["z"] | ""));
    text(r.titel, o["t"] | "");
    fg(r.titel, head ? C_ACCENT : C_TEXT);
    text(r.kal, head ? "" : (o["s"] | ""));
  }
}

/** heute (ab 0.12.0): {i, t, s} – Wetterzeile der Seite „Heute“ (Symbol, Temperatur jetzt, Tief/Hoch und Regen); null blendet sie aus */
inline void apply_heute(const std::string &s, lv_obj_t *box, lv_obj_t *ic, lv_obj_t *temp, lv_obj_t *txt) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  bool on = doc.is<JsonObject>();
  show(box, on);
  if (!on) return;
  text(ic, icon(doc["i"] | "weather-partly-cloudy"));
  text(temp, doc["t"] | "");
  text(txt, doc["s"] | "");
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

/** haus: Meldungen, fertige Geräte, „Was war los?“; liefert true, wenn eine neue Alarm-Meldung dazukam (Display aufwecken). */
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
  show(appl, !ap.empty());
  // „Was war los?“ steht in derselben Spalte darunter: insgesamt passen 7 Zeilen über das Dock (Meldungen bzw.
  // „Keine Meldungen“, Geräte, Überschrift, Ereignisse), also so viele Ereignisse, wie noch Platz ist
  JsonArray los = doc["los"].as<JsonArray>();
  int used = std::max(1, std::min((int) m.size(), 4)) + (ap.empty() ? 0 : 1) + 1;
  int n = std::min({(int) los.size(), 7 - used, 4});
  show(LOS_HEAD, n > 0);
  for (int i = 0; i < 4; i++) {
    LosRow &r = LOS[i];
    if (i >= n) { show(r.box, false); continue; }
    JsonObject o = los[i];
    show(r.box, true);
    text(r.zeit, o["z"] | "");
    text(r.icon, icon(o["i"]));
    fg(r.icon, color(o["f"], C_DIM));
    text(r.text, o["t"] | "");
  }
  bool wake = WAKE && alarms > ALARMS_SEEN;
  ALARMS_SEEN = alarms;
  return wake;
}

// ---------- Seite „Wetter“ (ab 0.11.0): Kurven der nächsten 12 Stunden ----------
// Die Integration schickt die Werte schon auf 0–100 skaliert (-1 = fehlt); hier wird nur gezeichnet.
// Die zwölf Säulen je Kurve entstehen beim Start in C++ statt als 24 Widgets in YAML.
static const int WX_N = 12;
struct Bars { lv_obj_t *box = nullptr; int w = 0, h = 0; lv_obj_t *bar[WX_N] = {}; };
static Bars WX_R, WX_P;
static lv_obj_t *WX_LINE = nullptr;
static int WX_LW = 0, WX_LH = 0;
static lv_point_precise_t WX_PTS[WX_N];
static lv_obj_t *WX_HOUR[6];  // Stunden unter den Kurven, jede zweite
inline void reg_bars(Bars &b, lv_obj_t *box, int w, int h, uint32_t rgb) {
  b.box = box; b.w = w; b.h = h;
  for (int i = 0; i < WX_N; i++) {
    lv_obj_t *o = lv_obj_create(box);
    lv_obj_remove_style_all(o);
    lv_obj_remove_flag(o, (lv_obj_flag_t) (LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_SCROLLABLE));
    lv_obj_set_style_bg_color(o, lv_color_hex(rgb), 0);
    lv_obj_set_style_bg_opa(o, LV_OPA_80, 0);
    lv_obj_set_style_radius(o, 3, 0);
    lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN);
    b.bar[i] = o;
  }
}
inline void reg_wx_line(lv_obj_t *line, int w, int h) { WX_LINE = line; WX_LW = w; WX_LH = h; }
inline void wx_bars(Bars &b, JsonArray v) {
  int slot = b.w / WX_N;
  for (int i = 0; i < WX_N; i++) {
    int p = i < (int) v.size() ? (v[i] | -1) : -1;
    int bh = p < 0 ? 0 : std::max(p > 0 ? 2 : 0, p * (b.h - 2) / 100);
    if (bh == 0) { show(b.bar[i], false); continue; }
    lv_obj_set_size(b.bar[i], slot - 8, bh);
    lv_obj_set_pos(b.bar[i], i * slot + 4, b.h - bh);
    show(b.bar[i], true);
  }
}
inline void wx_line(JsonArray v) {
  if (WX_LINE == nullptr) return;
  int slot = WX_LW / WX_N, n = 0;
  for (int i = 0; i < WX_N && i < (int) v.size(); i++) {
    int p = v[i] | -1;
    if (p < 0) continue;
    WX_PTS[n].x = i * slot + slot / 2;
    WX_PTS[n].y = WX_LH - 3 - p * (WX_LH - 6) / 100;
    n++;
  }
  show(WX_LINE, n > 1);
  if (n > 1) lv_line_set_points(WX_LINE, WX_PTS, n);
}
inline void apply_wetter(const std::string &s, lv_obj_t *ic, lv_obj_t *now, lv_obj_t *t_v, lv_obj_t *r_v, lv_obj_t *p_v, lv_obj_t *none) {
  JsonDocument doc;
  if (!parse(s, doc)) return;
  text(ic, icon(doc["i"] | "weather-partly-cloudy"));
  text(now, doc["jetzt"] | "");
  JsonArray h = doc["h"].as<JsonArray>();
  show(none, h.size() == 0);
  for (int k = 0; k < 6; k++) text(WX_HOUR[k], 2 * k < (int) h.size() ? (h[2 * k] | "") : "");
  wx_line(doc["t"].as<JsonArray>());
  wx_bars(WX_R, doc["r"].as<JsonArray>());
  wx_bars(WX_P, doc["p"].as<JsonArray>());
  text(t_v, doc["t_v"] | "");
  text(r_v, doc["r_v"] | "");
  text(p_v, doc["p_v"] | "");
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
