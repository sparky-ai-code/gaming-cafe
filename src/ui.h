// Immediate-mode 2D: rounded boxes, SDF text and item icons. Used for the HUD and for the reception computer's own screen.
#pragma once
#include "render.h"
struct Col { float r = 1, g = 1, b = 1, a = 1; };
inline Col C(uint32_t h, float a = 1) { return {(h >> 16 & 255) / 255.f, (h >> 8 & 255) / 255.f, (h & 255) / 255.f, a}; }
enum Font { F_TEXT, F_BOLD, F_TITLE, F_PIXEL, F_SCRIPT, F_COUNT };
struct UI {
  float W = 1920, H = 1080; vec2 m; bool down = false, pressed = false, live = true; float wheel = 0; int hot = 0, active = 0; bool hovered = false; std::function<void(int)> sound;
  void init(Renderer& r); void begin(uint32_t fbo, int pw, int ph, float vw, float vh); void end();
  void rect(float x, float y, float w, float h, Col c, float rad = 0, float border = 0, float soft = 0); void ring(float x, float y, float r, float th, float frac, Col c); void icon(int i, float x, float y, float s, float a = 1); void image(uint32_t tex, float x, float y, float w, float h, bool flip, float rad = 0);
  float width(const string& s, float sz, int f = F_TEXT); float text(float x, float y, float sz, const string& s, Col c = {}, int f = F_TEXT, float align = 0, float shadow = 0); float wrap(float x, float y, float w, float sz, const string& s, Col c = {}, int f = F_TEXT); string fit(const string& s, float w, float sz, int f = F_TEXT);
  bool over(float x, float y, float w, float h); bool click(float x, float y, float w, float h); bool button(float x, float y, float w, float h, const string& s, Col bg = C(0x2f7df6), bool on = true, float sz = 0, Col fg = {}); bool slider(int id, float x, float y, float w, float& v, float lo, float hi, float step = 0); void bar(float x, float y, float w, float h, float f, Col c, Col bg = C(0x000000, .35f));
  void clip(float x, float y, float w, float h); void unclip(); float scroll(int id, float x, float y, float w, float h, float content);
 private:
  struct V { float p[2], uv[2]; Col c; float r[4], k[4]; }; vector<V> v; struct Gl { float u0, v0, u1, v1, ox, oy, w, h, adv; }; Gl gl[F_COUNT][96]; float asc[F_COUNT]{}; uint32_t atlas = 0, vao = 0, vbo = 0, img = 0, fbo = 0; int pw = 0, ph = 0; float cx0 = 0, cy0 = 0, cx1 = 0, cy1 = 0; bool clipped = false; std::unordered_map<int, float> scr; Renderer* R = nullptr; void quad(float x, float y, float w, float h, float u0, float v0, float u1, float v1, Col c, std::array<float, 4> r, std::array<float, 4> k); void flush();
};
