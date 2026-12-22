// Misc functions: RandomU32 (Mersenne Twister), PlaySound, music selection, UI/effect helpers.
#include "types.h"
#include "game/fp_convert.h"
#include "engine/rend.h"

extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {

void* fn_801DA798(void* p);                                       // 0x801DA798
u8*   fn_8018C39C(u8* p, s32 idx);                                // 0x8018C39C

void* EventPost(s32 id, void* sender);                            // 0x801F3918
void  BufferFree(void* p);                                        // 0x801D4980
u32   Crc32Update(s32 seed, void* data, u32 len);                 // 0x80143974
void  fn_801F5E48(void* a, s32 b);                                // 0x801F5E48
void  fn_801F5E4C(void* a, s32 b);                                // 0x801F5E4C
s32   fn_801F5A90(u8* pkt);                                       // 0x801F5A90
u32   NetPacketBuf_BytesFree(u8* pkt);                                       // 0x801F5B94
u8*   NetPacketBuf_TakeRest(u8* pkt);                                       // 0x801F5BA0
void* memcpy(void* d, const void* s, size_t n);
extern u8   gScriptFuncs[];         // 0x80484230 (0xC bytes each: type, fn, hash)
extern u8   gPacketRing[];         // 0x804DD568 (packet ring: +8 head, +0xC tail, +0x10 size)
extern u8   gNetOutgoingStream[];         // 0x804FB5A8 (pending receive queue)
extern u8   gNetIncomingStream[];         // 0x804FB5C4 (pending message)
extern u8   gNetPacketLock[];         // 0x804FB5E0 (lock)
extern s32  gEventPacketSizes[];         // 0x80386064 (thresholds)
extern u8*  gNetCurrentPacket;           // 0x805FB95C (current packet)
extern void* gNetDriver;          // 0x805FB964 (link object)
extern u32  gNetEmptyPacketsSkipped;           // 0x805FB96C (retry counter)
extern s32  gNetActive;           // 0x805FB970
extern s32  gNetEnabled;           // 0x805FB974
extern s32  gNetThrottled;           // 0x805FB994
extern f32  gNetTime;           // 0x805FB99C
extern s32  gLockDepth;           // 0x805FB9D8 (lock depth)
extern s32  gNetSendSequence;           // 0x805F97F8

extern u8   gRendThreadState[];         // 0x805FB594 (render thread state)

}

typedef void* (*ObjGetFn)(u8* obj);

