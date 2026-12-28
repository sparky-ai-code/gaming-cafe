#pragma once
#include "audio.h"
#include "net.h"
#include "ui.h"
struct GLFWwindow;
struct Input { bool down[400]{}, hit[400]{}, mb[3]{}, mhit[3]{}; float dx = 0, dy = 0, wheel = 0; vec2 mouse; string text; void next() { std::fill(hit, hit + 400, false); std::fill(mhit, mhit + 3, false); dx = dy = wheel = 0; text.clear(); } };
struct Settings { int quality = 0; bool fullscreen = true, vsync = true, invert = false; float sens = 1, fov = 72, volume = .8f, autoScale = .61f, autoOut = .85f; string name = "Player"; int look = 0; };  // quality 0 auto, 1 low, 2 medium, 3 high
enum Panel { P_NONE, P_PAUSE, P_SETTINGS, P_STORAGE, P_COMPUTER, P_SHOP, P_PC, P_REPORT, P_LAN, P_FIREWALL, P_NEW, P_LOAD };
enum TargetKind { T_NONE, T_LITTER, T_QUEUE, T_HELP, T_DESK, T_BENCH, T_FURN, T_CRATE, T_SHOP, T_TRADER, T_COMPUTER, T_SIGN };
struct Target { TargetKind kind = T_NONE; uint32_t id = 0; int store = 0; string text, alt; };
struct SaveInfo { bool ok = false; string cafe, when; int level = 0, day = 0; double money = 0; };
struct Game {
  Renderer R; Scene S{R}; UI ui, os; Net net; World w; Settings cfg; Input in; GLFWwindow* win = nullptr; bool menu = true, quit = false, scripted = false; int W = 0, H = 0; Camera cam; Panel panel = P_NONE;
  bool init(string& err); void frame(float dt); void demo(int stage); Result act(const Cmd& c); void open(Panel p); void newGame(int slot, const string& cafe); bool load(int slot); bool save(); static string saveDir(); static string dirOverride; void saveCfg();
  vec3 pos{8.9f, 0, -3.6f}; float vy = 0, bob = 0, speed = 0; int tool = 0, slot = 0; uint32_t pcId = 0; float hourOverride = -1; bool hideHud = false, autoTest = false; float time = 0, fdt = 1 / 60.f; int targetKind() const { return tgt.kind; } uint32_t targetId() const { return tgt.id; }
 private:
  struct Note { string text; int kind; float t; }; vector<Note> notes; Target tgt; float uiS = 1, saveT = 0, panelT = 0, blur = 0, stepD = 0, sprayT = 0, cleanAcc = 0, camT = 0, fadeT = 1, lvlT = 0, autoT = 0, outS = .85f; int lastQ = -1; float typeT = 0, carT = 5, hygShow = 0; double moneyShow = 0; string lvlText; int placeItem = -1; uint32_t moveId = 0; float placeRot = 0, placeY = 1.6f; Camera camFrom; int osApp = 0, osCat = -1, shopStore = 0, shopCat = -1, storeCat = -1, pcSlot = 0, lanSel = -1; float pcSpin = 0, animT = 1; int animSlot = -1; string edit, priceText; bool priceFresh = false; int editId = 0; Panel after = P_NONE; bool fwOk = false, fwKnown = false, pendingHost = false; SaveInfo infos[3]; int newSlot = 0; string err; float errT = 0, extTime = 0; float exitHold = 0; int extraIcon = 0; float stepPitch = 1; vec3 osRect[2]; bool osReady = false; float osTick = 0; int confirmDel = -1;
  void note(const string& t, int k); void sounds(const Toast& t); void readInfos(); void loadCfg(); void walk(float dt); void findTarget(); void useTarget(float dt); void tools(float dt); void placing(); void hud(); void prompt(const string& key, const string& s, float x, float y, float al = .5f); void menuScreen(); void panels(); void pauseMenu(); void settings(); void storage(); void pcView(); void report(); void lan(); void firewall(); void newScreen(); void loadScreen(); void shopPanel(); void osDraw(); void setPrice(float p); void commitPrice(); bool panelBox(float w, float h, const string& title, float& x, float& y); void grid(UI& u, int store, int& cat, float x, float y, float w, float h, bool dark); void meter(float x, float y, const string& n, float v, const string& s, Col c); void textbox(int id, float x, float y, float w, string& s, size_t mx); void hostRoom(); void toMenu(); vec3 camPosFor(Panel p); void drawHands(float dt); void applyQuality(float dt); bool ray(vec3& o, vec3& d) const { o = cam.pos; d = cam.fwd(); return true; }
};
string specOf(const ItemDef& d); const char* catName(int c); string moneyStr(double v);
