// Cafe simulation. No rendering or OS calls: the host runs it, saves it, and streams it to LAN clients.
#pragma once
#include "base.h"
enum Cat : uint8_t { C_CASE, C_MOBO, C_CPU, C_COOLER, C_RAM, C_GPU, C_STORAGE, C_PSU, C_MONITOR, C_KEYBOARD, C_MOUSE, C_HEADSET, C_CHAIR, C_DESK, C_DECOR, C_WALL, C_CEILING, C_SERVICE, C_SUPPLY, C_BENCH, C_COUNT };
constexpr float WALK = 1.45f;                       // everyone's pace; scales the speed stored per customer, so people in old saves speed up too
constexpr float PRICE_MIN = .5f, PRICE_MAX = 100, ETA_MAX = 4.5f;  // price per hour; delivery time in game minutes (.8 per real second)
constexpr int PCSLOTS = 8, STSLOTS = 13;  // slots 0..7 are PC parts, 8..12 monitor/keyboard/mouse/headset/chair (same order as Cat)
enum Store : uint8_t { S_ONLINE, S_GROCERY, S_HOME, S_PIXEL, S_TECH, S_TRADER, S_COUNT };
struct ItemDef { const char* key; const char* name; Cat cat; const char* model; int price; int level; Store store; float a = 0, b = 0, c = 0; vec3 tint{1, 1, 1}, tint2{1, 1, 1}, led{1, 1, 1}; bool rainbow = false; int variant = 0; const char* info = ""; };
// meaning of a/b/c: CASE airflow,-,looks | MOBO socket,ramGen,- | CPU perf,watts,socket | COOLER tdp,-,- | RAM speed,gen,GB | GPU perf,watts,- | STORAGE speed,-,- | PSU watts,-,- | MONITOR quality | KEYBOARD/MOUSE/HEADSET/CHAIR comfort | DESK comfort | DECOR/WALL/CEILING style,(light) | SERVICE style,kind | SUPPLY kind,amount
extern const vector<ItemDef> ITEMS; int itemId(const char* key);
struct GameDef { const char* name; float need; float popular; bool online; int level; int channel; }; extern const vector<GameDef> GAMES;
struct NetPlan { const char* name; int mbps; int perDay; int level; }; extern const vector<NetPlan> PLANS;
struct Upgrade { const char* name; const char* info; int price; int level; }; extern const vector<Upgrade> UPGRADES;   // 0 expansion A, 1 expansion B, 2 cleaning tools, 3 bigger sign, 4 neon sign, 5 air conditioning, 6 battery backup, 7 loyalty cards
struct StaffDef { const char* name; const char* info; int wage; int level; }; extern const vector<StaffDef> STAFF;     // 0 cleaner, 1 cashier, 2 technician
struct ThemeDef { const char* name; int price; int level; const char* mat; vec3 lower, upper; float style; bool split; }; extern const vector<ThemeDef> WALLS, FLOORS;
struct Unlock { int level; const char* text; }; extern const vector<Unlock> UNLOCKS; constexpr int MAXLEVEL = 30;
int xpFor(int level); const char* storeName(int s); int storeLevel(int s);

