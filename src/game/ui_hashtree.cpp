#include <string.h>
#include <stdint.h>
#include "types.h"
#include "revolution.h"
#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include "engine/rend.h"
#include "game/fp_convert.h"
#include "game/part.h"
#include "engine/math.h"
extern "C" {
#include "game/script_callbacks.h"
}

extern "C" {
void     UIDebugLog(const char* fmt, ...);                       // 0x8018D370
}

extern const char lbl_80381450[];    // 0x80381450 (log string)

typedef void (*TreeCallback)(void*, void*);

extern "C" {
extern const char lbl_803816F8[];   // 0x803816F8 (log message)

extern const char lbl_80381530[];                             // 0x80381530 (string)

extern const char lbl_80381560[];                             // 0x80381560 (string)

typedef void (*TreeCb)(void* a, void* b);

// Post-order walk of a binary tree (children at +0xC and +0x10, payload words at +0 and +4):
// left subtree, right subtree, then cb(node[0], node[4]). A NULL callback only logs.
static void TreeWalk(u8* node, TreeCb cb) {
    u8* left = *(u8**)(node + 0xC);
    if (left != NULL) {
        if (cb == NULL) UIDebugLog(lbl_803816F8);
        else TreeWalk(left, cb);
    }
    u8* right = *(u8**)(node + 0x10);
    if (right != NULL) {
        if (cb == NULL) UIDebugLog(lbl_803816F8);
        else TreeWalk(right, cb);
    }
    cb(*(void**)(node + 0), *(void**)(node + 4));
}
}

extern "C" {
// 0x8018E0CC
// UIHashTree insert: node (+0 key, +8 parent, +0xC left, +0x10 right); tree has root/min/max at +0/+4/+8.
// Returns 0 ok, -1 duplicate key, -2 null tree.
s32 UIHashTree_InsertNode(u8* tree, u8* node) {
    s32 wentLeft = 0;
    s32 wentRight = 0;
    s32 placed = 0;
    if (tree == NULL) {
        UIDebugLog(lbl_80381530, node);  // r4 left over (node)
        return -2;
    }
    u8* cur = *(u8**)(tree + 0x0);
    if (cur == NULL) {
        *(u8**)(tree + 0x0) = node;
        *(u8**)(tree + 0x4) = node;
        *(u8**)(tree + 0x8) = node;
        *(u8**)(node + 0x8) = NULL;
        *(u8**)(node + 0xc) = NULL;
        *(u8**)(node + 0x10) = NULL;
        return 0;
    }
    u32 key = *(u32*)(node + 0x0);
    while (!placed) {
        u32 k = *(u32*)(cur + 0x0);
        if (key < k) {
            u8* l = *(u8**)(cur + 0xc);
            wentLeft = 1;
            if (l != NULL) {
                cur = l;
            } else {
                *(u8**)(cur + 0xc) = node;
                placed = 1;
                *(u8**)(node + 0x8) = cur;
            }
        } else if (key > k) {
            u8* r = *(u8**)(cur + 0x10);
            wentRight = 1;
            if (r != NULL) {
                cur = r;
            } else {
                *(u8**)(cur + 0x10) = node;
                placed = 1;
                *(u8**)(node + 0x8) = cur;
            }
        } else {
            UIDebugLog(lbl_80381560, node);  // r4 left over (node)
            return -1;
        }
    }
    *(u8**)(node + 0xc) = NULL;
    *(u8**)(node + 0x10) = NULL;
    if (wentLeft != 0 && wentRight == 0) {
        *(u8**)(tree + 0x4) = node;   // new minimum
    } else if (wentRight != 0 && wentLeft == 0) {
        *(u8**)(tree + 0x8) = node;   // new maximum
    }
    return 0;
}

// 0x8018E2F4
// Runs cb over every node of the tree whose root pointer is at table+0 (children first). Returns -2
// (and logs) if the table, its root or the callback is NULL, else 0.
s32 UIHashTree_ForEach(void* table, void* cb) {
    u8* root = *(u8**)table;
    if (cb == NULL || root == NULL) {
        UIDebugLog(lbl_803816F8);
        return -2;
    }
    TreeWalk(root, (TreeCb)cb);
    return 0;
}

// 0x8018E808
// Binary-tree lookup of key arg1 in the tree at arg0 (root at +0, bounds records at +4 and +8, children at node+0xC/+0x10); NULL if absent.
u8* UIHashTree_FindNode(u8* arg0, u32 arg1) {
    u8* node;
    u32 key;

    if (arg0 == NULL || (node = *(u8**)arg0) == NULL) {
        UIDebugLog(lbl_80381450, arg1);
        return NULL;
    }
    if (arg1 < *(u32*)(*(u8**)(arg0 + 0x4))) {
        return NULL;
    }
    if (arg1 > *(u32*)(*(u8**)(arg0 + 0x8))) {
        return NULL;
    }
    for (;;) {
        key = *(u32*)node;
        if (arg1 == key) {
            return node;
        }
        node = (arg1 < key) ? *(u8**)(node + 0xC) : *(u8**)(node + 0x10);
        if (node == NULL) {
            return NULL;
        }
    }
}

// 0x8018E8D8
// Table lookup by hash: returns the +4 field of the entry found by UIHashTree_FindNode, or NULL (also
// when the table is empty or NULL).
void* UIHashTree_Find(void* table, u32 hash) {
    if (table == NULL || *(s32*)table == 0) {
        return NULL;
    }
    u8* entry = UIHashTree_FindNode((u8*)table, hash);
    if (entry != NULL) {
        return *(void**)(entry + 0x4);
    }
    return NULL;
}

// 0x8018E928
// Post-order walk of a binary tree (children at +0xC and +0x10): calls cb(node[0], node[4]) for
// each node after its children. Returns -2 (after logging) if node or cb is NULL, else 0.
s32 UIHashTree_WalkPostOrder(u8* node, TreeCallback cb) {
    u8* left;
    u8* right;

    if (cb == NULL || node == NULL) {
        UIDebugLog(lbl_803816F8);
        return -2;
    }
    left = *(u8**)(node + 0xC);
    if (left != NULL) {
        UIHashTree_WalkPostOrder(left, cb);
    }
    right = *(u8**)(node + 0x10);
    if (right != NULL) {
        UIHashTree_WalkPostOrder(right, cb);
    }
    cb(*(void**)(node + 0x0), *(void**)(node + 0x4));
    return 0;
}
}
