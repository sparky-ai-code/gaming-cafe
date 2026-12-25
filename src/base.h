// Math and small utilities. Column-major matrices, right-handed, Y up, metres.
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <unordered_map>
#include <vector>
using std::string; using std::vector;
constexpr float PI = 3.14159265f;
struct vec2 { float x = 0, y = 0; };
inline vec2 operator+(vec2 a, vec2 b) { return {a.x + b.x, a.y + b.y}; } inline vec2 operator-(vec2 a, vec2 b) { return {a.x - b.x, a.y - b.y}; } inline vec2 operator*(vec2 a, float s) { return {a.x * s, a.y * s}; }
inline float len(vec2 a) { return std::sqrt(a.x * a.x + a.y * a.y); }
struct vec3 { float x = 0, y = 0, z = 0; };
inline vec3 operator+(vec3 a, vec3 b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; } inline vec3 operator-(vec3 a, vec3 b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; } inline vec3 operator*(vec3 a, float s) { return {a.x * s, a.y * s, a.z * s}; } inline vec3 operator*(vec3 a, vec3 b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; } inline vec3 operator-(vec3 a) { return {-a.x, -a.y, -a.z}; } inline vec3& operator+=(vec3& a, vec3 b) { return a = a + b; }
inline float dot(vec3 a, vec3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; } inline vec3 cross(vec3 a, vec3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; } inline float len(vec3 a) { return std::sqrt(dot(a, a)); } inline vec3 norm(vec3 a) { float l = len(a); return l > 1e-9f ? a * (1 / l) : a; }
struct vec4 { float x = 0, y = 0, z = 0, w = 0; };
inline float lerp(float a, float b, float t) { return a + (b - a) * t; } inline vec3 lerp(vec3 a, vec3 b, float t) { return a + (b - a) * t; } inline float clampf(float v, float a, float b) { return v < a ? a : v > b ? b : v; } inline float sstep(float a, float b, float x) { x = clampf((x - a) / (b - a), 0, 1); return x * x * (3 - 2 * x); }
inline float angDiff(float a, float b) { float d = std::fmod(b - a + PI, 2 * PI); if (d < 0) d += 2 * PI; return d - PI; }
struct quat { float x = 0, y = 0, z = 0, w = 1; };
inline quat nlerp(quat a, quat b, float t) { float d = a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w, s = d < 0 ? -1.f : 1.f; quat q{lerp(a.x, b.x * s, t), lerp(a.y, b.y * s, t), lerp(a.z, b.z * s, t), lerp(a.w, b.w * s, t)}; float l = 1 / std::sqrt(q.x * q.x + q.y * q.y + q.z * q.z + q.w * q.w); return {q.x * l, q.y * l, q.z * l, q.w * l}; }
inline quat axisAngle(vec3 a, float r) { float s = std::sin(r / 2); return {a.x * s, a.y * s, a.z * s, std::cos(r / 2)}; }
inline quat operator*(quat a, quat b) { return {a.w * b.x + a.x * b.w + a.y * b.z - a.z * b.y, a.w * b.y - a.x * b.z + a.y * b.w + a.z * b.x, a.w * b.z + a.x * b.y - a.y * b.x + a.z * b.w, a.w * b.w - a.x * b.x - a.y * b.y - a.z * b.z}; }
struct mat4 { float m[16] = {1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1}; float& operator()(int r, int c) { return m[c * 4 + r]; } float operator()(int r, int c) const { return m[c * 4 + r]; } };
inline mat4 operator*(const mat4& a, const mat4& b) { mat4 o; for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++) o(r, c) = a(r, 0) * b(0, c) + a(r, 1) * b(1, c) + a(r, 2) * b(2, c) + a(r, 3) * b(3, c); return o; }
inline vec3 xform(const mat4& a, vec3 p) { return {a(0, 0) * p.x + a(0, 1) * p.y + a(0, 2) * p.z + a(0, 3), a(1, 0) * p.x + a(1, 1) * p.y + a(1, 2) * p.z + a(1, 3), a(2, 0) * p.x + a(2, 1) * p.y + a(2, 2) * p.z + a(2, 3)}; }
inline vec4 xform4(const mat4& a, vec4 p) { vec4 o; float* q = &o.x; for (int r = 0; r < 4; r++) q[r] = a(r, 0) * p.x + a(r, 1) * p.y + a(r, 2) * p.z + a(r, 3) * p.w; return o; }
inline vec3 rotv(const mat4& a, vec3 p) { return {a(0, 0) * p.x + a(0, 1) * p.y + a(0, 2) * p.z, a(1, 0) * p.x + a(1, 1) * p.y + a(1, 2) * p.z, a(2, 0) * p.x + a(2, 1) * p.y + a(2, 2) * p.z}; }
inline mat4 translate(vec3 t) { mat4 o; o(0, 3) = t.x; o(1, 3) = t.y; o(2, 3) = t.z; return o; }
inline mat4 scale(vec3 s) { mat4 o; o(0, 0) = s.x; o(1, 1) = s.y; o(2, 2) = s.z; return o; }
inline mat4 rotY(float a) { mat4 o; float c = std::cos(a), s = std::sin(a); o(0, 0) = c; o(0, 2) = s; o(2, 0) = -s; o(2, 2) = c; return o; }
inline mat4 rotX(float a) { mat4 o; float c = std::cos(a), s = std::sin(a); o(1, 1) = c; o(1, 2) = -s; o(2, 1) = s; o(2, 2) = c; return o; }
inline mat4 rotZ(float a) { mat4 o; float c = std::cos(a), s = std::sin(a); o(0, 0) = c; o(0, 1) = -s; o(1, 0) = s; o(1, 1) = c; return o; }
inline mat4 trs(quat q, vec3 t) { mat4 o; float x = q.x, y = q.y, z = q.z, w = q.w; o(0, 0) = 1 - 2 * (y * y + z * z); o(0, 1) = 2 * (x * y - z * w); o(0, 2) = 2 * (x * z + y * w); o(1, 0) = 2 * (x * y + z * w); o(1, 1) = 1 - 2 * (x * x + z * z); o(1, 2) = 2 * (y * z - x * w); o(2, 0) = 2 * (x * z - y * w); o(2, 1) = 2 * (y * z + x * w); o(2, 2) = 1 - 2 * (x * x + y * y); o(0, 3) = t.x; o(1, 3) = t.y; o(2, 3) = t.z; return o; }
inline mat4 persp(float fy, float asp, float n, float f) { mat4 o; float t = 1 / std::tan(fy / 2); std::memset(o.m, 0, 64); o(0, 0) = t / asp; o(1, 1) = t; o(2, 2) = (f + n) / (n - f); o(2, 3) = 2 * f * n / (n - f); o(3, 2) = -1; return o; }
inline mat4 ortho(float r, float n, float f) { mat4 o; o(0, 0) = 1 / r; o(1, 1) = 1 / r; o(2, 2) = -2 / (f - n); o(2, 3) = -(f + n) / (f - n); return o; }
inline mat4 lookAt(vec3 e, vec3 f, vec3 up) { vec3 s = norm(cross(f, up)), u = cross(s, f); mat4 o; o(0, 0) = s.x; o(0, 1) = s.y; o(0, 2) = s.z; o(1, 0) = u.x; o(1, 1) = u.y; o(1, 2) = u.z; o(2, 0) = -f.x; o(2, 1) = -f.y; o(2, 2) = -f.z; o(0, 3) = -dot(s, e); o(1, 3) = -dot(u, e); o(2, 3) = dot(f, e); return o; }
inline mat4 inverse(const mat4& a) { const float* m = a.m; float v[16]; mat4 o;
  v[0] = m[5] * m[10] * m[15] - m[5] * m[11] * m[14] - m[9] * m[6] * m[15] + m[9] * m[7] * m[14] + m[13] * m[6] * m[11] - m[13] * m[7] * m[10]; v[4] = -m[4] * m[10] * m[15] + m[4] * m[11] * m[14] + m[8] * m[6] * m[15] - m[8] * m[7] * m[14] - m[12] * m[6] * m[11] + m[12] * m[7] * m[10]; v[8] = m[4] * m[9] * m[15] - m[4] * m[11] * m[13] - m[8] * m[5] * m[15] + m[8] * m[7] * m[13] + m[12] * m[5] * m[11] - m[12] * m[7] * m[9]; v[12] = -m[4] * m[9] * m[14] + m[4] * m[10] * m[13] + m[8] * m[5] * m[14] - m[8] * m[6] * m[13] - m[12] * m[5] * m[10] + m[12] * m[6] * m[9];
  v[1] = -m[1] * m[10] * m[15] + m[1] * m[11] * m[14] + m[9] * m[2] * m[15] - m[9] * m[3] * m[14] - m[13] * m[2] * m[11] + m[13] * m[3] * m[10]; v[5] = m[0] * m[10] * m[15] - m[0] * m[11] * m[14] - m[8] * m[2] * m[15] + m[8] * m[3] * m[14] + m[12] * m[2] * m[11] - m[12] * m[3] * m[10]; v[9] = -m[0] * m[9] * m[15] + m[0] * m[11] * m[13] + m[8] * m[1] * m[15] - m[8] * m[3] * m[13] - m[12] * m[1] * m[11] + m[12] * m[3] * m[9]; v[13] = m[0] * m[9] * m[14] - m[0] * m[10] * m[13] - m[8] * m[1] * m[14] + m[8] * m[2] * m[13] + m[12] * m[1] * m[10] - m[12] * m[2] * m[9];
  v[2] = m[1] * m[6] * m[15] - m[1] * m[7] * m[14] - m[5] * m[2] * m[15] + m[5] * m[3] * m[14] + m[13] * m[2] * m[7] - m[13] * m[3] * m[6]; v[6] = -m[0] * m[6] * m[15] + m[0] * m[7] * m[14] + m[4] * m[2] * m[15] - m[4] * m[3] * m[14] - m[12] * m[2] * m[7] + m[12] * m[3] * m[6]; v[10] = m[0] * m[5] * m[15] - m[0] * m[7] * m[13] - m[4] * m[1] * m[15] + m[4] * m[3] * m[13] + m[12] * m[1] * m[7] - m[12] * m[3] * m[5]; v[14] = -m[0] * m[5] * m[14] + m[0] * m[6] * m[13] + m[4] * m[1] * m[14] - m[4] * m[2] * m[13] - m[12] * m[1] * m[6] + m[12] * m[2] * m[5];
  v[3] = -m[1] * m[6] * m[11] + m[1] * m[7] * m[10] + m[5] * m[2] * m[11] - m[5] * m[3] * m[10] - m[9] * m[2] * m[7] + m[9] * m[3] * m[6]; v[7] = m[0] * m[6] * m[11] - m[0] * m[7] * m[10] - m[4] * m[2] * m[11] + m[4] * m[3] * m[10] + m[8] * m[2] * m[7] - m[8] * m[3] * m[6]; v[11] = -m[0] * m[5] * m[11] + m[0] * m[7] * m[9] + m[4] * m[1] * m[11] - m[4] * m[3] * m[9] - m[8] * m[1] * m[7] + m[8] * m[3] * m[5]; v[15] = m[0] * m[5] * m[10] - m[0] * m[6] * m[9] - m[4] * m[1] * m[10] + m[4] * m[2] * m[9] + m[8] * m[1] * m[6] - m[8] * m[2] * m[5];
  float d = m[0] * v[0] + m[1] * v[4] + m[2] * v[8] + m[3] * v[12]; d = d ? 1 / d : 0; for (int i = 0; i < 16; i++) o.m[i] = v[i] * d; return o; }
struct Rng { uint32_t s = 1; explicit Rng(uint32_t k = 1) : s(k ? k : 1) {} uint32_t u() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return s; } float f() { return (u() >> 8) / 16777216.f; } float f(float a, float b) { return a + (b - a) * f(); } int i(int a, int b) { return a + int(u() % uint32_t(b - a + 1)); } };
inline vec3 hex(uint32_t c) { auto l = [](float v) { return std::pow(v / 255.f, 2.2f); }; return {l(float(c >> 16 & 255)), l(float(c >> 8 & 255)), l(float(c & 255))}; }  // sRGB -> linear
string readFile(const string& p);
string dataPath(const string& rel);
