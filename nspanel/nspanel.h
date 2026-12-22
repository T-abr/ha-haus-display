// Haus NSPanel – Bereich `panel` der Integration auf die Nextion-Anzeige bringen (DISPLAY_PROTOKOLL.md, „NSPanel“).
// Die Integration schickt Seite, Texte und Balken fertig; hier wird nur übersetzt (UTF-8 → ISO-8859-1 der Anzeige),
// der Countdown sekundengenau weitergezählt und die Helligkeit nach der Ruhezeit abgesenkt.
#pragma once

#include <cmath>
#include <string>
#include <utility>
#include <vector>

#include "esphome/components/json/json_util.h"
#include "esphome/components/nextion/nextion.h"
#include "esphome/core/hal.h"

namespace np {

constexpr int PROTOKOLL = 1;  // wie hd::PROTOKOLL und PROTOCOL in display.py der Integration

struct Panel {
  std::string seite = "unscharf";
  std::vector<std::pair<std::string, std::string>> t;  // Textfeld → Text
  std::vector<std::pair<std::string, int>> j;          // Balken → 0–100
  int zahl = 0;       // Restsekunden beim Eintreffen (Countdown), 0 = keiner
  int ges = 0;        // ganze Dauer des Countdowns in Sekunden (für den Balken)
  std::string piep;   // ausgang | eingang | alarm | leer
  int ton_n = -1;     // Zähler des letzten Einzeltons
  std::string ton;    // ok | fehler | leer
  int hell = 80, ruhe = 20, ruhe_s = 60;
  bool toene = true, klick = true;
  int laut = 100;     // Lautstärke des Summers in %
  uint32_t zahl_at = 0;
};

inline Panel P;
inline bool ZUGEORDNET = false;
inline std::string GEZEIGT;  // Seite, die die Anzeige gerade zeigt
inline uint32_t BERUEHRT = 0;
inline int REST = -1;

inline void touched() { BERUEHRT = millis(); }

inline void set_protokoll(const std::string &daten) {
  ZUGEORDNET = daten == std::to_string(PROTOKOLL);
  GEZEIGT.clear();
}

// UTF-8 → ISO-8859-1 (Zeichensatz der Schriften in alarm.tft); was es dort nicht gibt, wird ersetzt.
// Anführungszeichen würden den Nextion-Befehl beenden, Zeilenumbruch schreibt die Anzeige als \r.
inline std::string latin1(const std::string &s) {
  std::string out;
  for (size_t i = 0; i < s.size();) {
    unsigned char c = s[i];
    uint32_t cp = c;
    int n = 1;
    if (c >= 0xF0 && i + 3 < s.size()) { cp = ((c & 0x07) << 18) | ((s[i + 1] & 0x3F) << 12) | ((s[i + 2] & 0x3F) << 6) | (s[i + 3] & 0x3F); n = 4; }
    else if (c >= 0xE0 && i + 2 < s.size()) { cp = ((c & 0x0F) << 12) | ((s[i + 1] & 0x3F) << 6) | (s[i + 2] & 0x3F); n = 3; }
    else if (c >= 0xC0 && i + 1 < s.size()) { cp = ((c & 0x1F) << 6) | (s[i + 1] & 0x3F); n = 2; }
    i += n;
    if (cp == '"') out += '\'';
    else if (cp == '\\') out += '/';
    else if (cp == '\n') out += "\\r";
    else if (cp < 0x20) continue;
    else if (cp < 0x100) out += static_cast<char>(cp);
    else if (cp == 0x2026) out += "...";
    else if (cp == 0x2013 || cp == 0x2014 || cp == 0x2212) out += '-';
    else if (cp == 0x2022 || cp == 0x25CF) out += '*';
    else if (cp == 0x201E || cp == 0x201C || cp == 0x201D) out += '\'';
    else if (cp == 0x2018 || cp == 0x2019 || cp == 0x201A) out += '\'';
    else if (cp == 0x2192) out += "->";
    else out += '?';
  }
  return out;
}

// Neuer Stand von der Integration; true = neuer Einzelton (P.ton) ist zu spielen
inline bool apply(const std::string &daten) {
  bool neu_ton = false;
  esphome::json::parse_json(daten, [&](JsonObject r) -> bool {
    Panel n;
    n.seite = r["seite"] | "unscharf";
    for (JsonPair kv : r["t"].as<JsonObject>()) n.t.emplace_back(kv.key().c_str(), kv.value().as<std::string>());
    for (JsonPair kv : r["j"].as<JsonObject>()) n.j.emplace_back(kv.key().c_str(), kv.value().as<int>());
    n.zahl = r["zahl"] | 0;
    n.ges = r["ges"] | 0;
    n.piep = r["piep"] | "";
    n.hell = r["hell"] | 80;
    n.ruhe = r["ruhe"] | 20;
    n.ruhe_s = r["ruhe_s"] | 60;
    n.toene = r["toene"] | true;
    n.klick = r["klick"] | true;
    n.laut = r["laut"] | 100;
    n.zahl_at = millis();
    JsonArray ton = r["ton"].as<JsonArray>();
    n.ton_n = ton.isNull() ? P.ton_n : (ton[0] | 0);
    n.ton = ton.isNull() ? "" : (ton[1] | "");
    neu_ton = P.ton_n >= 0 && n.ton_n != P.ton_n && !n.ton.empty();
    if (n.seite != P.seite || n.piep != P.piep) BERUEHRT = millis();  // neue Lage: hell
    P = n;
    REST = -1;
    return true;
  });
  return neu_ton;
}

inline bool ist_countdown() { return P.zahl > 0 && (P.seite == "countdown" || P.seite == "pin"); }

inline int rest() {
  int r = P.zahl - static_cast<int>((millis() - P.zahl_at) / 1000);
  return r < 0 ? 0 : r;
}

inline std::string zeit_text(int r) {
  if (P.seite == "pin") {
    char b[8];
    snprintf(b, sizeof(b), "%d:%02d", r / 60, r % 60);
    return b;
  }
  return std::to_string(r);
}

inline void draw_countdown(esphome::nextion::Nextion *d) {
  if (!ist_countdown() || GEZEIGT != P.seite) return;
  int r = rest();
  d->set_component_text("t_count", zeit_text(r).c_str());
  if (P.seite == "countdown" && P.ges > 0) d->set_component_value("j_count", r * 100 / P.ges);
}

inline void draw(esphome::nextion::Nextion *d) {
  if (!ZUGEORDNET) {
    if (GEZEIGT != "unscharf") d->goto_page("unscharf");
    GEZEIGT = "unscharf";
    d->set_component_text("t_hinweis", "");
    d->set_component_text("t_tor", "");
    d->set_component_text("t_zeile1", latin1("Noch nicht zugeordnet").c_str());
    d->set_component_text("t_zeile2", latin1("Haus Visualisierung → Einstellungen → Displays").c_str());
    return;
  }
  if (GEZEIGT != P.seite) {
    d->goto_page(P.seite.c_str());
    GEZEIGT = P.seite;
  }
  for (auto &kv : P.t) d->set_component_text(kv.first.c_str(), latin1(kv.second).c_str());
  for (auto &kv : P.j) d->set_component_value(kv.first.c_str(), kv.second < 0 ? 0 : kv.second > 100 ? 100 : kv.second);
  draw_countdown(d);
}

// Jede Sekunde: Countdown weiterzählen (true = neue Restzeit, neu zeichnen) und den Ton dieser Sekunde merken
inline std::string PIEP_JETZT;
inline bool tick() {
  PIEP_JETZT.clear();
  if (P.piep == "alarm") {
    if ((millis() / 1000) % 2) PIEP_JETZT = "alarm";
    return false;
  }
  if (!ist_countdown()) return false;
  int r = rest();
  if (r == REST) return false;
  REST = r;
  if (r > 0 && !P.piep.empty()) PIEP_JETZT = P.piep + (r <= 10 ? "_schnell" : "");
  return true;
}

inline const char *song(const std::string &art) {
  if (art == "klick") return "klick:d=32,o=7,b=250:c";
  if (art == "ok") return "ok:d=16,o=6,b=180:c,e,g";
  if (art == "fehler") return "fehler:d=8,o=5,b=180:c,p,c";
  if (art == "ausgang") return "aus:d=32,o=6,b=200:a";
  if (art == "ausgang_schnell") return "aus2:d=32,o=6,b=200:a,p,a";
  if (art == "eingang") return "ein:d=16,o=7,b=200:c";
  if (art == "eingang_schnell") return "ein2:d=16,o=7,b=200:c,p,c,p,c";
  if (art == "alarm") return "alarm:d=8,o=6,b=200:a,d7,a,d7";
  return "";
}

// Lautstärke → Tastverhältnis des Summers: Ein Piezo ist bei 50 % am lautesten (darüber wieder leiser), der Schalldruck
// folgt sin(π · Tastverhältnis). Das Quadrat gleicht das Gehör an, damit sich 50 % etwa halb so laut anhören.
inline float gain() {
  float v = (P.laut < 0 ? 0 : P.laut > 100 ? 100 : P.laut) / 100.0f;
  return std::asin(v * v) / static_cast<float>(M_PI);
}

// Helligkeit in %: Countdown, PIN, Alarm, offene Sensoren und kurz nach einer Berührung hell, sonst Ruhe
inline int brightness() {
  bool aktiv = !ZUGEORDNET || P.seite == "countdown" || P.seite == "pin" || P.seite == "alarm" || P.seite == "offen" ||
               millis() - BERUEHRT < static_cast<uint32_t>(P.ruhe_s) * 1000u;
  return aktiv ? P.hell : P.ruhe;
}

}  // namespace np
