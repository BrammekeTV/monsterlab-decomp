// PC port: a mod's own models in a level (include/port/port_modmodels.h).
//
// What the engine needs for one drawn thing, and what is made here for each object of a file (all in the port's
// fixed heap, which a savestate holds whole):
//   scene item (0xC4)   a copy of an item of the level without a skeleton (the "template": its fields the port does
//                       not know stay as the level has them), with our matrix (+0x04) and mesh (+0x10)
//   mesh                the template's header with our bounding sphere (+0x20, radius +0x2C), box (+0x30), light point
//                       (+0x48), scale 1 (+0x54) and one part {material, batch} (+0x6C, +0x70)
//   batch               +0x18 the distance to the display list, +0x24 its size (Sg_DrawRecordedMesh)
//   material, record    type 0 (SgPass0_BeginDraw), one picture: shown with the baked light alone, or lit by the item's lights too
//   texture header      as the loader leaves one (GX_LoadTextureState reads it): sizes, format, level count, pixel data
// The item is put on the template's list (RenderObjectWorld_AddModelEx), so the level's own cull, light pick and draw take it.
//
// Addresses: a display list is called by its address and a picture is named by its address >> 5 in 24 bits. The
// heap lies at 0xB0000000, which both lose (the console knows only 0x80000000 and 0x90000000), so
// PortModModelsHostPtr gives them back: a list's address & 0x3FFFFFFF is 0x30000000 + offset, and a picture's data
// pointer in its header is written as 0x88000000 + offset (the header's pointer is only ever shifted into the
// register; phys 0x08000000 is not memory on the console).
#ifdef _WIN32
#include <windows.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <string>
#include <vector>

#include "port/port.h"
#include "port/port_modlevel.h"
#include "port/port_modmodels.h"
#include "port/port_mods.h"
#include "port/sir_loader.h"

extern "C" void RenderObjectWorld_AddModelEx(void* scene, void* item, s32 flag);   // puts an item on a scene's list

#define MAX_FILES 16
#define PIC_ALIAS 0x08000000u
#define LIST_ALIAS 0x30000000u

namespace {
struct Loaded {
    u8* zone;                     // where the game uses the zone the models are for; NULL: free
    u32 zoneSize;
    u8* block;                    // the file's data, and behind it what was made for its objects
    u8* items;                    // the first object's item; they lie `stride` apart
    u32 objects, stride;
    u8  hide, linked;
    u32 others;                   // items of the zone queued from another list since one of ours last was
};
enum { ITEM = 0, MATRIX = 0xC8, MESH = 0x128, BATCH = 0x1A8, MATERIAL = 0x1E8, RECORD = 0x278, NAME = 0x2E0, STRIDE = 0x300 };
enum { TEX_HEAD = 0x60 };
}
PORT_SAVED_BEGIN
static Loaded sLoaded[MAX_FILES];
PORT_SAVED_END

