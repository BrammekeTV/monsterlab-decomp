// The mod tool: how a level's objects (its entities) start. The game wakes an entity in the first state of its state
// machine, whose script can start an animation or put effects on the entity's bones; before that the animation is
// the one the file has in the entity's player. The view needs the outcome only, so the start scripts are followed
// here in the file's bytes: the few calls that matter are taken over, the others skipped. What depends on a save is
// answered as when everything is open (every castle machine and door).
#ifdef _WIN32
#include <windows.h>
#include <d3d11.h>
#include <string.h>

#include "port/port_modtool.h"

namespace {

// Places in the game's script function table (gScriptFuncs, retail registration order, as LEVEL_FIXUP_*).
enum {
    SF_ADD_CHARACTER_EFFECT = 243,      // AddCharacterParticleEffect(entity, effect)
    SF_CHECK_CASTLE_ACCESS = 388,       // CheckCastleAccess(room)
    SF_IS_CURRENT_LOCATION = 921,       // IsCurrentLocation(level)
    SF_PLAY_ANIM = 1210,                // PlayAnim(entity, entry)
    SF_PLAY_ATTACHED_EFFECT = 1215,     // PlayAttachedParticleEffectAtEmitter(entity, effect, emitter)
};
const u32 kThis = 0xC87B6F93u, kNoAction = 0x3FFFF;

struct Files {
    const MtLevelBytes& b;
    const u8* At(u32 a, u64 n) const {
        if (a & 3) return NULL;
        if (a >= b.base && (u64)(a - b.base) + n <= b.size) return b.zone + (a - b.base);
        if (b.zone0 && a >= b.zone0Base && (u64)(a - b.zone0Base) + n <= b.zone0Size) return b.zone0 + (a - b.zone0Base);
        return NULL;
    }
    u32 Word(u32 a) const {
        const u8* p = At(a & ~3u, 4);
        return p ? (u32)p[0] << 24 | (u32)p[1] << 16 | (u32)p[2] << 8 | p[3] : 0;
    }
    u16 Half(u32 a) const { return (u16)(Word(a) >> (a & 2 ? 0 : 16)); }
    u8  Byte(u32 a) const { return (u8)(Word(a) >> (24 - (a & 3) * 8)); }
    f32 Float(u32 a) const { const u32 w = Word(a); f32 f; memcpy(&f, &w, 4); return f; }
};

struct Object {
    const Files& f;
    u32 entity;
    MtEntityModel* m;
    std::vector<MtObjectEffect>* fx;
    size_t index;
    bool known;                  // the script's result register: a value this code knows
    u32 result;

    void Effect(u32 hash, s32 bone, const f32* local) {
        if (!hash) return;
        MtObjectEffect e = {};
        e.model = (u32)index; e.hash = hash; e.bone = bone;
        if (local) memcpy(e.local, local, sizeof(e.local));
        fx->push_back(e);
    }
    // One of the entity's emitters (+0x94 count, +0x98 records of 0xC8 bytes: key, bone, local matrix).
    void AtEmitter(u32 rec, u32 hash) {
        f32 local[12];
        for (u32 k = 0; k < 12; k++) local[k] = f.Float(rec + 8 + k * 4);
        Effect(hash, (s32)f.Word(rec + 4) >= 0 ? (s32)f.Word(rec + 4) : MT_FX_ON_ITEM, local);
    }
    u32 Emitters(void) { const u32 n = f.Word(entity + 0x94); return n <= 256 && f.At(f.Word(entity + 0x98), (u64)n * 0xC8) ? n : 0; }

    // Entry `n` of the animation set of the entity's definition (Prop_SetAnimState, AnimSet_BindSubAnim).
    void Play(u32 n) {
        const u32 set = f.Word(f.Word(entity + 0x9C) + 0x48);
        if (!set || n >= f.Half(f.Word(set + 4))) return;
        const u32 entry = f.Word(set + 0xC) + n * 0x44, table = f.Word(entry + 0x34), at = f.Word(entry + 0x38);
        if (!f.At(entry, 0x44) || at >= f.Word(table + 0x1C)) return;
        u32 list = 0;
        const u16 want[2] = {f.Half(f.Word(entity + 4) + 0x32), 0};
        for (int t = 0; t < 2 && !list; t++)
            for (u32 i = 0; i < 2 && !list; i++) if (f.Half(table + 0x18 + i * 2) == want[t]) list = f.Word(table + 0x10 + i * 4);
        const u32 clip = list ? f.Word(list + at * 4) : 0;
        SetClip(&m->start, clip, f.Float(entry), (f.Word(entry + 0xC) & 8) != 0);
    }
    void SetClip(MtClip* c, u32 clip, f32 speed, bool once) {
        if (clip < f.b.base || (u64)(clip - f.b.base) + 0x30 > f.b.size || !f.At(clip, 0x30) || !(f.Float(clip + 0x20) >= 0)) return;
        c->at = clip - f.b.base;
        c->speed = speed > 0 && speed < 100 ? speed : 1;
        c->once = once;
    }

