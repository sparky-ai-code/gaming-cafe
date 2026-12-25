// LAN play without internet, addresses or passwords. The host announces its room; everyone on the same network sees it in the list.
#pragma once
#include "scene.h"
struct Room { string name, host; uint32_t ip = 0; uint16_t port = 0; int players = 1, max = 4, level = 1, day = 1; bool compatible = true; float age = 0; };
struct Net {
  enum Role { OFF, HOST, CLIENT } role = OFF; enum { MAXP = 4, PROTO = 3 }; string roomName, myName = "Player"; int myLook = 0; vector<Room> rooms; vector<Avatar> others; bool ready = false; string lost; uint32_t myId = 0;
  std::function<void(const Toast&)> onToast; std::function<void(const Result&)> onResult;
  static inline bool loopback = false; /* tests: stay on this PC, so Windows never asks about the firewall */ bool startHost(string& err); void scan(bool on); bool join(const Room& r, string& err); void stop(); void send(const Cmd& c); void toast(const Toast& t); void update(World& w, const Avatar& me, float dt); int players() const; ~Net();
 private:
  struct Impl; Impl* p = nullptr; Impl& I(); void snapshot(World& w);
};
bool firewallAllowed(); bool firewallRequest(); // the second one shows the Windows permission prompt
