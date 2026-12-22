#include <math.h>
#include <stdint.h>
#include "types.h"
#include "game/node_ref.h"
#include "game/part.h"
#include "engine/math.h"
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include "revolution.h"
#include <stdlib.h>
#include "game/character.h"
#include "engine/engine.h"
#include "revolution.h"   // MEMAllocator, OSTime, GXWGFifo
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
BOOL  ZoneRef_IsLoaded(u8* col);                                            // 0x801C6634

s32   WaypointRef_IsValid(u8* key);                                            // 0x801C71EC

extern u8   gDefaultNodeRef[];        // 0x805FB710 (3-byte default key)

void* EntityHandle_Resolve(void* anim, s32 a);                       // 0x801B7198

u8*   WaypointRef_Resolve(u8* key);                                 // 0x801C668C

u8*   WaypointRef_GetRecord(u8* key);                                 // 0x801C6BCC

extern u8  gWorldState[];                // 0x803E6D00 (+0xC frame delta; first word points at the world data)

extern s32 gInvalidEntityHandle;                 // 0x805FB6B8
}

// Packed id record used by NodeRef_GetPosition: byte, byte, halfword.
struct IdRec {
    u8  a;
    u8  b;
    u16 c;
};

extern "C" {
BOOL   ZoneIsLoaded(void* world, s32 zone);                      // 0x8012F408
}

extern "C++" s32   gZoneResourceSize;    // 0x805FB94C

extern "C" {
s32   World_FindZoneSlotAtPoint(u8* world, f32* pos);                     // 0x8012EE30
}

// 4-byte key used by the effect / color tables: two bytes then a halfword.
struct Key4 { u8 a; u8 b; u16 c; };

