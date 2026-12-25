// Everything the shops sell and the level curve. Prices drive the pacing; check changes with: GamingCafe --econ 120
#include "sim.h"
static vec3 H(uint32_t c) { return hex(c); }
const vector<ItemDef> ITEMS = {
  // ---- cases: airflow, -, looks
  {"case_old", "Office Tower", C_CASE, "case_old", 35, 1, S_ONLINE, .8f, 0, 0, {1,1,1}, {1,1,1}, H(0x30ff60), false, 0, "Plain and beige. Holds a PC together."},
  {"case_mesh", "Breeze Mesh", C_CASE, "case_mesh", 85, 3, S_PIXEL, 1.15f, 0, 2, H(0x3090ff), {1,1,1}, H(0x3090ff), false, 0, "Great airflow keeps parts cool."},
  {"case_rgb", "Prism RGB", C_CASE, "case_rgb", 160, 7, S_TECH, 1.05f, 0, 5, H(0xc040ff), {1,1,1}, H(0xff40c0), true, 0, "Glowing light bars. Customers love it."},
  {"case_pro", "Aurora White", C_CASE, "case_pro", 290, 13, S_TECH, 1.25f, 0, 8, H(0xffffff), {1,1,1}, H(0x60e0ff), true, 0, "Showpiece glass case with top cooling."},
  // ---- motherboards: socket, ram gen
  {"mobo_1", "Basica A1 Board", C_MOBO, "mobo_1", 55, 1, S_ONLINE, 1, 1, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Socket A1, R1 memory."},
  {"mobo_2", "Forge A2 Board", C_MOBO, "mobo_2", 130, 3, S_PIXEL, 2, 2, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Socket A2, R2 memory."},
  {"mobo_3", "Titan A3 Board", C_MOBO, "mobo_3", 340, 12, S_TECH, 3, 3, 0, {1,1,1}, {1,1,1}, H(0xffb040), true, 0, "Socket A3, R3 memory. Gold armour."},
  // ---- processors: perf, watts, socket
  {"cpu_1", "Corvex Duo", C_CPU, "cpu", 45, 1, S_ONLINE, 14, 45, 1, H(0x8890a0), {1,1,1}, {1,1,1}, false, 0, "2 cores. Fine for homework and light games."},
  {"cpu_2", "Corvex Quad", C_CPU, "cpu", 95, 2, S_ONLINE, 26, 65, 1, H(0x4090e0), {1,1,1}, {1,1,1}, false, 0, "4 cores, best chip for socket A1."},
  {"cpu_3", "Corvex Six", C_CPU, "cpu", 210, 4, S_PIXEL, 44, 80, 2, H(0x40c070), {1,1,1}, {1,1,1}, false, 0, "6 cores. The gaming sweet spot."},
  {"cpu_4", "Corvex Eight X", C_CPU, "cpu", 390, 9, S_TECH, 70, 115, 2, H(0xf0a030), {1,1,1}, {1,1,1}, false, 0, "8 fast cores. Needs a tower cooler."},
  {"cpu_5", "Corvex Ultra 12", C_CPU, "cpu", 760, 16, S_TECH, 110, 165, 3, H(0xe04040), {1,1,1}, {1,1,1}, false, 0, "12 cores. Needs liquid cooling."},
  // ---- coolers: watts handled
  {"cooler_1", "Stock Fan", C_COOLER, "cooler_1", 15, 1, S_ONLINE, 70, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Cools up to 70 W."},
  {"cooler_2", "Glacier Tower", C_COOLER, "cooler_2", 70, 4, S_PIXEL, 130, 0, 0, H(0x3090ff), {1,1,1}, H(0x40a0ff), false, 0, "Cools up to 130 W, quietly."},
  {"cooler_3", "Glacier Liquid 280", C_COOLER, "cooler_3", 210, 12, S_TECH, 230, 0, 0, {1,1,1}, {1,1,1}, H(0xff40c0), true, 0, "Cools up to 230 W. Fills the top of the case."},
  // ---- memory: speed factor, gen, GB
  {"ram_1", "R1 Memory 8 GB", C_RAM, "ram_1", 32, 1, S_ONLINE, .88f, 1, 8, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "For R1 boards."},
  {"ram_2", "R2 Memory 16 GB", C_RAM, "ram_2", 80, 3, S_PIXEL, 1.f, 2, 16, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "For R2 boards."},
  {"ram_2x", "R2 Glow 32 GB", C_RAM, "ram_3", 165, 8, S_TECH, 1.08f, 2, 32, {1,1,1}, {1,1,1}, H(0xff40c0), true, 0, "For R2 boards. Lights up."},
  {"ram_3", "R3 Glow 32 GB", C_RAM, "ram_3", 280, 12, S_TECH, 1.15f, 3, 32, {1,1,1}, {1,1,1}, H(0x40ffd0), true, 0, "For R3 boards."},
  // ---- graphics: perf, watts
  {"gpu_1", "Pixelon 210", C_GPU, "gpu_1", 70, 1, S_ONLINE, 16, 50, 0, H(0x9098a8), {1,1,1}, {1,1,1}, false, 0, "Entry card for block games."},
  {"gpu_2", "Pixelon 450", C_GPU, "gpu_1", 150, 2, S_ONLINE, 28, 80, 0, H(0x40c070), {1,1,1}, {1,1,1}, false, 0, "Runs most popular games on low."},
  {"gpu_3", "Pixelon 760 Dual", C_GPU, "gpu_2", 310, 5, S_PIXEL, 48, 130, 0, H(0xf07030), {1,1,1}, {1,1,1}, false, 0, "Solid card with two fans."},
  {"gpu_4", "Vortek 900 Trio", C_GPU, "gpu_3", 620, 10, S_TECH, 80, 210, 0, H(0xb040ff), {1,1,1}, H(0xb040ff), true, 0, "Three fans. Smooth on high settings."},
  {"gpu_5", "Vortek Titan", C_GPU, "gpu_4", 1350, 17, S_TECH, 130, 320, 0, H(0x40e0ff), {1,1,1}, H(0x40e0ff), true, 0, "The biggest card money can buy."},
  // ---- storage: speed
  {"hdd", "Hard Drive 500 GB", C_STORAGE, "hdd", 28, 1, S_ONLINE, .85f, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Slow but cheap."},
  {"ssd", "Swift SSD 500 GB", C_STORAGE, "ssd", 65, 3, S_PIXEL, 1.f, 0, 0, H(0x30a0f0), {1,1,1}, {1,1,1}, false, 0, "Games load much faster."},
  {"nvme", "Swift NVMe 2 TB", C_STORAGE, "nvme", 170, 9, S_TECH, 1.08f, 0, 0, {1,1,1}, {1,1,1}, H(0x40a0ff), false, 0, "Loads before you can blink."},
  // ---- power supplies: watts
  {"psu_1", "Volta 250 W", C_PSU, "psu", 30, 1, S_ONLINE, 250, 0, 0, H(0x9a9a9a), H(0x7d7f84), {1,1,1}, false, 0, "Small supply for small PCs."},
  {"psu_2", "Volta 500 W", C_PSU, "psu", 75, 3, S_PIXEL, 500, 0, 0, H(0x30a050), H(0x1d1e22), {1,1,1}, false, 0, "Enough for a mid-range card."},
  {"psu_3", "Volta 750 W Gold", C_PSU, "psu", 150, 9, S_TECH, 750, 0, 0, H(0xe0a020), H(0x1d1e22), {1,1,1}, false, 0, "Efficient and strong."},
  {"psu_4", "Volta 1000 W Platinum", C_PSU, "psu", 260, 15, S_TECH, 1000, 0, 0, H(0xd8e4f0), H(0xe8e8ea), {1,1,1}, false, 0, "For the very biggest builds."},
  // ---- monitors: quality
  {"mon_1", "Chunky 15\"", C_MONITOR, "mon_1", 45, 1, S_ONLINE, .7f, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "60 Hz classic."},
  {"mon_2", "ViewBox 22\"", C_MONITOR, "mon_2", 110, 2, S_ONLINE, 1.f, 0, 0, {1,1,1}, {1,1,1}, H(0x40ff60), false, 0, "75 Hz, thin frame."},
  {"mon_3", "ViewBox 25\" 144", C_MONITOR, "mon_3", 240, 6, S_PIXEL, 1.25f, 0, 0, H(0xe03030), {1,1,1}, H(0xff3030), false, 0, "144 Hz. Very smooth."},
  {"mon_4", "Horizon 34\" Curve", C_MONITOR, "mon_4", 620, 14, S_TECH, 1.5f, 0, 0, {1,1,1}, {1,1,1}, H(0xa060ff), true, 0, "Wide and curved."},
  // ---- input and audio: comfort
  {"kb_1", "Clacky Keyboard", C_KEYBOARD, "kb_1", 12, 1, S_ONLINE, .7f}, {"kb_2", "Office Keyboard", C_KEYBOARD, "kb_2", 28, 2, S_ONLINE, 1.f}, {"kb_3", "Mecha RGB Keyboard", C_KEYBOARD, "kb_3", 95, 6, S_PIXEL, 1.4f, 0, 0, {1,1,1}, {1,1,1}, H(0xff40c0), true, 0, "Every key glows."},
  {"mouse_1", "Ball Mouse", C_MOUSE, "mouse_1", 8, 1, S_ONLINE, .7f}, {"mouse_2", "Raptor Mouse", C_MOUSE, "mouse_2", 45, 4, S_PIXEL, 1.3f, 0, 0, {1,1,1}, {1,1,1}, H(0xff40c0), true},
  {"headset", "Halo Headset", C_HEADSET, "headset", 60, 3, S_PIXEL, 1.f, 0, 0, H(0x3090ff), {1,1,1}, H(0x3090ff), true, 0, "Optional. Players hear every step."},
  // ---- chairs and desks: comfort
  {"chair_1", "Plastic Chair", C_CHAIR, "monobloc", 12, 1, S_ONLINE, .5f, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "It is a chair."}, {"chair_2", "Office Chair", C_CHAIR, "chair_office", 65, 2, S_HOME, .9f}, {"chair_3", "Racer Chair Yellow", C_CHAIR, "chair_gaming", 180, 5, S_HOME, 1.3f, 0, 0, H(0xf0b020)}, {"chair_3g", "Racer Chair Lime", C_CHAIR, "chair_gaming", 180, 5, S_HOME, 1.3f, 0, 0, H(0x80e020)}, {"chair_3r", "Racer Chair Red", C_CHAIR, "chair_gaming", 180, 5, S_HOME, 1.3f, 0, 0, H(0xd02828)}, {"chair_4", "Throne Pro", C_CHAIR, "chair_pro", 420, 13, S_HOME, 1.7f, 0, 0, H(0xe8e8ec), {1,1,1}, H(0x60e0ff), true, 0, "Glowing, padded, unbeatable."},
  {"desk_0", "School Desk", C_DESK, "school_desk", 25, 1, S_ONLINE, .4f, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Small, but it fits a PC."}, {"desk_1", "Simple Desk", C_DESK, "desk_1", 70, 2, S_HOME, .8f}, {"desk_2", "Frame Desk Orange", C_DESK, "desk_2", 190, 4, S_HOME, 1.2f, 0, 0, H(0xf07818)}, {"desk_2b", "Frame Desk Blue", C_DESK, "desk_2", 190, 4, S_HOME, 1.2f, 0, 0, H(0x2080f0)}, {"desk_3", "Z Desk Red", C_DESK, "desk_3", 270, 8, S_HOME, 1.4f, 0, 0, H(0xe02838), {1,1,1}, H(0xff3050)}, {"desk_4", "Aurora Desk", C_DESK, "desk_4", 520, 14, S_HOME, 1.7f, 0, 0, H(0x60d0ff), {1,1,1}, H(0x60e0ff), true},
  // ---- floor decor: style
  {"plant4", "Small Cactus", C_DECOR, "plant4", 12, 1, S_ONLINE, 1}, {"plant2", "Leafy Plant", C_DECOR, "plant2", 45, 2, S_HOME, 3}, {"plant1", "Tall Ficus", C_DECOR, "plant1", 90, 3, S_HOME, 5}, {"plant3", "Money Tree", C_DECOR, "plant3", 120, 6, S_HOME, 6},
  {"rug_1", "Persian Rug", C_DECOR, "rug", 110, 2, S_HOME, 5, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 1}, {"rug_0", "Swirl Rug", C_DECOR, "rug", 95, 5, S_HOME, 5, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0}, {"rug_2", "Neon Grid Rug", C_DECOR, "rug", 140, 9, S_HOME, 7, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 2},
  {"sofa", "Cozy Sofa", C_DECOR, "sofa2", 220, 5, S_HOME, 8}, {"armchair", "Arm Chair", C_DECOR, "armchair", 140, 4, S_HOME, 5}, {"lounge", "Lounge Chair", C_DECOR, "lounge", 190, 7, S_HOME, 7}, {"table", "Coffee Table", C_DECOR, "table_round", 80, 4, S_HOME, 3}, {"shelf", "Steel Shelf", C_DECOR, "shelf", 60, 2, S_HOME, 1}, {"boombox", "Boombox", C_DECOR, "boombox", 70, 6, S_HOME, 4}, {"duck", "Lucky Duck", C_DECOR, "duck", 9, 1, S_ONLINE, 1, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Quack."}, {"rack", "Server Rack", C_DECOR, "rack", 480, 11, S_TECH, 9, 0, 0, {1,1,1}, {1,1,1}, H(0x40a0ff), false},
  // ---- wall decor (b = light strength)
  {"post_0", "Poster: Turbo Trails", C_WALL, "poster", 14, 1, S_ONLINE, 2, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0}, {"post_1", "Poster: Star Cadets", C_WALL, "poster", 14, 1, S_ONLINE, 2, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 1}, {"post_2", "Poster: Street Goal", C_WALL, "poster", 14, 1, S_ONLINE, 2, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 2}, {"post_3", "Framed: Block Garden", C_WALL, "poster_frame", 30, 3, S_HOME, 3, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 3}, {"post_4", "Framed: House Rules", C_WALL, "poster_frame", 30, 1, S_ONLINE, 3, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 4}, {"post_5", "Framed: Pixel Paws", C_WALL, "poster_frame", 30, 3, S_HOME, 3, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 5},
  {"clock", "Wall Clock", C_WALL, "wall_clock", 22, 1, S_ONLINE, 1}, {"neon_cup", "Neon Coffee Cup", C_WALL, "neon_cup", 150, 6, S_HOME, 8, 1.f, 0, H(0xff40c8), H(0xfff0d8)}, {"neon_pad", "Neon Gamepad", C_WALL, "neon_pad", 170, 7, S_HOME, 9, 1.f, 0, H(0x9040ff), H(0x30f0ff)}, {"neon_bolt", "Neon Bolt", C_WALL, "neon_bolt", 130, 6, S_HOME, 7, .9f, 0, H(0xffd020)}, {"neon_moon", "Neon Moon and Star", C_WALL, "neon_moon", 160, 6, S_HOME, 8, 1.f, 0, H(0x50ff80), H(0xfff080)}, {"neon_heart", "Neon Extra Life", C_WALL, "neon_heart", 140, 8, S_HOME, 8, .9f, 0, H(0xff3050), H(0xffffff)}, {"hexlight", "Hex Light Panels", C_WALL, "hexlight", 210, 10, S_HOME, 10, 1.1f, 0, {1,1,1}, {1,1,1}, H(0x8050ff), true}, {"ledstrip", "LED Strip", C_WALL, "ledstrip", 60, 5, S_HOME, 4, .6f, 0, {1,1,1}, {1,1,1}, H(0xff40a0), true},
  // ---- ceiling lights (b = light strength)
  {"lamp_old", "Hanging Bulb", C_CEILING, "lamp_old", 18, 1, S_ONLINE, 0, 1.f, 0, H(0xffd9a0)}, {"lamp_panel", "Office Panel Light", C_CEILING, "lamp_panel", 65, 3, S_HOME, 2, 1.7f, 0, H(0xf4f6ff)}, {"lamp_ring", "Halo Ring Light", C_CEILING, "lamp_ring", 190, 9, S_HOME, 7, 1.9f, 0, H(0xffe8d0)}, {"lamp_purple", "Violet Panel Light", C_CEILING, "lamp_panel", 95, 7, S_HOME, 5, 1.3f, 0, H(0x9050ff)}, {"lamp_teal", "Teal Panel Light", C_CEILING, "lamp_panel", 95, 7, S_HOME, 5, 1.3f, 0, H(0x30e0d0)},
  // ---- service machines: style, kind (1 drinks, 2 food, 3 arcade, 4 coffee)
  {"snack_rack", "Snack Rack", C_SERVICE, "snack_rack", 120, 2, S_ONLINE, 1, 2, 0, H(0xf0a020), {1,1,1}, {1,1,1}, false, 0, "Sells chips you stock."}, {"fridge", "Drinks Fridge", C_SERVICE, "fridge", 340, 4, S_HOME, 2, 1, 0, H(0xd02020), {1,1,1}, {1,1,1}, false, 0, "Sells cold drinks you stock."}, {"coffee", "Coffee Machine", C_SERVICE, "vending_coffee", 520, 8, S_HOME, 3, 4, 0, H(0xc08040), {1,1,1}, {1,1,1}, false, 0, "Waiting customers stay patient."}, {"arcade", "Retro Racer Cabinet", C_SERVICE, "arcade", 1400, 10, S_TECH, 8, 3, 0, H(0xd02040), {1,1,1}, H(0xff40c0), true, 0, "Earns a little on its own."},
  // ---- supplies: kind (1 drinks, 2 food, 3 repair kit), amount
  {"sup_drinks", "Crate of Juice (12)", C_SUPPLY, "soda", 14, 4, S_GROCERY, 1, 12, 0, H(0xf08020)}, {"sup_food", "Box of Chips (12)", C_SUPPLY, "chips", 12, 2, S_GROCERY, 2, 12, 0, H(0xe04030)}, {"sup_fix", "Repair Kit", C_SUPPLY, "tool_chest", 30, 1, S_ONLINE, 3, 1, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Fixes one broken part."},
  {"bench", "Workbench", C_BENCH, "tool_cart", 150, 4, S_ONLINE, 0, 0, 0, {1,1,1}, {1,1,1}, {1,1,1}, false, 0, "Build PCs here for custom orders."},
};
int itemId(const char* k) { static std::unordered_map<string, int> m; if (m.empty()) for (size_t i = 0; i < ITEMS.size(); i++) m[ITEMS[i].key] = (int)i; auto i = m.find(k); return i == m.end() ? -1 : i->second; }
const vector<GameDef> GAMES = {{"Block Garden", 9, 1.2f, false, 1, 2}, {"Craftlands", 13, 1.5f, true, 1, 5}, {"Street Goal", 18, 1.4f, true, 1, 4}, {"Turbo Trails", 26, 1.3f, true, 2, 1}, {"Star Cadets", 36, 1.2f, true, 4, 3}, {"Neon Rider", 48, 1.f, false, 7, 6}, {"Turbo Trails 2", 66, 1.1f, true, 10, 1}, {"Star Cadets Online", 88, 1.f, true, 14, 3}, {"Craftlands Ultra", 110, .9f, true, 18, 5}};
const vector<NetPlan> PLANS = {{"Cafe Basic", 10, 4, 1}, {"Cafe Plus", 25, 10, 3}, {"Cafe Turbo", 60, 24, 7}, {"Fiber 200", 200, 60, 11}, {"Fiber 1000", 1000, 140, 18}};
const vector<Upgrade> UPGRADES = {{"East Room", "Open the empty room next door. More space for desks.", 2600, 6}, {"Back Hall", "Knock through to the big back hall.", 8500, 14}, {"Power Washer", "Clean stains three times faster.", 180, 2}, {"Bigger Street Sign", "More people notice the cafe.", 450, 3}, {"Neon Street Sign", "Glows at night. Many more visitors.", 1500, 8}, {"Air Conditioning", "A cool, fresh room keeps players happier.", 1900, 9}, {"Smart Power Meter", "Cuts the electricity bill by 30%.", 900, 7}, {"Loyalty Cards", "Happy customers come back more often.", 2400, 11}};
const vector<StaffDef> STAFF = {{"Cleaner", "Picks up trash and mops all day.", 42, 6}, {"Cashier", "Greets customers and gives them a PC.", 55, 8}, {"Technician", "Fixes and dusts PCs on their own.", 85, 12}};
const vector<ThemeDef> WALLS = {{"Old Green", 0, 1, "paint", hex(0x4f9a58), hex(0xd8d2be), 0, true}, {"Fresh Blue", 260, 4, "paint", hex(0x3a78b8), hex(0xe8ecec), 6, true}, {"Warm Clay", 260, 4, "paint", hex(0xb8603c), hex(0xefe2cc), 6, true}, {"White Brick", 700, 7, "t_brick_white", hex(0xe8e4de), hex(0xe8e4de), 12, false}, {"Dark Brick", 800, 8, "t_brick_wall_10", {1, 1, 1}, {1, 1, 1}, 13, false}, {"Night Confetti", 1300, 10, "confetti", {1, 1, 1}, {1, 1, 1}, 18, false}, {"Midnight Paint", 900, 9, "paint", hex(0x2a2440), hex(0x3a3458), 14, true}};
const vector<ThemeDef> FLOORS = {{"Old Terrazzo", 0, 1, "terrazzo", {1, 1, 1}, {1, 1, 1}, 0, false}, {"Checker Tile", 420, 4, "t_floor_tiles_06", {1, 1, 1}, {1, 1, 1}, 6, false}, {"Oak Parquet", 900, 7, "t_herringbone_parquet", {1, 1, 1}, {1, 1, 1}, 11, false}, {"Dark Stone", 1200, 9, "t_large_floor_tiles_02", {1, 1, 1}, {1, 1, 1}, 13, false}, {"Marble", 2600, 13, "t_marble_01", {1, 1, 1}, {1, 1, 1}, 18, false}};
const vector<Unlock> UNLOCKS = {{2, "Fresh Mart and Home & Glow open across the street. The parts trader visits."}, {3, "Pixel Parts opens: socket A2 parts"}, {4, "Custom PC orders, drinks fridge, new paint"}, {5, "Racer chairs, dual-fan graphics cards"}, {6, "East Room, cleaner, neon lights"}, {7, "TechTown opens: premium parts, RGB cases"}, {8, "Cashier, neon street sign, coffee machine"}, {9, "8-core chips, air conditioning"}, {10, "Three-fan graphics cards, arcade cabinet"}, {11, "Fiber internet, loyalty cards"}, {12, "Technician, socket A3 boards, liquid cooling"}, {13, "Aurora case, marble floor"}, {14, "Back Hall, curved monitors"}, {15, "1000 W power supplies"}, {16, "12-core Ultra chips"}, {17, "Vortek Titan graphics"}, {18, "Gigabit fiber, Craftlands Ultra"}, {20, "Neighbourhood champion bonus"}, {25, "City champion bonus"}, {30, "Legendary cafe"}};
int xpFor(int l) { return int(90 * std::pow(float(l), 1.82f)); }
const char* storeName(int s) { static const char* n[] = {"QuickCart", "Fresh Mart", "Home & Glow", "Pixel Parts", "TechTown", "Sami's Used Parts"}; return n[s]; }
int storeLevel(int s) { static const int l[] = {1, 2, 2, 3, 7, 2}; return l[s]; }