namespace {

void PutF(u8* p, f32 v) { memcpy(p, &v, 4); }

// `alive`: the zone the models were made for is still in memory as it was (the new one was read to a buffer), and
// the engine will yet end its scenes: a scene's end walks its list (RenderObjectWorld_Teardown), so nothing of ours may stay on one.
void Free(Loaded& l, bool alive) {
    // The items leave their list, unless the list was in the zone's memory and that has been read over.
    for (u32 i = 0; l.linked && i < l.objects; i++) {
        u8* node = l.items + i * l.stride + 0xB8;
        u8** list = *(u8***)(node + 8);
        if (!list || (!alive && (u8*)list >= l.zone && (u8*)list < l.zone + l.zoneSize)) continue;
        u8* next = *(u8**)node; u8* prev = *(u8**)(node + 4);
        if (prev) *(u8**)prev = next; else list[0] = next;
        if (next) *(u8**)(next + 4) = prev; else list[1] = prev;
        *(s32*)(list + 2) -= 1;
    }
    PortHostFree(l.block);
    memset(&l, 0, sizeof(l));
}

// Builds everything for one file in one block. NULL: the heap is full.
bool Build(Loaded& l, const u8* file, const char* mod, const char* name) {
    const PortMlmHeader* h = (const PortMlmHeader*)file;
    const PortMlmTexture* tex = (const PortMlmTexture*)(h + 1);
    const PortMlmObject* obj = (const PortMlmObject*)(tex + h->textures);
    const u8* data = (const u8*)(obj + h->objects);
    const u32 dataAt = 32, texAt = dataAt + ((h->dataSize + 31) & ~31u), objAt = texAt + h->textures * TEX_HEAD;
    const u32 total = objAt + h->objects * STRIDE;
    u8* raw = (u8*)PortHostAlloc(total + 32);
    if (!raw) return false;
    u8* b = (u8*)(((uintptr_t)raw + 31) & ~(uintptr_t)31);       // display lists want 32-byte addresses
    *(u8**)b = raw;
    // (the block's own start is kept for the free: b - raw < 32, and b + 0 holds raw)
    memcpy(b + dataAt, data, h->dataSize);
    for (u32 i = 0; i < h->textures; i++) {
        u8* t = b + texAt + i * TEX_HEAD;
        const u8* pixels = b + dataAt + tex[i].offset;
        *(u32*)t = 0x54;
        *(u16*)(t + 4) = *(u16*)(t + 8) = tex[i].width;
        *(u16*)(t + 6) = *(u16*)(t + 0xA) = tex[i].height;
        t[0xC] = 4; t[0xD] = 8; t[0xE] = 4; t[0xF] = 1;
        t[0x13] = tex[i].levels;
        t[0x14] = tex[i].format; t[0x16] = 2; t[0x17] = 3;
        *(u32*)(t + 0x18) = tex[i].size;
        *(u32*)(t + 0x1C) = 0x80000000u + PIC_ALIAS + (u32)((uintptr_t)pixels - PORT_HOSTMEM_BASE);
        memcpy(t + 0x35, tex[i].name, 31);
        if (gSirTextureNote && tex[i].name[0]) gSirTextureNote(pixels, tex[i].name);   // textures/<name>.png replaces it
    }
    for (u32 i = 0; i < h->objects; i++) {
        u8* o = b + objAt + i * STRIDE;
        const PortMlmObject& d = obj[i];
        u8* matrix = o + MATRIX; u8* mesh = o + MESH; u8* batch = o + BATCH; u8* material = o + MATERIAL; u8* record = o + RECORD;
        PutF(matrix, 1); PutF(matrix + 16, 1); PutF(matrix + 32, 1);
        *(u32*)batch = 0x40;
        *(u32*)(batch + 4) = d.vertices;
        *(u32*)(batch + 8) = d.triangles;
        *(s32*)(batch + 0x18) = (s32)((b + dataAt + d.list) - batch);
        *(u32*)(batch + 0x24) = d.listSize;
        *(u32*)material = 0x53;
        *(u32*)(material + 4) = 2;
        *(u8**)(material + 8) = record;
        material[0xD] = (u8)d.pass; material[0xF] = 1;
        if (d.texture >= 0) *(u8**)(material + 0x1C) = b + texAt + (u32)d.texture * TEX_HEAD;
        memcpy(material + 0x80, d.name, 15);
        memcpy(o + NAME, d.name, 31);
        *(u8**)record = material;
        record[4] = d.diffuse > 0; record[7] = 1;                         // only the baked light, or the level's lights too; no shine
        PutF(record + 0x14, 1);
        for (int k = 0; k < 3; k++) PutF(record + 0x18 + k * 4, d.diffuse);
        PutF(record + 0x24, 1); PutF(record + 0x34, 1);
        for (int k = 0; k < 4; k++) PutF(record + 0x38 + k * 4, 1);
        PutF(record + 0x48, 10); PutF(record + 0x4C, 1);
        memset(record + 0x58, 1, 4); *(s32*)(record + 0x5C) = 5; *(s32*)(record + 0x60) = 2; memset(record + 0x64, 1, 4);
        // The mesh's numbers; the rest of it and the item come from the template when the level draws.
        for (int k = 0; k < 3; k++) { PutF(mesh + 0x20 + k * 4, d.centre[k]); PutF(mesh + 0x48 + k * 4, d.centre[k]); }
        PutF(mesh + 0x2C, d.radius);
        PutF(mesh + 0x54, 1);
        *(s32*)(mesh + 0x6C) = 1;
        *(u8**)(mesh + 0x70) = material;
        *(u8**)(mesh + 0x74) = batch;
    }
    l.block = raw;
    l.items = b + objAt;
    l.objects = h->objects;
    l.stride = STRIDE;
    l.hide = (h->flags & PORT_MLM_HIDE_SCENERY) != 0;
    PortLog("mods: %s: model %s: %u object(s), %u picture(s), %u KB", mod, name, h->objects, h->textures, total >> 10);
    return true;
}

// Makes the items from `tmpl`, an item of the level without a skeleton that the level is queueing to draw, and puts
// them on its list. A level has more than one list (the zone's own while it loads, the world's, lists that are not
// drawn through the queue) and the engine moves the zone's items between them; ours do not follow, so PortModModelsQueued
// puts them where the level's scenery is being drawn from.
void Link(Loaded& l, const u8* tmpl) {
    u8** list = *(u8***)(tmpl + 0xC0);
    const u8* tmesh = *(const u8* const*)(tmpl + 0x10);
    int put = 0;
    for (u32 i = 0; i < l.objects; i++) {
        u8* item = l.items + i * l.stride;
        if (!l.linked) {
            // Item and mesh start as the template's: what the port does not know of them stays the level's.
            u8* mesh = item + MESH;
            u8 keep[0x80];
            memcpy(keep, mesh, sizeof(keep));
            memcpy(mesh, tmesh, 0x70);
            memcpy(mesh + 0x20, keep + 0x20, 16);             // sphere
            for (int k = 0; k < 3; k++) {                     // and the box around it (+0x30 least, +0x3C most)
                const f32 c = *(f32*)(keep + 0x20 + k * 4), r = *(f32*)(keep + 0x2C);
                PutF(mesh + 0x30 + k * 4, c - r);
                PutF(mesh + 0x3C + k * 4, c + r);
            }
            memcpy(mesh + 0x48, keep + 0x48, 12);             // light point
            memcpy(mesh + 0x54, keep + 0x54, 4);
            *(u32*)(mesh + 0x64) = 0;
            memcpy(mesh + 0x6C, keep + 0x6C, 12);
            memcpy(item, tmpl, PORT_LEVEL_ITEM_SIZE);
            memset(item + 0xB8, 0, 12);
        }
        // Each time: the engine clears an item it takes off a list with the zone's (its mesh is gone then).
        *(u8**)(item + 4) = item + MATRIX;
        PutF(item + 8, 1);
        *(u8**)(item + 0x10) = item + MESH;
        for (int k = 0; k < 4; k++) PutF(item + 0x4C + k * 4, 1);   // the item's own tint (the template's may be coloured)
        memset(item + 0xB0, 0, 8);
        *(u32*)(item + 0xC) = 0;                              // its sphere is made again
        memset(item + 0x30, 0, 8);                            // no question to ask before it is drawn
        RenderObjectWorld_AddModelEx((u8*)list - 4, item, 0);                  // 0: not the engine's own item, which a scene frees when it ends (RenderObjectWorld_Teardown)
        put++;
    }
    if (put && !l.linked) PortLog("mods: %u model object(s) are in the level", l.objects);
    l.linked = 1;
    l.others = 0;
}

}  // namespace

