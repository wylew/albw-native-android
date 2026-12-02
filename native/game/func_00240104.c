/* USA 00240104: MojRupeePaint (painted wall rupee) frame update: runs the state, advances the
 * animation, requests collisions with group 14 (painting Link, mask 0x4000), then places its
 * collider at the rupee's position + half its height along the wall's up axis.
 * PORT fix (wall rupees not collected by painting Link): Ghidra sized the stack matrix
 * afStackY_34 as 7 floats; 004D7E0C writes a full 3x3 rotation (9 floats) and 00115CE4 reads 9.
 * Compiled as C the last two entries overran into the neighbouring locals (the offset vector),
 * so the collider landed in the wrong place and never met painting Link's collider, so the
 * pickup callback 002402C4 never ran. Second fix, same symptom: the offset vector was three
 * separate locals (fStackY_40 / _3c / _38, adjacent on the ARM stack) passed to the vec3 helpers as
 * &fStackY_40, so the rotate (00115CE4) and the add of the rupee's position (00115C54) only reached
 * x: the collider sat at (garbage, 0.15, 0) - seen on the RP5. Now one float[3].
 * Otherwise the converted text. */
#include "ghidra_types.h"

extern int func_00115C54(float *param_1,float *param_2,float *param_3);
extern int func_00115CE4(float *param_1,float *param_2,float *param_3);
extern int func_0014E2A0(int param_1,undefined4 param_2,undefined4 param_3,uint param_4,undefined4 param_5 ,int param_6);
extern int func_00168E9C(int *param_1,int param_2,int *param_3);
extern int func_00169A80(int *param_1,undefined4 param_2,undefined4 param_3,int *param_4);
extern int func_00352210(int param_1,uint param_2,float fparam_0);
extern int func_004356B4(int *param_1);
extern int func_004CEAF0(int param_1);
extern int func_004CF478(int param_1,int param_2);
extern void func_004D7E0C(float *param_1,uint param_2,uint param_3);
extern int func_004D7EB0(float *param_1,uint param_2,uint param_3,float *param_4);
extern float fRam002402b0;
extern float fRam002402b4;

// USA 00240104 <- EU 00240104 (Ghidra, non-matching)
// GLOBAL UNK_002402b0 float
// GLOBAL UNK_002402b4 float

undefined4 func_00240104(int param_1)

{
  uint uVar1;
  int iVar2;
  code *pcVar3;
  undefined4 extraout_r1;
  float *pfVar4;
  uint in_fpscr;
  float fparam_0;
  float fStackY_v[3];   /* PORT: one vec3 (was three separate locals passed as &fStackY_40) */
#define fStackY_40 fStackY_v[0]
#define fStackY_3c fStackY_v[1]
#define fStackY_38 fStackY_v[2]
  float afStackY_34 [12];   /* PORT: a 3x3 rotation matrix (004D7E0C writes 9 floats, 00115CE4 reads 9); was [7] */
  
  uVar1 = *(uint *)(*(int *)(param_1 + 0x428) + *(char *)(param_1 + 0x410) * 8 + 4);
  pcVar3 = *(code **)(*(int *)(param_1 + 0x428) + *(char *)(param_1 + 0x410) * 8);
  if ((uVar1 & 1) != 0) {
    pcVar3 = *(code **)(pcVar3 + *(int *)(*(int *)(param_1 + 0x420) + ((int)uVar1 >> 1)));
  }
  (*pcVar3)((int)(*(int *)(param_1 + 0x420)) + ((int)uVar1 >> 1));
  iVar2 = *(int *)(param_1 + 0x40c) + 1;
  *(int *)(param_1 + 0x40c) = iVar2;
  if (*(int *)(param_1 + 0x41c) != 0) {
    fparam_0 = (float)VectorUnsignedToFloat(iVar2,(byte)(in_fpscr >> 0x15) & 3);
    func_00352210(*(int *)(param_1 + 0x41c),1,fparam_0);
  }
  func_0014E2A0(param_1,*(undefined4 *)(param_1 + 0x434),param_1 + 0x49c,0x4000,0,0);
  iVar2 = *(int *)(param_1 + 0x430);
  pfVar4 = (float *)(param_1 + 0x3d0);
  *(uint *)(iVar2 + 0x164) = *(uint *)(iVar2 + 0x164) | 0x40000000;
  uVar1 = *(uint *)(param_1 + 1000);
  func_004D7EB0((float *)(iVar2 + 0x80),*(uint *)(param_1 + 0x20),uVar1,pfVar4);
  func_00169A80(*(int **)(param_1 + 0x4b0),extraout_r1,uVar1,(int *)pfVar4);
  func_00168E9C(*(int **)(param_1 + 0x4b0),*(int *)(param_1 + 0x430),(int *)0x0);
  func_004CEAF0(*(int *)(param_1 + 0x430));
  if (*(char *)(param_1 + 0x410) != '\0') {
    return func_004CF478(*(int *)(param_1 + 0x430),0);
  }
  func_004CF478(*(int *)(param_1 + 0x430),1);
  fStackY_3c = *(float *)(*(int *)(param_1 + 0x434) + 0x58) * fRam002402b0;
  fStackY_40 = fRam002402b4;
  fStackY_38 = fRam002402b4;
  func_004D7E0C(afStackY_34,*(uint *)(param_1 + 0x20),*(uint *)(param_1 + 1000));
  func_00115CE4(&fStackY_40,afStackY_34,&fStackY_40);
  func_00115C54(&fStackY_40,&fStackY_40,(float *)(param_1 + 0x3d0));
  iVar2 = *(int *)(param_1 + 0x434);
  *(float *)(iVar2 + 4) = fStackY_40;
  *(float *)(iVar2 + 8) = fStackY_3c;
  *(float *)(iVar2 + 0xc) = fStackY_38;
  return func_004356B4(*(int **)(param_1 + 0x434));
}

