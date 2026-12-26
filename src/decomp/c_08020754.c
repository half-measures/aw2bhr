#include "global.h"

/* Promoted from assembly; each function below is byte-for-byte
 * identical to the original. Order is address order and must
 * stay that way -- the linker places this file's .text as one
 * contiguous block at 0x08020754.
 * sub_08020754 @ 0x08020754
 */

struct Unk20754Map
{
    /* 0x0000 */ u16 width;
    /* 0x0002 */ u16 height;
    /* 0x0004 */ u8 filler_0004[0x051A - 0x0004];
    /* 0x051A */ u8 unit[0x1432 - 0x051A];
    /* 0x1432 */ u8 cell[0x417A - 0x1432];
    /* 0x417A */ u16 rowOffset[1];
};
#define MAP ((struct Unk20754Map *)gUnknown_08499590)
#define TILE(x, y) (MAP->rowOffset[y] + (x))
#define TERRAIN(x, y) (MAP->cell[TILE(x, y)] & 0x1f)

/* Fills a map-sized buffer with 0 or 1 per tile. A wood (4) or reef (0x13)
 * tile gets 0, unless a unit of type 0x10-0x14 stands on it. Every other tile
 * gets 1. */
void sub_08020754(u8 *dst)
{
    int x;
    int y;

    for (y = 0; y < MAP->height; y++)
    {
        for (x = 0; x < MAP->width; x++)
        {
            if (TERRAIN(x, y) == 4 || TERRAIN(x, y) == 0x13)
            {
                if (MAP->unit[TILE(x, y)] != 0)
                {
                    struct Unit *unit = &gUnknown_08499594[MAP->unit[TILE(x, y)]];

                    if ((u8)(unit->type - 0x10) <= 4)
                    {
                        dst[TILE(x, y)] = 1;
                        continue;
                    }
                }

                dst[TILE(x, y)] = 0;
            }
            else
            {
                dst[TILE(x, y)] = 1;
            }
        }
    }
}
