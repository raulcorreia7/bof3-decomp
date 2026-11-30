/* area125: one source file; the bytes show no boundary inside this image. */
#include "area125_13.h"

static s32  func_801F33B0(void);
static void func_801F3268(u8 count);

/* area125's code in link order: one translation unit for the whole .text run. */

/* func_801F2C04 */
MATCH static s32 Area_RunMode(void) {
    SYS_DISPATCH_BYTE(D_801F364C + 0x80, SELF(Actor)->header.mode);
}

MATCH void func_801F2C48(void) {
    Area_ClearWorkColumn();
    SELF(Actor)->header.mode++;
}

MATCH void func_801F2C80(void) {
    func_801F31B0(6);
    func_801F31B0(9);
    func_801F31B0(0xD);
    SELF(Actor)->timer = 60;
    SELF(Actor)->header.mode++;
}

MATCH static void func_801F2CD8(void) {
    Actor* actor;

    func_801F33B0();
    actor = SELF(Actor);
    actor->timer--;
    if (actor->timer == 0) {
        SELF(Actor)->header.mode++;
    }
}

MATCH static void func_801F2D3C(void) {
    SELF(Actor)->timer = 150;
    SELF(Actor)->header.mode++;
}

MATCH static void func_801F2D6C(void) {
    u8 count;

    if (SELF(Actor)->timer % 15 == 0) {
        func_801F3268(2);
    }
    func_801F33B0();
    ACTOR_COUNT_DOWN(SELF(Actor), count, timer);
    if (count == 0) {
        SELF(Actor)->header.mode += 1;
    }
}

MATCH void func_801F2E10(void) {
    if (!(func_801F33B0() & BYTE_MASK)) {
        SELF(Actor)->header.mode += 1;
    }
}

MATCH static void func_801F2E58(void) {
    SELF(Actor)->screen_x = 0;
    SELF(Actor)->screen_y = 0;
    SELF(Actor)->header.mode++;
}

MATCH static void func_801F2E7C(void) {
    s16 screen_x;
    s16 screen_y;

    screen_x = SELF(Actor)->screen_x;
    if (screen_x < 420) {
        if (screen_x < 60) {
            D_801F3834 = 0;
        } else if (screen_x < 180) {
            D_801F3834 = 1;
        } else if (screen_x < 300) {
            D_801F3834 = 2;
        } else if (screen_x < 360) {
            D_801F3834 = 3;
        } else {
            D_801F3834 = 4;
        }
        screen_y = SELF(Actor)->screen_y;
        if (screen_y == 0) {
            func_801F3268(D_801F36F0[D_801F3834]);
            SELF(Actor)->screen_y = D_801F36F8[D_801F3834];
        } else {
            SELF(Actor)->screen_y = screen_y - 1;
        }
        SELF(Actor)->screen_x++;
    } else {
        SELF(Actor)->header.mode++;
    }
    func_801F33B0();
}

MATCH static void func_801F2F90(void) {
    if (!(func_801F33B0() & BYTE_MASK)) {
        Actor_Clear();
    }
}

MATCH static void func_801F2FC4(void* sprite) {
    DVECTOR         screen;
    u16             size[2];
    s16             buf[8];
    AreaQuadSprite* work;
    s32*            object;
    POLY_FT4*       primitive;

    work      = sprite;
    object    = &work->origin.x;
    primitive = GFX_CURSOR(POLY_FT4);

    SetPolyFT4(primitive);
    PSX_SET_SEMI_TRANSPARENT(primitive);

    Camera_ProjectPoint(object, &screen);
    size[0] = work->half_size;
    size[1] = work->half_size;
    Game_ProjectWorldPoint(object, size, size);

    setXY4(primitive, screen.vx - ((s16)size[0] >> 1), screen.vy - ((s16)size[1] >> 1), (screen.vx - ((s16)size[0] >> 1)) + size[0], screen.vy - ((s16)size[1] >> 1), screen.vx - ((s16)size[0] >> 1),
           (screen.vy - ((s16)size[1] >> 1)) + size[1], (screen.vx - ((s16)size[0] >> 1)) + size[0], (screen.vy - ((s16)size[1] >> 1)) + size[1]);
    setUV4(primitive, 224u, 48u, 255u, 48u, 224u, 79u, 255u, 79u);
    setClut(primitive, 160, STAGE_PALETTE_Y + 3);
    primitive->tpage = GetTPage(TPAGE_DEPTH_4BIT, TPAGE_ABR_ADD, 704, 256);
    setRGB0(primitive, work->shade, (work->shade >> 2) * 3, work->shade >> 1);

    Area_CellAddPrim(work->origin.x, work->origin.y, 3, sizeof(POLY_FT4));
}