const char* PortMlmCheck(const u8* file, u32 size) {
    if (size < sizeof(PortMlmHeader) || memcmp(file, "MLM1", 4)) return "not a model file (MLM1)";
    const PortMlmHeader* h = (const PortMlmHeader*)file;
    if (h->version != 1) return "a version this game does not read";
    if (h->textures > 64 || h->objects > 512 || h->zone > 32) return "too many pictures or objects";
    const u64 head = sizeof(*h) + (u64)h->textures * sizeof(PortMlmTexture) + (u64)h->objects * sizeof(PortMlmObject);
    if (head + h->dataSize != size) return "its size is not what its header says";
    const PortMlmTexture* tex = (const PortMlmTexture*)(h + 1);
    const PortMlmObject* obj = (const PortMlmObject*)(tex + h->textures);
    for (u32 i = 0; i < h->textures; i++) {
        const PortMlmTexture& t = tex[i];
        if ((t.offset & 31) || (u64)t.offset + t.size > h->dataSize) return "a picture lies outside the file";
        if (!t.width || !t.height || t.width > 1024 || t.height > 1024 || (t.width & (t.width - 1)) || (t.height & (t.height - 1))) return "a picture's size is not a power of two up to 1024";
        if (t.format != 0xE && t.format != 6) return "a picture's format is not CMPR (14) or RGBA8 (6)";
        u32 need = 0, w = t.width, hh = t.height;
        for (u32 k = 0; k < t.levels; k++, w = w > 1 ? w >> 1 : 1, hh = hh > 1 ? hh >> 1 : 1) {
            const u32 bw = (w + 7) & ~7u, bh = (hh + 7) & ~7u, rw = (w + 3) & ~3u, rh = (hh + 3) & ~3u;
            need += t.format == 0xE ? bw * bh / 2 : rw * rh * 4;
        }
        if (!t.levels || t.levels > 11 || need > t.size) return "a picture is shorter than its levels";
    }
    for (u32 i = 0; i < h->objects; i++) {
        const PortMlmObject& o = obj[i];
        if ((o.list & 31) || (o.listSize & 31) || !o.listSize || (u64)o.list + o.listSize > h->dataSize) return "a display list lies outside the file";
        if (o.texture >= (s32)h->textures) return "an object names a picture the file does not have";
        if (o.pass < 1 || o.pass > 3) return "an object's pass is not 1, 2 or 3";
        if (!(o.radius > 0 && o.radius < 1e6f)) return "an object has no size";
    }
    return NULL;
}