struct Part { int16_t item = -1; float hp = 100; template <class A> void io(A& a) { a(item); a(hp); } explicit operator bool() const { return item >= 0; } };
struct PC { std::array<Part, PCSLOTS> p; float dust = 0; float os = 0; int8_t fault = -1; bool online = true; template <class A> void io(A& a) { for (auto& x : p) x.io(a); a(dust); a(os); a(fault); a(online); } };
struct PCReport { bool complete = false, boots = false; float cpu = 0, gpu = 0, score = 0, watts = 0, tempC = 0; string problem; int missing = -1; };
PCReport evaluate(const PC& pc);
struct Furn { uint32_t id = 0; int16_t item = 0; float x = 0, y = 0, z = 0, rot = 0; PC pc; std::array<Part, 5> st; uint32_t user = 0; float minutes = 0, earned = 0; template <class A> void io(A& a) { a(id); a(item); a(x); a(y); a(z); a(rot); pc.io(a); for (auto& s : st) s.io(a); a(user); a(minutes); a(earned); } Part& slot(int s) { return s < PCSLOTS ? pc.p[s] : st[s - PCSLOTS]; } const Part& slot(int s) const { return s < PCSLOTS ? pc.p[s] : st[s - PCSLOTS]; } };
struct Stack { int16_t item; int16_t n; float hp; template <class A> void io(A& a) { a(item); a(n); a(hp); } };
struct Litter { uint32_t id; uint8_t kind; float x, z, rot, amt; template <class A> void io(A& a) { a(id); a(kind); a(x); a(z); a(rot); a(amt); } };  // 0-3 stains, 4+ trash
enum CustState : uint8_t { CS_ARRIVE, CS_QUEUE, CS_TOSEAT, CS_PLAY, CS_HELP, CS_LEAVE, CS_SNACK };
struct Cust { uint32_t id = 0; uint8_t look = 0; CustState st = CS_ARRIVE; float x = 0, z = 0, dir = 0, spd = 0; uint32_t desk = 0; uint8_t game = 0, queue = 0; float left = 0, total = 0, patience = 0, sat = 0, satN = 0, paid = 0, nextEvent = 0; uint8_t issue = 0; bool snackDone = false; vector<vec2> path; uint8_t mood = 2;
  template <class A> void io(A& a) { a(id); a(look); a(st); a(x); a(z); a(dir); a(spd); a(desk); a(game); a(queue); a(left); a(total); a(patience); a(sat); a(satN); a(paid); a(nextEvent); a(issue); a(snackDone); a(mood); } };
struct Crate { uint32_t id; float eta; float x, z; vector<Stack> items; template <class A> void io(A& a) { a(id); a(eta); a(x); a(z); a.vec(items); } };
struct Review { uint8_t stars, look; int16_t day; string text; template <class A> void io(A& a) { a(stars); a(look); a(day); a(text); } };
struct Order { uint32_t id; string who, wish; float score; int pay, xp, due; uint8_t look; bool accepted; template <class A> void io(A& a) { a(id); a(who); a(wish); a(score); a(pay); a(xp); a(due); a(look); a(accepted); } };
struct Quest { int16_t def = -1; float prog = 0, goal = 1; int money = 0, xp = 0; string title, text; uint8_t kind = 0; template <class A> void io(A& a) { a(def); a(prog); a(goal); a(money); a(xp); a(title); a(text); a(kind); } };
struct DayStats { int served = 0, lost = 0, helped = 0, cleaned = 0; float rental = 0, snacks = 0, orders = 0, quests = 0, sold = 0, rent = 0, power = 0, internet = 0, wages = 0, bought = 0; float sat = 0; template <class A> void io(A& a) { a(served); a(lost); a(helped); a(cleaned); a(rental); a(snacks); a(orders); a(quests); a(sold); a(rent); a(power); a(internet); a(wages); a(bought); a(sat); } float net() const { return rental + snacks + orders + quests + sold - rent - power - internet - wages - bought; } };
struct Toast { string text; uint8_t kind; };  // 0 info, 1 money, 2 xp, 3 warning, 4 level up

enum CmdType : uint8_t { K_BUY, K_SELL, K_PLACE, K_MOVE, K_REMOVE, K_INSTALL, K_UNINSTALL, K_OS, K_CLEAN, K_SEAT, K_HELP, K_PRICE, K_OPEN, K_PLAN, K_UPGRADE, K_THEME, K_HIRE, K_UNPACK, K_DUST, K_REPAIR, K_ACCEPT, K_DELIVER, K_ENDDAY, K_ONLINE, K_QUICKBUILD };
struct Cmd { CmdType type; int32_t a = 0, b = 0, c = 0; float x = 0, y = 0, z = 0, w = 0; template <class A> void io(A& s) { s(type); s(a); s(b); s(c); s(x); s(y); s(z); s(w); } };
struct Result { bool ok = false; string msg; };

namespace layout { constexpr float H = 3.1f, GROUND = -.75f; bool inside(float x, float z, int up, float m = 0); bool walkable(float x, float z); constexpr vec2 DOOR{8.9f, -2.5f}; constexpr vec2 COUNTER{3.3f, -1.75f}; int roomOf(float x, float z); }
vec2 footprint(int item); // width, depth

