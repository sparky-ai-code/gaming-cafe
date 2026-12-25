// Turns a World into things to draw: cafe shell, street, shops, furniture, people. Also owns the collision boxes the player walks against.
#pragma once
#include "render.h"
#include "sim.h"
struct Solid { float x0, z0, x1, z1, y0 = -9, y1 = 9; };
struct Avatar { uint32_t id = 0; vec3 pos; float yaw = 0; int look = 0; float speed = 0; string name; };
struct Ghost { int item = -1; vec3 pos; float rot = 0; bool ok = true; };
struct Pose { std::array<quat, 52> q; vec3 root; };
struct Scene {
  Renderer& R; explicit Scene(Renderer& r) : R(r) {}
  void init();
  void sync(const World& w);                        // rebuilds static geometry when the shell or furniture layout changed
  void draw(const World& w, const Camera& cam, const Env& env, float time, float dt);
  void drawFurn(const World& w, const Furn& f, const mat4& base, bool ghost = false, bool openCase = false);
  void drawCase(const PC& pc, const mat4& at, bool side, float lit, int animSlot = -1, float animOff = 0);
  static mat4 caseAt(const Furn& f); static float deskTop(int item); static Look lookOf(const ItemDef& d);
  float ground(float x, float z) const; vector<Solid> solids; vector<Avatar> avatars; Ghost ghost; uint32_t hideFurn = 0, hideCase = 0; float doorOpen = 0; bool fastProps = false;
  struct Car { float x, speed; int kind; vec3 col; int lane; }; vector<Car> cars;
 private:
  struct Actor { string clip; float phase = 0, blend = 1; Pose from; Pose cur; vec3 last; bool seen = false, init = false; }; std::unordered_map<uint32_t, Actor> actors;
  void person(uint32_t key, const string& model, bool female, vec3 pos, float yaw, const string& clip, float dt, float speed);
  void street(); void shell(const World& w); void text(const string& name, const string& s, const string& font, float h, const string& mat);
  string shellKey; uint32_t furnKey = 0; vector<Solid> fixedSolids, shellSolids; vector<BoxDef> shellBoxes;
};
extern const char* const CUST_MODELS[14]; bool custFemale(int look);