u8* PortModModelsHostPtr(u32 phys) {
    phys &= 0x3FFFFFFF;
    if (phys >= LIST_ALIAS && phys < LIST_ALIAS + PORT_HOSTMEM_SIZE) return (u8*)(uintptr_t)(PORT_HOSTMEM_BASE + (phys - LIST_ALIAS));
    if (phys >= PIC_ALIAS && phys < PIC_ALIAS + PORT_HOSTMEM_SIZE) return (u8*)(uintptr_t)(PORT_HOSTMEM_BASE + (phys - PIC_ALIAS));
    return NULL;
}

void PortModModelsApply(const char* level, int zone, const u8* data, u8* place, u32 size) {
    for (Loaded& l : sLoaded)
        if (l.zone && place < l.zone + l.zoneSize && l.zone < place + size) Free(l, data != place);
    if (!level || gPortOptions.noMods) return;
    for (int i = 0; i < gPortModCount; i++) {
        const PortMod* m = &gPortMods[i];
        if (!m->enabled || !m->present) continue;
        const std::string dir = std::string(PortModsDir()) + "\\" + m->name + "\\models\\" + level + "\\";
        WIN32_FIND_DATAA fd;
        HANDLE find = FindFirstFileA((dir + "*.mlm").c_str(), &fd);
        if (find == INVALID_HANDLE_VALUE) continue;
        std::vector<std::string> names;
        do names.push_back(fd.cFileName); while (FindNextFileA(find, &fd));
        FindClose(find);
        for (const std::string& n : names) {
            FILE* f = fopen((dir + n).c_str(), "rb");
            if (!f) continue;
            std::vector<u8> bytes;
            u8 buf[65536];
            size_t got;
            while ((got = fread(buf, 1, sizeof(buf), f)) > 0 && bytes.size() < (48u << 20)) bytes.insert(bytes.end(), buf, buf + got);
            fclose(f);
            const char* bad = PortMlmCheck(bytes.data(), (u32)bytes.size());
            if (bad) { PortLog("mods: %s: models\\%s\\%s: %s; the file is ignored", m->name, level, n.c_str(), bad); continue; }
            if ((int)((const PortMlmHeader*)bytes.data())->zone != zone) continue;
            Loaded* l = NULL;
            for (Loaded& x : sLoaded) if (!x.zone && !l) l = &x;
            if (!l) { PortLog("mods: too many model files in memory (%d)", MAX_FILES); return; }
            if (!Build(*l, bytes.data(), m->name, n.c_str())) continue;
            l->zone = place;
            l->zoneSize = size;
        }
    }
}

