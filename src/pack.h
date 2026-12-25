// On-disk asset layout shared by the cooker (tools/cook.cpp) and the game.
#pragma once
#include <array>
#include <cstdint>
enum : uint32_t { MF_MASK = 1, MF_GLASS = 2, MF_DECAL = 4, MF_TINTA = 8, MF_TINTB = 16, MF_LED = 32, MF_LEAF = 64, MF_SCREEN = 128, MF_SCREENOS = 256, MF_CARBON = 512, MF_VAR = 1024, MF_NIGHT = 2048, MF_LAMP = 4096, MF_SKIN = 8192, MF_HAIR = 16384 };
constexpr int PACK_MAXSUB = 20;
struct PackMaterial { char name[48]; float color[3], rough, metal, emis; uint32_t flags; int32_t alb, nor, arm; float avg[3]; };  // texture id: layer | class<<16 | masked<<17
struct PackVertex { float p[3]; uint32_t n; float uv[2]; uint32_t c; };
struct PackSkin { uint8_t j[4], w[4]; };
struct PackSub { uint32_t mat, first[3], count[3]; };
struct PackModel { char name[48]; uint32_t nsub, skinned, vfirst, nv, ifirst, ni; float lo[3], hi[3]; PackSub sub[PACK_MAXSUB]; };