    // A packed action word: type 2 is a script of a zone (bits 18-26 the zone, 0-17 its number), type 3 an entry of
    // the machine's own table (ResolveActionWord).
    void Act(u32 machine, u32 word) {
        known = false;
        if ((word >> 27 & 0xF) == 3) {
            const u32 table = f.Word(machine + 0x54), i = word & 0x3FFFF;
            word = table && i < f.Word(table) ? f.Word(table + 4 + i * 4) : kNoAction;
        }
        if ((word >> 27 & 0xF) != 2) return;
        const u32 table = f.b.scripts ? f.b.scripts(f.b.of, (int)(word >> 18 & 0x1FF)) : 0, i = word & 0x3FFFF;
        if (table && i < f.Word(table)) Run(f.Word(f.Word(table + 4) + i * 4));
    }
    // A script (ScriptHook_Run), up to a jump that hangs on something unknown.
    void Run(u32 pc) {
        struct { u32 v; bool known; } stack[16];
        int n = 0;
        if ((f.Word(pc) & 0xFF) != 1) return;
        for (int guard = 0; guard < 400 && f.At(pc, 4); guard++) {
            const u32 w = f.Word(pc), op = w & 0xFF, len = w >> 8 & 0xFF, jump = pc + (w >> 16 & 0xFFF) * 4;
            if (op == 0xFF || !len) return;
            u32 next = pc + len * 4;
            if (op == 0x16) {
                const u32 a = f.Word(pc + 4);
                switch (w >> 16 & 0xFFF) {
                case SF_CHECK_CASTLE_ACCESS: known = true; result = 1; break;
                case SF_IS_CURRENT_LOCATION: known = true; result = a == f.b.location; break;
                case SF_PLAY_ANIM: if (a == kThis) Play(f.Word(pc + 8)); break;
                case SF_ADD_CHARACTER_EFFECT: if (a == kThis) Effect(f.Word(pc + 8), MT_FX_AT_FEET, NULL); break;
                case SF_PLAY_ATTACHED_EFFECT:
                    for (u32 i = 0, c = a == kThis ? Emitters() : 0; i < c; i++) {
                        const u32 rec = f.Word(entity + 0x98) + i * 0xC8;
                        if (f.Word(rec) == f.Word(pc + 12)) { AtEmitter(rec, f.Word(pc + 8)); break; }
                    }
                    break;
                default: known = false; break;
                }
            } else if (op == 4) {
                next = jump;
            } else if (op == 5) {
                if (!known) return;
                if (!result) next = jump;
            } else if (op == 6 || op == 7) {
                if (n < 2 || !stack[n - 1].known || !stack[n - 2].known) return;
                n -= 2;
                if ((stack[n].v == stack[n + 1].v) == (op == 6)) next = jump;
            } else if (op == 18 || op == 24) {
                if (n == 16) return;
                stack[n].v = op == 18 ? f.Word(pc + 4) : result;
                stack[n++].known = op == 18 || known;
            } else if (op >= 8 && op != 21) {
                return;                                        // nothing a start script of the shipped levels does
            }
            pc = next;
        }
    }
    // The machine from its start node (HudFollowTransition): transitions {+4 target, +0xC action}, choice nodes (type
    // 4: action +0xC, transitions +0x10, count +0x14) until a state (type 1: entered with the action at +0xC).
    void Start(u32 machine) {
        const u32 definition = f.Word(machine);
        u32 t = definition ? f.Word(definition + 0x40) : 0;
        for (int guard = 0; t && guard < 8; guard++) {
            Act(machine, f.Word(t + 0xC));
            const u32 node = f.Word(t + 4), type = f.Word(node + 8);
            if (!node) return;
            if (type == 1) { Act(machine, f.Word(node + 0xC)); return; }
            if (type != 4) return;
            Act(machine, f.Word(node + 0xC));
            if (!known || result >= f.Word(node + 0x14)) return;
            t = f.Word(f.Word(node + 0x10) + result * 4);
        }
    }
};

}  // namespace

void MtObjectStarts(const MtLevelBytes& bytes, MtZone* z) {
    z->objectEffects.clear();
    const Files f = {bytes};
    for (size_t i = 0; i < z->entities.size(); i++) {
        MtEntityModel& m = z->entities[i];
        m.start = m.idle = MtClip();
        if (!m.shown) continue;
        const u32 e = m.entity;
        Object o = {f, e, &m, &z->objectEffects, i, false, 0};
        // The player of the entity's skeleton (animation object +0xA0, skeleton, +0x14) has the clip it starts with.
        const u32 actor = f.Word(e + 0xA0);
        if (actor) o.SetClip(&m.idle, f.Word(f.Word(f.Word(actor) + 0x14) + 0x14), f.Float(actor + 0xB0), false);
        // Effects the file already has on an emitter (+0x68, eight), as AttachedEffects_Update spawns them.
        for (u32 k = 0, n = o.Emitters(); k < n; k++)
            for (u32 s = 0; s < 8; s++) o.AtEmitter(f.Word(e + 0x98) + k * 0xC8, f.Word(f.Word(e + 0x98) + k * 0xC8 + 0x68 + s * 4));
        const u32 holder = f.Word(e + 0xA4);
        if (holder && f.Word(holder)) o.Start(f.Word(holder));
    }
}
#endif