extern "C" {
// 0x801ED2FC
// Kind of a node reference: 1 when bit 7 of the first byte is set, else its low nibble.
// The reference word is read as a whole so the code does not depend on byte order.
u32 NodeRef_GetKind(u8* a3) {
    return NodeRefKind(NodeRefWord(a3));
}

// 0x801ED368
// Validates a reference record: type 8 is always valid, type 2 needs a valid 3-byte key (falling
// back to the default key), type 3 needs a valid color record. 0xFFFF in the second field is invalid.
// The reference word is read as a whole so the code does not depend on byte order.
s32 NodeRef_IsValid(u8* ref) {
    u32 w = NodeRefWord(ref);
    if (NodeRefKind(w) == 8) return 1;
    if (NodeRefHalf2(w) == 0xFFFF) return 0;
    if (NodeRefKind(w) == 2) {
        u8 key[4];
        key[0] = gDefaultNodeRef[0];
        key[1] = gDefaultNodeRef[1];
        *(u16*)(key + 2) = *(u16*)(gDefaultNodeRef + 2);
        if (NodeRefKind(w) == 2) {
            key[1] = NodeRefByte1(w);
            key[0] = (u8)NodeRefNibble(w);
            *(u16*)(key + 2) = NodeRefHalf2(w);
        }
        u8 key2[4];
        if (WaypointRef_IsValid(key) != 0) {
            key2[0] = key[0];
            key2[1] = key[1];
            *(u16*)(key2 + 2) = *(u16*)(key + 2);
        } else {
            key2[0] = gDefaultNodeRef[0];
            key2[1] = gDefaultNodeRef[1];
            *(u16*)(key2 + 2) = *(u16*)(gDefaultNodeRef + 2);
        }
        if (WaypointRef_IsValid(key2) == 0) return 0;
    }
    if (NodeRefKind(w) == 3) {
        u8 col[4];
        col[0] = 0xFF;
        col[1] = 0;
        *(s16*)(col + 2) = 0;
        if (NodeRefKind(w) == 3) {
            col[0] = (u8)NodeRefHalf2(w);
            col[1] = NodeRefByte1(w);
            *(s16*)(col + 2) = (s16)(u8)NodeRefNibble(w);
        }
        if (ZoneRef_IsLoaded(col) == 0) return 0;
    }
    return 1;
}

// 0x801ED6E4
// Resolves a packed zone/index reference (kind in the low nibble of byte 0, kind 5 carries zone in
// byte 1 and index in the low byte of the halfword at +2) to the pointer in the zone's table.
u8* NodeRef_GetZoneObject(u8* arg0) {
    u32 kind = 1;
    u8 index = 0;
    u8 zone = 0;
    // The reference word is read as a whole so the code does not depend on byte order.
    u32 w = NodeRefWord(arg0);
    kind = NodeRefKind(w);
    if (kind == 5) {
        u16 h = NodeRefHalf2(w);
        zone = NodeRefByte1(w);
        index = (u8)h;
    }
    if (ZoneIsLoaded(gWorldState, (s32)zone) != 0) {
        u8* z = *(u8**)(*(u8**)gWorldState + 0x1A4) + zone * gZoneResourceSize;
        return *(u8**)(*(u8**)(z + 0xA8) + ((u32)index << 2));
    }
    return NULL;
}

// 0x801ED788
// Resolves a packed reference (type in the first byte: 1 = anim/object lookup by hash, 2 / 3 = id record
// lookups, 4 = world entry by index) to a position and writes x, y, z to out; 0,0,0 when not found.
// The reference word is read as a whole so the code does not depend on byte order.
void NodeRef_GetPosition(f32* out, u8* ref) {
    u32 w = NodeRefWord(ref);
    switch (NodeRefKind(w)) {
    case 1: {
        u32 hash = (u32)gInvalidEntityHandle;
        if (NodeRefIsId(w)) hash = w;
        u8* node = (u8*)EntityHandle_Resolve(&hash, 0);
        if (node != NULL) {
            u8* src = *(u8**)(node + 0x4);
            out[0] = *(f32*)(src + 0x0);
            out[1] = *(f32*)(src + 0x4);
            out[2] = *(f32*)(src + 0x8);
            return;
        }
        break;
    }
    case 2: {
        IdRec rec;
        rec.a = gDefaultNodeRef[0];
        rec.b = gDefaultNodeRef[1];
        rec.c = *(u16*)(gDefaultNodeRef + 2);
        if (NodeRefKind(w) == 2) {
            rec.b = NodeRefByte1(w);
            rec.a = (u8)NodeRefNibble(w);
            rec.c = NodeRefHalf2(w);
        }
        IdRec use;
        if (WaypointRef_IsValid((u8*)&rec) != 0) {
            use = rec;
        } else {
            use.a = gDefaultNodeRef[0];
            use.b = gDefaultNodeRef[1];
            use.c = *(u16*)(gDefaultNodeRef + 2);
        }
        u8* found = WaypointRef_GetRecord((u8*)&use);
        if (found != NULL) {
            out[0] = *(f32*)(found + 0x18);
            out[1] = *(f32*)(found + 0x1C);
            out[2] = *(f32*)(found + 0x20);
            return;
        }
        break;
    }
    case 3: {
        IdRec rec;
        rec.a = 0xFF;
        rec.b = 0;
        rec.c = 0;
        if (NodeRefKind(w) == 3) {
            rec.a = (u8)NodeRefHalf2(w);
            rec.b = NodeRefByte1(w);
            rec.c = (u16)(u8)NodeRefNibble(w);
        }
        u8* found = WaypointRef_Resolve((u8*)&rec);
        if (found != NULL) {
            out[0] = *(f32*)(found + 0x4);
            out[1] = *(f32*)(found + 0x8);
            out[2] = *(f32*)(found + 0xC);
            return;
        }
        break;
    }
    case 4: {
        u32 idx = (NodeRefKind(w) == 4) ? (u32)NodeRefHalf2(w) : 0xFFFFFFFFu;
        u8* world = *(u8**)gWorldState;
        u8* entry = NULL;
        if (idx < *(u32*)(world + 0x24)) {
            entry = *(u8**)(world + 0x28) + (idx << 5);
        }
        if (entry != NULL) {
            out[0] = *(f32*)(entry + 0x8);
            out[1] = *(f32*)(entry + 0xC);
            out[2] = *(f32*)(entry + 0x10);
            return;
        }
        break;
    }
    default:
        break;
    }
    out[2] = 0.0f;
    out[1] = 0.0f;
    out[0] = 0.0f;
}

// 0x801EDD00
// Looks up a float parameter named by a packed reference: kind 1 = animation record (+0x14),
// 2 = color table record (+0x30), 3 = record by key (+0x10), 4 = world table entry (value 0);
// 0.0 when not found.
// The reference word is read as a whole so the code does not depend on byte order.
f32 NodeRef_GetFloat(u8* ref) {
    u32 w = NodeRefWord(ref);
    switch (NodeRefKind(w)) {
    case 1: {
        s32 v = gInvalidEntityHandle;
        if (NodeRefIsId(w)) v = (s32)w;
        s32 tmp = v;
        u8* r = (u8*)EntityHandle_Resolve(&tmp, 0);
        if (r != NULL) return *(f32*)(r + 0x14);
        return 0.0f;
    }
    case 2: {
        Key4 k = { gDefaultNodeRef[0], gDefaultNodeRef[1], *(u16*)(gDefaultNodeRef + 2) };
        if (NodeRefKind(w) == 2) {
            k.b = NodeRefByte1(w);
            k.a = (u8)NodeRefNibble(w);
            k.c = NodeRefHalf2(w);
        }
        Key4 k2;
        if (WaypointRef_IsValid((u8*)&k) != 0) {
            k2 = k;
        } else {
            k2.a = gDefaultNodeRef[0];
            k2.b = gDefaultNodeRef[1];
            k2.c = *(u16*)(gDefaultNodeRef + 2);
        }
        u8* r = WaypointRef_GetRecord((u8*)&k2);
        if (r != NULL) return *(f32*)(r + 0x30);
        return 0.0f;
    }
    case 3: {
        Key4 k = { 0xFF, 0, 0 };
        if (NodeRefKind(w) == 3) {
            k.a = (u8)NodeRefHalf2(w);
            k.b = NodeRefByte1(w);
            k.c = (u16)(u8)NodeRefNibble(w);
        }
        u8* r = WaypointRef_Resolve((u8*)&k);
        if (r != NULL) return *(f32*)(r + 0x10);
        return 0.0f;
    }
    case 4:
        // The original looks up world[0x28] + idx * 0x20 (idx < world[0x24]) here, but both
        // outcomes return the same constant 0.0.
        return 0.0f;
    default:
        return 0.0f;
    }
}

// 0x801EDF58
// Resolves a node reference (4 bytes: kind in the low nibble, bit 7 = "by id") to a value:
//   kind 1: id of an entity (from the ref or the global gInvalidEntityHandle) -> u16 at +0x30 of its state
//   kind 4: world zone table entry (u16 index at +2) -> word at +4
//   other:  world position lookup through NodeRef_GetPosition + World_FindZoneSlotAtPoint
// The reference word is read as a whole so the code does not depend on byte order.
s32 NodeRef_Resolve(u8* ref) {
    u32 w = NodeRefWord(ref);
    u32 kind = NodeRefKind(w);
    if (kind == 4) {
        u32 idx = NodeRefKind(w);
        idx = (idx == 4) ? NodeRefHalf2(w) : 0xFFFFFFFFu;
        u8* w = *(u8**)gWorldState;
        u8* zone = (idx < *(u32*)(w + 0x24)) ? *(u8**)(w + 0x28) + idx * 32 : NULL;
        if (zone == NULL) return 0;
        return *(s32*)(zone + 4);
    }
    if (kind == 1) {
        s32 id = gInvalidEntityHandle;
        if (NodeRefIsId(w)) id = (s32)w;
        u8* obj = (u8*)EntityHandle_Resolve(&id, 0);
        if (obj == NULL) return 0;
        u8* st = *(u8**)(obj + 4);
        if (st == NULL) return 0;
        return *(u16*)(st + 0x30);
    }
    f32 pos[3];
    NodeRef_GetPosition(pos, ref);
    return World_FindZoneSlotAtPoint(gWorldState, pos);
}
}

