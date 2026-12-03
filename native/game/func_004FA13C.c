/* USA 004FA13C (EU 004FA114): hit-direction wrapper for a hit record q:
 *   004FA174(pos, q, 16, q->+0x20 (u8), &q->+0x14 (Vec3), q->+0x21 (s8), q->+0x38 >> 28)
 * On the ARM 004FA174 takes seven arguments: r0..r3 and three stack words; r3 is unused there and
 * the attacker position is the first stack word (EU 004FA170 ldr r5, [sp, #0x68]). The port's
 * 004FA174 (native/compilefix) and its converted callers (004F8EA8, 004FBF58, 004FC244) use a
 * six-argument form with the position fourth - consistent among themselves. The hand-converted
 * C++ of this wrapper (decomp/src/src/work7/gpt20) passed the true seven, so the port's 004FA174
 * took q's kind byte (9) as the position pointer and crashed in 00115C70 (a boss room, README
 * A22). Now the port's six-argument form, as 004FBF58 calls it. The Vec3 result is published by
 * 004FA174 in albw_s012 and passes through. */
#include "ghidra_types.h"

extern float func_004FA174(float *param_1, int param_2, int param_3, float *param_4, int param_5, int param_6);

float func_004FA13C(float *param_1, int param_2)
{
    return func_004FA174(param_1, param_2, 0x10, (float *)(param_2 + 0x14), (int)*(signed char *)(param_2 + 0x21),
                         (int)(*(uint *)(param_2 + 0x38) >> 0x1c));
}
