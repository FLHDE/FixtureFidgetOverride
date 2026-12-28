#define WIN32_LEAN_AND_MEAN
#include <windows.h>

struct GfNpc
{
    BYTE x00[0x40];
    UINT nickname; // 0x40
};

struct Fixture
{
    BYTE x00[0x8];
    GfNpc* npc; // 0x8
    BYTE x0C[0x4];
    UINT fidgetLen;
    char fidget[64]; // 0x14
};