int PortModModelsItem(const u8* item) {
    // What a file replaces: everything drawn with a mesh of that zone (the level's rooms and props; a character's
    // mesh lies in the zone the levels share and stays).
    const u8* mesh = *(const u8* const*)(item + 0x10);
    for (const Loaded& l : sLoaded)
        if (l.zone && l.hide && mesh >= l.zone && mesh < l.zone + l.zoneSize) return 1;
    return 0;
}

extern "C" void PortModModelsQueued(const u8* item) {
    for (Loaded& l : sLoaded) {
        if (!l.zone) continue;
        if (l.linked && item >= l.items && item < l.items + l.objects * l.stride) { l.others = 0; continue; }
        // Scenery of the zone: an item in it without a skeleton, on a list.
        if (item < l.zone || item >= l.zone + l.zoneSize || !*(const u32*)(item + 0x10) || *(const u32*)(item + 0xB0)) continue;
        u8** list = *(u8***)(item + 0xC0);
        if (!list) continue;
        u8** ours = l.linked ? *(u8***)(l.items + 0xC0) : NULL;
        if (ours == list) continue;
        // Ours are on no list (the engine took them off with the zone's), or on one that draws none of them any more
        // while this one draws the level.
        if (!ours || ++l.others > 2000) Link(l, item);
    }
}

int PortModModelsTurn(const char* name, const f32* hinge, f32 degrees) {
    const size_t n = strlen(name);
    const f32 a = degrees * 3.14159265f / 180.0f, c = cosf(a), s = sinf(a);
    int turned = 0;
    for (Loaded& l : sLoaded) {
        if (!l.zone) continue;
        for (u32 i = 0; i < l.objects; i++) {
            u8* item = l.items + i * l.stride;
            if (strncmp((const char*)item + NAME, name, n)) continue;
            // The images of the x, y and z axes, then where the origin goes: a turn about the upright line through the hinge.
            const f32 m[12] = {c, s, 0, -s, c, 0, 0, 0, 1, hinge[0] - (c * hinge[0] - s * hinge[1]), hinge[1] - (s * hinge[0] + c * hinge[1]), 0};
            memcpy(item + MATRIX, m, sizeof(m));
            *(u32*)(item + 0xC) &= ~8u;                           // its sphere is found again
            turned++;
        }
    }
    return turned;
}

int PortSelfTestModModels(void) {
    std::vector<u8> file(sizeof(PortMlmHeader) + sizeof(PortMlmTexture) + sizeof(PortMlmObject) + 96);
    PortMlmHeader* h = (PortMlmHeader*)file.data();
    memcpy(h->magic, "MLM1", 4);
    h->version = 1; h->zone = 1; h->textures = 1; h->objects = 1; h->dataSize = 96;
    PortMlmTexture* t = (PortMlmTexture*)(h + 1);
    strcpy(t->name, "selftest");
    t->width = t->height = 8; t->format = 0xE; t->levels = 1; t->offset = 0; t->size = 32;
    PortMlmObject* o = (PortMlmObject*)(t + 1);
    o->texture = 0; o->pass = 1; o->radius = 2; o->list = 32; o->listSize = 64; o->diffuse = 0.8f;
    bool ok = PortMlmCheck(file.data(), (u32)file.size()) == NULL;
    o->list = 64;
    ok = ok && PortMlmCheck(file.data(), (u32)file.size()) != NULL;      // the list runs past the end
    o->list = 32;
    Loaded l = {};
    ok = ok && Build(l, file.data(), "selftest", "selftest.mlm");
    if (ok) {
        const u8* batch = l.items + BATCH;
        const u8* list = batch + *(const s32*)(batch + 0x18);
        ok = !((uintptr_t)list & 31) && PortModModelsHostPtr((u32)(uintptr_t)list) == list;
        const u8* tex = *(u8* const*)(l.items + MATERIAL + 0x1C);
        const u32 reg = *(const u32*)(tex + 0x1C) >> 5 & 0xFFFFFF;       // as GX_LoadTextureState writes it
        ok = ok && PortModModelsHostPtr(reg << 5) == list - 32 && *(const u16*)(tex + 4) == 8;
        l.zone = (u8*)1;
        Free(l, false);
    }
    if (ok) PortLog("selftest modmodels: ok (a model file checked, built and its addresses found again)");
    else PortLog("selftest modmodels: failed");
    return ok ? 0 : 1;
}
#endif