extern "C" {

extern "C" {

}

// 0x801B55F4
// Writes the object's 3x4 world transform to out. With a parent index (!= -1) and a valid parent
// entry, the object's matrix is concatenated with the parent matrix; otherwise copied as is.
void Entity_GetBoneMatrix(u8* obj, f32* out, s32 idx) {
    if ((*(ObjGetFn*)(*(u8**)obj + 0x10))(obj) == NULL) return;
    f32* a = (f32*)fn_801DA798((*(ObjGetFn*)(*(u8**)obj + 0xc))(obj));
    if (idx != -1) {
        f32* b = (f32*)fn_8018C39C((u8*)(*(ObjGetFn*)(*(u8**)obj + 0x10))(obj), idx);
        if (b != NULL) {
            f32 o0 = (a[6] * b[2]) + ((a[0] * b[0]) + (a[3] * b[1]));
            f32 o1 = (a[7] * b[2]) + ((a[1] * b[0]) + (a[4] * b[1]));
            f32 o2 = (a[8] * b[2]) + ((a[2] * b[0]) + (a[5] * b[1]));
            f32 o3 = (a[6] * b[5]) + ((a[0] * b[3]) + (a[3] * b[4]));
            f32 o4 = (a[7] * b[5]) + ((a[1] * b[3]) + (a[4] * b[4]));
            f32 o5 = (a[8] * b[5]) + ((a[2] * b[3]) + (a[5] * b[4]));
            f32 o6 = (a[6] * b[8]) + ((a[0] * b[6]) + (a[3] * b[7]));
            f32 o7 = (a[7] * b[8]) + ((a[1] * b[6]) + (a[4] * b[7]));
            f32 o8 = (a[8] * b[8]) + ((a[2] * b[6]) + (a[5] * b[7]));
            f32 o9 = a[9] + ((a[6] * b[11]) + ((a[0] * b[9]) + (a[3] * b[10])));
            f32 o10 = a[10] + ((a[7] * b[11]) + ((a[1] * b[9]) + (a[4] * b[10])));
            f32 o11 = a[11] + ((a[8] * b[11]) + ((a[2] * b[9]) + (a[5] * b[10])));
            out[0] = o0;
            out[1] = o1;
            out[2] = o2;
            out[3] = o3;
            out[4] = o4;
            out[5] = o5;
            out[6] = o6;
            out[7] = o7;
            out[8] = o8;
            out[9] = o9;
            out[10] = o10;
            out[11] = o11;
            return;
        }
    }
    for (s32 i = 0; i < 12; i++) out[i] = a[i];
}

typedef s32 (*LinkQueryFn)(void* obj);
typedef void (*MsgFn)(void* data, u8* entry);

// Steps the packet ring's tail back by one slot (or resets it when empty).
static void PacketRingStepBack(void) {
    s32 tail = *(s32*)(gPacketRing + 0xc);
    if (tail == *(s32*)(gPacketRing + 0x8)) {
        *(s32*)(gPacketRing + 0xc) = -1;
        *(s32*)(gPacketRing + 0x8) = -1;
    } else {
        s32 v = tail - 1;
        if (v < 0) v = *(s32*)(gPacketRing + 0x10) - 1;
        *(s32*)(gPacketRing + 0xc) = v;
    }
}

// 0x801F3BB8
// Processes the current network packet under the packet lock: drops it if the link is down,
// otherwise feeds pending queue data into it, completes a pending message, and either retries
// (type 0x18 packets, up to 30 times) or finalises it with a checksum.
void Net_SubmitCurrentPacket(void) {
    if (gNetCurrentPacket == NULL) return;
    if (gLockDepth == 0) fn_801F5E4C(gNetPacketLock, 2);
    gLockDepth += 1;
    if (gNetActive == 0 || (*(LinkQueryFn*)(*(u8**)gNetDriver + 0x34))(gNetDriver) == 0 ||
        gNetEnabled == 0) {
        PacketRingStepBack();
        gNetCurrentPacket = NULL;
        gLockDepth -= 1;
        if (gLockDepth == 0) fn_801F5E48(gNetPacketLock, 2);
        return;
    }
    if (*(s32*)(gNetOutgoingStream + 0) != 0 && *(s32*)(gNetOutgoingStream + 4) != 0 && gNetThrottled == 0) {
        s32 limit = gEventPacketSizes[0x10];
        if (NetPacketBuf_BytesFree(gNetCurrentPacket) > (u32)limit) {
            u8* ev = (u8*)EventPost(0x6f, NULL);
            s32 n = (s32)NetPacketBuf_BytesFree(gNetCurrentPacket);
            u8* dst = NetPacketBuf_TakeRest(gNetCurrentPacket);
            s32 cnt;
            if (*(s32*)(gNetOutgoingStream + 0) == 0) {
                cnt = 0;
            } else {
                u8* blk = *(u8**)(gNetOutgoingStream + 0xc);
                s32 pos = *(s32*)(gNetOutgoingStream + 0x8);
                cnt = *(s32*)(blk + 4) - pos;
                if (n < cnt) cnt = n;
                memcpy(dst, *(u8**)(blk + 8) + pos, (size_t)cnt);
                *(s32*)(gNetOutgoingStream + 0x8) = pos + cnt;
                if ((u32)(pos + cnt) == *(u32*)(*(u8**)(gNetOutgoingStream + 0xc) + 4)) {
                    *(s32*)(gNetOutgoingStream + 0x4) = 0;
                }
            }
            *(s32*)(ev + 4) = cnt;
        }
    }
    {
        s32 need = gEventPacketSizes[0xf];
        if (NetPacketBuf_BytesFree(gNetCurrentPacket) >= (u32)need) {
            u8* msg = gNetIncomingStream;
            if (*(s32*)(msg + 0) != 0 && *(s32*)(msg + 0x10) != 0) {
                if (EventPost(0x6e, NULL) != NULL) {
                    s32 id = *(s32*)(msg + 0x18);
                    if (id != -1) {
                        u8* e = gScriptFuncs + id * 0xc;
                        (*(MsgFn*)(e + 4))(*(void**)(msg + 0xc), e);
                    }
                    BufferFree(*(void**)(*(u8**)(gNetIncomingStream + 0xc) + 8));
                    BufferFree(*(void**)(gNetIncomingStream + 0xc));
                    *(void**)(gNetIncomingStream + 0xc) = NULL;
                    *(s32*)(gNetIncomingStream + 0) = 0;
                    *(s32*)(gNetIncomingStream + 0x10) = 0;
                }
            }
        }
    }
    if (gNetThrottled != 0) {
        s32 up = 0;
        if (gNetActive != 0 && gNetEnabled != 0 && gNetDriver != NULL &&
            (*(LinkQueryFn*)(*(u8**)gNetDriver + 0x34))(gNetDriver) != 0) {
            up = 1;
        }
        if (up == 0) gNetThrottled = 0;
    }
    if (gNetThrottled != 0 && NetPacketBuf_BytesFree(gNetCurrentPacket) > 0x64) {
        gLockDepth -= 1;
        if (gLockDepth == 0) fn_801F5E48(gNetPacketLock, 2);
        return;
    }
    u8* pkt = gNetCurrentPacket;
    if (*(u32*)(pkt + 0x10) == 0x18 && gNetEmptyPacketsSkipped < 0x1e) {
        PacketRingStepBack();
        gNetCurrentPacket = NULL;
        gNetEmptyPacketsSkipped += 1;
        gLockDepth -= 1;
        if (gLockDepth == 0) fn_801F5E48(gNetPacketLock, 2);
    } else {
        gNetEmptyPacketsSkipped = 0;
        gNetSendSequence += 1;
        *(f32*)(pkt + 0x8) = -1.0f;
        *(f32*)(gNetCurrentPacket + 0xc) = gNetTime;
        if (fn_801F5A90(gNetCurrentPacket) == 0) fn_801F5A90(gNetCurrentPacket);
        *(u32*)gNetCurrentPacket = Crc32Update(0, gNetCurrentPacket + 0x18, *(s32*)(gNetCurrentPacket + 0x10) - 0x18);
        gNetCurrentPacket = NULL;
        gLockDepth -= 1;
        if (gLockDepth == 0) fn_801F5E48(gNetPacketLock, 2);
    }
}

}  // extern "C"