MATCH void func_801F31B0(s32 slot) {
    AreaQuadSprite* sprite;
    u8              index;
    s32             x;
    s32             y;
    s32             z;
    s32             w;

    index  = slot;
    sprite = (AreaQuadSprite*)Area_FindFreeWorkRow();
    if (sprite != NULL) {
        sprite->unk_00[0] = 1;
        sprite->shade     = 0x20;
        sprite->unk_00[1] = 0;
        sprite->unk_00[2] = 0;
        sprite->half_size = 0x80;
        x                 = FIELD(s16, D_801F364C, index * 4) << 8;
        sprite->origin.x  = x;
        y                 = FIELD(s16, D_801F364E, index * 4) << 8;
        sprite->unk_10    = 0;
        sprite->origin.y  = y;
        z                 = FIELD(s16, D_801F368C, index * 4) << 5;
        sprite->unk_18    = z;
        w                 = FIELD(s16, D_801F368E, index * 4) << 5;
        sprite->unk_20    = 0;
        sprite->unk_1C    = w;
    }
}

MATCH static void func_801F3268(u8 count) {
    u8 order[16];
    u8 i;
    u8 a;
    u8 b;
    u8 tmp;

    for (i = 0; i < 16; i++) {
        order[i] = i;
    }
    for (i = 0; i < 16; i++) {
        a        = RANDOM_MASK(0xF);
        b        = RANDOM_MASK(0xF);
        tmp      = order[a];
        order[a] = order[b];
        order[b] = tmp;
    }
    for (i = 0; i < count; i++) {
        func_801F31B0(order[i]);
    }
}

#include "overlays/area/shared/Area_FindFreeWorkRow.h"
#include "shared/Area_ClearWorkColumn.h"

MATCH static s32 func_801F33B0(void) {
    u8              scratch[0x30];
    AreaQuadSprite* sprite;
    u8              handled;
    u8              count;
    u8              i;
    s32             y;

    Camera_SetMatrix(scratch);
    handled = 0;
    sprite  = MEM_PTR(AreaQuadSprite, AREA_WORK);
    i       = 0;
    do {
        if (sprite->unk_00[0] != 0) {
            handled = 1;
            switch (sprite->unk_00[1]) {
                case 0:
                    sprite->shade += 4;
                    count = sprite->unk_00[2] += 1;
                    if (count == 0x10) {
                        sprite->unk_00[1] += 1;
                    }
                    break;
                case 1:
                    sprite->shade -= 4;
                    count = sprite->unk_00[2] += 1;
                    if (count == 0x20) {
                        sprite->unk_00[0] = 0;
                    }
                    break;
            }
            sprite->origin.x += sprite->unk_18;
            sprite->half_size += 8;
            y                = sprite->origin.y + sprite->unk_1C;
            sprite->origin.y = y;
            sprite->unk_10   = TO_COORD(Area_HeightSample(sprite->origin.x, y));
            func_801F2FC4(sprite);
        }
        sprite++;
        i++;
    } while (i < 0x10);
    return handled;
}

#include "overlays/area/shared/Area_SpawnWeightedActor.h"

MATCH static void func_801F362C(void) {
    Area_SpawnWeightedActor();
}
