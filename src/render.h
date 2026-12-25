// Deferred renderer: GPU-driven instancing, box-traced GI, SSR, volumetrics, temporal upscaling.
#pragma once
#include "base.h"
#include "pack.h"
struct Camera { vec3 pos; float yaw = 0, pitch = 0, fov = 1.15f; vec3 fwd() const { return {std::sin(yaw) * std::cos(pitch), std::sin(pitch), -std::cos(yaw) * std::cos(pitch)}; } };
struct Look { vec3 tintA{1, 1, 1}, tintB{1, 1, 1}, led{1, 1, 1}; float rainbow = 0, screen = -1, glow = 1, detail = 0, wind = 0; };
struct LightDef { vec3 pos; float radius = 5; vec3 color; vec3 dir{0, -1, 0}; float cosCut = -2; int zone = 0; bool shadow = false; };  // zone 0 any, 1 interior only, 2 exterior only
struct BoxDef { vec3 lo, hi, albedo, emit; };
struct Zone { vec3 lo, hi, amb; float fade = .5f; bool scaleSky = false; };
struct Particle { vec3 p; float size; vec3 col; float alpha; float kind, rot, stretch; };  // kind 0 droplet, 1 puff, 2 glow
struct Env { float hour = 12; vec3 sunDir, sunCol, skyUp, skyHor, skyGnd, fogTint; float night = 0, fog = .008f; };
Env envAt(float hour, int daySeed);
struct SubRange { uint32_t mat, first, count; };
struct MeshBuild { vector<PackVertex> v; vector<uint32_t> i; vector<SubRange> subs; vector<vector<uint32_t>> tmp; int cur = -1;
  void mat(const string& name); void quad(vec3 a, vec3 b, vec3 c, vec3 d, float uvs = 1, bool world = true); void box(vec3 lo, vec3 hi, float uvs = 1, int skipMask = 0); };
struct SkinModel { vector<int> parent; vector<vec3> t; vector<quat> q; vector<mat4> inv; };
struct AnimClip { string name; int frames = 0; float fps = 15; vector<quat> rot; vector<vec4> root; };
struct GfxStats { float gpuMs = 0, cpuMs = 0; int draws = 0; int tris = 0; std::array<float, 12> pass{}; };
struct Renderer {
  static constexpr const char* passNames[12] = {"skin+sky", "shadows", "gbuffer", "gi", "ao", "ssr", "light", "forward", "volumetric", "taa", "post", "ui"};
  bool init(string& err); void resize(int w, int h);
  int model(const string& name) const; const PackModel& info(int m) const { return models[m]; } int modelCount() const { return (int)models.size(); }
  int material(const string& name) const;
  int buildModel(const string& name, const MeshBuild& b);        // creates or replaces a runtime mesh
  void clearStatic(); void addStatic(int model, const mat4& m, const Look& l = {}, float maxDist = 1e9f);
  void begin(); void draw(int model, const mat4& m, const Look& l = {}, float maxDist = 1e9f); void light(const LightDef& l) { lights.push_back(l); } void particle(const Particle& p) { if (parts.size() < 2048) parts.push_back(p); }
  void drawSkinned(int model, const mat4& m, const vector<mat4>& bones);
  void render(const Camera& cam, const Env& env, float time, float dt);
  void setBoxes(const vector<BoxDef>& b) { boxes = b; } vector<Zone> zones; vec3 giLo, giHi; void resetGI() { giReset = 40; }
  void present(int w, int h, float blur, float fade); void renderIcons(const vector<std::pair<int, Look>>& items); bool shot(const string& path, int w, int h); uint32_t uiProgram() { return prog("ui"); } void endFrame();  // after the UI: closes the frame for timing and buffer reuse
  uint32_t iconTex = 0, osTex = 0, osFbo = 0; static constexpr int osW = 1024, osH = 768, iconCell = 128, iconCols = 16;
  float scale = .667f; bool ssr = true, vol = true, ao = true, grass = true; int shadowRes = 1536; GfxStats stats; bool cut = true, tcut = true; float exposure = 0;
  std::unordered_map<string, SkinModel> skels; std::unordered_map<string, AnimClip> clips; mat4 lastVP;
 private:
  struct Inst { float r[12]; vec4 ta, tb, led, misc; };
  struct Item { int model; float rad; vec3 c; float maxDist; };
  struct Batch { int op0, opN, mk0, mkN, gl0, glN, dc0, dcN; };
  struct GMat { float col[4], pbr[4]; int tex[4]; };
  vector<PackModel> models; std::unordered_map<string, int> byName, matByName; vector<PackMaterial> mats;
  vector<Inst> sInst, dInst; vector<Item> sItem, dItem; vector<LightDef> lights; vector<BoxDef> boxes; vector<Particle> parts; bool staticDirty = true; int giReset = 40;
  struct SkinJob { int src, dst, n, bone, sk; }; vector<SkinJob> skinJobs; vector<float> boneData; int skinTop = 0, vStatic = 0, vCap = 0, iCap = 0, iTop = 0, vTop = 0, skCount = 0; vector<int> skOff;
  uint32_t vao = 0, vbo = 0, ibo = 0, skb = 0, ubo = 0, matB = 0, lightB = 0, clusB = 0, boxB = 0, partB = 0, expB = 0, boneB = 0, instB[3]{}, idB[3]{}, indB[3]{}; Inst* instP[3]{}; uint32_t* idP[3]{}; uint32_t* indP[3]{}; int ring = 0, idTop = 0, indTop = 0; void* fences[3]{};
  uint32_t texArr[8]{}, sunTex = 0, sunFbo = 0, spotTex = 0, spotFbo = 0, sh3[3]{}, skyTex = 0, skyFbo = 0, scrTex = 0, scrFbo = 0, dummyVao = 0;
  uint32_t gA = 0, gN = 0, gM = 0, hdr = 0, depth = 0, gFbo = 0, hdrFbo = 0, aoT[2]{}, aoF[2]{}, refT = 0, refF = 0, volT = 0, volF = 0, his[2]{}, hisF[2]{}, blT[7]{}, blF[7]{}, qTime[3][13]{};
  int W = 0, H = 0, iw = 0, ih = 0, frame = 0, hist = 0, skyRow = 0; mat4 casc[3]; float cascR[4]{}; mat4 prevVP; vec3 cascC[3]; struct SpotSlot { vec3 pos; bool ok = false; mat4 vp; int age = 0; } spots[8]; Env lastEnv; float lastSkyHour = -99; vec3 giDimsF;
  std::map<string, uint32_t> progs; uint32_t prog(const string& name); uint32_t compile(const string& vs, const string& fs, const string& def); void targets(); Batch cull(const mat4& vp, vec3 eye, float lodK, bool shadow, float minPx, bool foliage = true); void exec(const Batch& b, int kind); void full(uint32_t p); void mark(int i);
};