extern "C" {
void   EulerToQuat(Quat* out, const Vec3* euler);               // 0x80145B00
}

extern "C" {
// Record kind: 1 when the high bit of byte 0 is set, else its low nibble.
// 0x801EDA4C
// Writes the orientation quaternion (4 floats at out) described by the packed record a1:
// kind 1 = quaternion stored in an animation record, 2 = euler angles of a keyed record,
// 4 = euler angles (in 2/pi units) of the world-state entry whose index is in a1+2.
// Anything else, or a failed lookup, gives the identity quaternion.
// The reference word is read as a whole so the code does not depend on byte order.
void fn_801EDA4C(u8* out, u8* a1) {
    u32 w = NodeRefWord(a1);
    u32 kind = NodeRefKind(w);
    switch (kind) {
    case 1: {
        s32 v = gInvalidEntityHandle;
        if (NodeRefIsId(w)) v = (s32)w;
        s32 sp10 = v;
        u8* r = (u8*)EntityHandle_Resolve(&sp10, 0);
        if (r != NULL) {
            u8* q = *(u8**)(r + 4);
            *(f32*)(out + 0x0) = *(f32*)(q + 0xC);
            *(f32*)(out + 0x4) = *(f32*)(q + 0x10);
            *(f32*)(out + 0x8) = *(f32*)(q + 0x14);
            *(f32*)(out + 0xC) = *(f32*)(q + 0x18);
            return;
        }
        break;
    }
    case 2: {
        u8 key[4];
        key[0] = gDefaultNodeRef[0];
        key[1] = gDefaultNodeRef[1];
        *(u16*)(key + 2) = *(u16*)(gDefaultNodeRef + 2);
        if (NodeRefKind(w) == 2) {
            key[1] = NodeRefByte1(w);
            key[0] = (u8)NodeRefNibble(w);
            *(u16*)(key + 2) = NodeRefHalf2(w);
        }
        u8 key2[4];
        if (WaypointRef_IsValid(key) != 0) {
            key2[0] = key[0];
            key2[1] = key[1];
            *(u16*)(key2 + 2) = *(u16*)(key + 2);
        } else {
            key2[0] = gDefaultNodeRef[0];
            key2[1] = gDefaultNodeRef[1];
            *(u16*)(key2 + 2) = *(u16*)(gDefaultNodeRef + 2);
        }
        u8* rec = WaypointRef_GetRecord(key2);
        if (rec != NULL) {
            Vec3 e;
            Quat q;
            e.x = *(f32*)(rec + 0x24) * 0.63661975f;
            e.y = *(f32*)(rec + 0x28) * 0.63661975f;
            e.z = *(f32*)(rec + 0x2C) * 0.63661975f;
            EulerToQuat(&q, &e);
            *(f32*)(out + 0x0) = q.x;
            *(f32*)(out + 0x4) = q.y;
            *(f32*)(out + 0x8) = q.z;
            *(f32*)(out + 0xC) = q.w;
            return;
        }
        break;
    }
    case 4: {
        u32 idx = (NodeRefKind(w) == 4) ? (u32)NodeRefHalf2(w) : 0xFFFFFFFFu;
        u8* world = *(u8**)gWorldState;
        u8* rec = NULL;
        if (idx < *(u32*)(world + 0x24)) rec = *(u8**)(world + 0x28) + (idx << 5);
        if (rec != NULL) {
            Vec3 e;
            Quat q;
            e.x = *(f32*)(rec + 0x14) * 0.63661975f;
            e.y = *(f32*)(rec + 0x18) * 0.63661975f;
            e.z = *(f32*)(rec + 0x1C) * 0.63661975f;
            EulerToQuat(&q, &e);
            *(f32*)(out + 0x0) = q.x;
            *(f32*)(out + 0x4) = q.y;
            *(f32*)(out + 0x8) = q.z;
            *(f32*)(out + 0xC) = q.w;
            return;
        }
        break;
    }
    default:
        break;
    }
    *(f32*)(out + 0x8) = 0.0f;
    *(f32*)(out + 0x4) = 0.0f;
    *(f32*)(out + 0x0) = 0.0f;
    *(f32*)(out + 0xC) = 1.0f;
}
}