struct World {
  // persistent
  uint32_t seed = 1, nextId = 1; double money = 0; int xp = 0, level = 1, day = 1; float minute = 480; bool open = false; float price = 2; int plan = 0, upgrades = 0, staff = 0, wall = 0, floor = 0, wallsOwned = 1, floorsOwned = 1; float stars = 3; int served = 0, built = 0; int questStep = 0; float drinks = 0, food = 0; int unpaid = 0; string cafeName = "Gaming Cafe";
  vector<Furn> furn; vector<Stack> inv; vector<Litter> litter; vector<Cust> cust; vector<Crate> crates; vector<Review> reviews; vector<Order> orders; vector<Quest> quests; vector<DayStats> history; DayStats today; vector<Stack> trader; bool dayOver = false; uint32_t rev = 1;
  template <class A> void io(A& a) { a(seed); a(nextId); a(money); a(xp); a(level); a(day); a(minute); a(open); a(price); a(plan); a(upgrades); a(staff); a(wall); a(floor); a(wallsOwned); a(floorsOwned); a(stars); a(served); a(built); a(questStep); a(drinks); a(food); a(unpaid); a(cafeName); a.vec(furn); a.vec(inv); a.vec(litter); a.vec(cust); a.vec(crates); a.vec(reviews); a.vec(orders); a.vec(quests); a.vec(history); today.io(a); a.vec(trader); a(dayOver); a(rev); }
  // transient
  vector<Toast> toasts; Rng rng{1}; float arriveAcc = 0, staffAcc = 0; vector<uint8_t> grid; bool gridDirty = true;
  void newGame(uint32_t s); void tick(float dt); Result apply(const Cmd& c); void afterLoad();
  float hygiene() const; float style() const; float stationQuality(const Furn& f) const; int stations() const; float fairPrice(const Furn& f) const; float netFactor() const; bool usable(const Furn& f) const; Furn* find(uint32_t id); const Furn* find(uint32_t id) const { return const_cast<World*>(this)->find(id); } Cust* findCust(uint32_t id); int count(int item) const; int buyPrice(int item, int store, float hp = 100) const; int sellPrice(int item, float hp) const; Result canPlace(int item, float x, float z, float rot, uint32_t ignore) const; float powerWatts() const; vec2 seatPos(const Furn& f) const;
 private:
  bool tooExpensive() const; void toast(const string& t, int k); void addXp(int n); void earn(float v, float DayStats::*f); void addInv(int item, int n, float hp); bool takeInv(int item, float* hp); void rebuildGrid(); vector<vec2> route(vec2 a, vec2 b); void go(Cust& c, vec2 to); void leave(Cust& c, bool happy); void spawnCust(); void spawnLitter(float x, float z, bool stain); void endDay(); void newDay(); void nextQuest(); void quest(int kind, float n); void rollTrader(); void rollOrders(); bool seat(Cust& c); void fixIssue(Furn& f, Cust* c, bool staffed); void review(const Cust& c, float s);
};
// ---- binary archive used by both the save file and the network
struct Writer { string b; template <class T> void operator()(T& v) { if constexpr (std::is_same_v<T, string>) { uint32_t n = (uint32_t)v.size(); (*this)(n); b.append(v); } else { static_assert(std::is_trivially_copyable_v<T>); b.append((const char*)&v, sizeof v); } } template <class T> void vec(vector<T>& v) { uint32_t n = (uint32_t)v.size(); (*this)(n); for (auto& x : v) x.io(*this); } };
struct Reader { const char* p; const char* e; bool bad = false; template <class T> void operator()(T& v) { if constexpr (std::is_same_v<T, string>) { uint32_t n = 0; (*this)(n); if (bad || size_t(e - p) < n) { bad = true; return; } v.assign(p, n); p += n; } else { if (size_t(e - p) < sizeof v) { bad = true; return; } memcpy(&v, p, sizeof v); p += sizeof v; } } template <class T> void vec(vector<T>& v) { uint32_t n = 0; (*this)(n); if (bad || n > 200000 || size_t(e - p) < n) { bad = true; v.clear(); return; } v.clear(); v.reserve(n); for (uint32_t i = 0; i < n && !bad; i++) { v.emplace_back(); v.back().io(*this); } } };
bool worldValid(const World& w);
void econReport(int days, uint32_t seed);
