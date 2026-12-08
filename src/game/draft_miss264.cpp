// Text layout/quad builder (FontDrawText), trail/ribbon update (Trail_Update) and the
// line-vs-line closest-point squared distance (SegmentSegmentDistSq).
#include <math.h>

#include "types.h"
#include "engine/math.h"
#include "engine/engine.h"

extern "C" {

}

extern "C" {

// 0x801BFE38
// Squared distance between the lines P0 + s*D0 (P0 = arg0, D0 = arg1) and P1 + t*D1 (P1 = arg2,
// D1 = arg3), clamped to s,t in [0,1] (segments; Eberly's closest-points case analysis). The
// segment parameters of the closest points go to *arg4 (s) and *arg5 (t) when non-NULL.
f32 SegmentSegmentDistSq(u8* arg0, f32* arg1, u8* arg2, u8* arg3, f32* arg4, f32* arg5) {
    const f32 kTol = 0.000001f;   // lbl_805F9598
    f32 D0x = arg1[0], D0y = arg1[1], D0z = arg1[2];
    f32 D1x = *(f32*)(arg3 + 0), D1y = *(f32*)(arg3 + 4), D1z = *(f32*)(arg3 + 8);
    f32 dx = *(f32*)(arg0 + 0) - *(f32*)(arg2 + 0);
    f32 dy = *(f32*)(arg0 + 4) - *(f32*)(arg2 + 4);
    f32 dz = *(f32*)(arg0 + 8) - *(f32*)(arg2 + 8);

    f32 a = D0z * D0z + (D0x * D0x + D0y * D0y);          // D0.D0
    f32 b = -(D0z * D1z + (D0x * D1x + D0y * D1y));       // -D0.D1
    f32 c = D1z * D1z + (D1x * D1x + D1y * D1y);          // D1.D1
    f32 d = dz * D0z + (dx * D0x + dy * D0y);             // diff.D0
    f32 e = -(dz * D1z + (dx * D1x + dy * D1y));          // -diff.D1
    f32 f = dz * dz + (dx * dx + dy * dy);                // diff.diff
    f32 det = fabsf(a * c - b * b);
    f32 s = 0.0f;
    f32 t = 0.0f;
    f32 q, nq;

    if (det >= kTol) {
        f32 sn = b * e - c * d;
        f32 tn = b * d - a * e;
        if (sn >= 0.0f) {
            if (sn <= det) {
                if (tn >= 0.0f) {
                    if (tn <= det) {
                        // interior
                        f32 inv = 1.0f / det;
                        s = sn * inv;
                        t = tn * inv;
                        f += (s * ((2.0f * d) + ((a * s) + (b * t)))) + (t * ((2.0f * e) + ((b * s) + (c * t))));
                    } else {
                        // t > 1 edge
                        q = b + d;
                        t = 1.0f;
                        if (q >= 0.0f) {
                            s = 0.0f;
                            f += c + (2.0f * e);
                        } else {
                            nq = -q;
                            if (nq >= a) {
                                s = 1.0f;
                                f = f + (a + c) + (2.0f * (e + q));
                            } else {
                                s = nq / a;
                                f += (2.0f * e) + (c + (q * s));
                            }
                        }
                    }
                } else {
                    // t < 0 edge
                    t = 0.0f;
                    if (d >= 0.0f) {
                        s = 0.0f;
                    } else {
                        nq = -d;
                        if (nq >= a) {
                            s = 1.0f;
                            f += a + (2.0f * d);
                        } else {
                            s = nq / a;
                            f += d * s;
                        }
                    }
                }
            } else {
                // s > 1
                if (tn >= 0.0f) {
                    if (tn <= det) {
                        q = b + e;
                        s = 1.0f;
                        if (q >= 0.0f) {
                            t = 0.0f;
                            f += a + (2.0f * d);
                        } else {
                            nq = -q;
                            if (nq >= c) {
                                t = 1.0f;
                                f = f + (a + c) + (2.0f * (d + q));
                            } else {
                                t = nq / c;
                                f += (2.0f * d) + (a + (q * t));
                            }
                        }
                    } else {
                        q = b + d;
                        nq = -q;
                        if (nq <= a) {
                            t = 1.0f;
                            if (q >= 0.0f) {
                                s = 0.0f;
                                f += c + (2.0f * e);
                            } else {
                                s = nq / a;
                                f += (2.0f * e) + (c + (q * s));
                            }
                        } else {
                            q = b + e;
                            s = 1.0f;
                            if (q >= 0.0f) {
                                t = 0.0f;
                                f += a + (2.0f * d);
                            } else {
                                nq = -q;
                                if (nq >= c) {
                                    t = 1.0f;
                                    f = f + (a + c) + (2.0f * (d + q));
                                } else {
                                    t = nq / c;
                                    f += (2.0f * d) + (a + (q * t));
                                }
                            }
                        }
                    }
                } else {
                    nq = -d;
                    if (nq < a) {
                        t = 0.0f;
                        if (d >= 0.0f) {
                            s = 0.0f;
                        } else {
                            s = nq / a;
                            f += d * s;
                        }
                    } else {
                        q = b + e;
                        s = 1.0f;
                        if (q >= 0.0f) {
                            t = 0.0f;
                            f += a + (2.0f * d);
                        } else {
                            nq = -q;
                            if (nq >= c) {
                                t = 1.0f;
                                f = f + (a + c) + (2.0f * (d + q));
                            } else {
                                t = nq / c;
                                f += (2.0f * d) + (a + (q * t));
                            }
                        }
                    }
                }
            }
        } else {
            // s < 0
            if (tn >= 0.0f) {
                if (tn <= det) {
                    s = 0.0f;
                    if (e >= 0.0f) {
                        t = 0.0f;
                    } else {
                        nq = -e;
                        if (nq >= c) {
                            t = 1.0f;
                            f += c + (2.0f * e);
                        } else {
                            t = nq / c;
                            f += e * t;
                        }
                    }
                } else {
                    q = b + d;
                    if (q < 0.0f) {
                        nq = -q;
                        t = 1.0f;
                        if (nq >= a) {
                            s = 1.0f;
                            f = f + (a + c) + (2.0f * (e + q));
                        } else {
                            s = nq / a;
                            f += (2.0f * e) + (c + (q * s));
                        }
                    } else {
                        s = 0.0f;
                        if (e >= 0.0f) {
                            t = 0.0f;
                        } else {
                            nq = -e;
                            if (nq >= c) {
                                t = 1.0f;
                                f += c + (2.0f * e);
                            } else {
                                t = nq / c;
                                f += e * t;
                            }
                        }
                    }
                }
            } else {
                if (d < 0.0f) {
                    nq = -d;
                    t = 0.0f;
                    if (nq >= a) {
                        s = 1.0f;
                        f += a + (2.0f * d);
                    } else {
                        s = nq / a;
                        f += d * s;
                    }
                } else {
                    s = 0.0f;
                    if (e >= 0.0f) {
                        t = 0.0f;
                    } else {
                        nq = -e;
                        if (nq >= c) {
                            t = 1.0f;
                            f += c + (2.0f * e);
                        } else {
                            t = nq / c;
                            f += e * t;
                        }
                    }
                }
            }
        }
    } else {
        // (nearly) parallel lines
        t = 0.0f;
        if (b > 0.0f) {
            if (d >= 0.0f) {
                s = 0.0f;
            } else {
                nq = -d;
                if (nq <= a) {
                    s = nq / a;
                    f += d * s;
                } else {
                    s = 1.0f;
                    f32 qa = a + d;
                    nq = -qa;
                    if (nq >= b) {
                        t = 1.0f;
                        f = f + (a + c) + (2.0f * (e + (b + d)));
                    } else {
                        t = nq / b;
                        f = (f + (a + (2.0f * d))) + (t * ((c * t) + (2.0f * (b + e))));
                    }
                }
            }
        } else {
            nq = -d;
            if (nq >= a) {
                s = 1.0f;
                f += a + (2.0f * d);
            } else if (d <= 0.0f) {
                s = nq / a;
                f += d * s;
            } else {
                s = 0.0f;
                if (d >= -b) {
                    t = 1.0f;
                    f += c + (2.0f * e);
                } else {
                    t = nq / b;
                    f += t * ((2.0f * e) + (c * t));
                }
            }
        }
    }

    if (arg4 != NULL) *arg4 = s;
    if (arg5 != NULL) *arg5 = t;
    return fabsf(f);
}

}  // extern "C"
