
void FUN_0219f730(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  uint uVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  int iVar6;
  uint uVar7;
  undefined1 auStack_28 [16];
  undefined1 auStack_18 [16];
  
  uVar2 = param_2 >> 0x15;
  auStack_18 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  if (*(char *)(param_1 + 0x86fa) == '\0') {
    uVar5 = (uint)*(short *)(auStack_18 + (ulong)(~uVar2 & 7) * 2);
  }
  else {
    auStack_28 = auStack_18;
    uVar5 = (uint)*(ushort *)(auStack_28 + (ulong)(~uVar2 & 7) * 2) |
            *(int *)(param_1 + 0x86f0) << 0x10;
  }
  uVar3 = (int)uVar5 >> 0x1f;
  uVar7 = 0;
  if (-0x8000 < (int)uVar5) {
    uVar7 = uVar3;
  }
  uVar4 = 0x7fffffff;
  iVar6 = (uVar3 ^ uVar5) - uVar7;
  if ((iVar6 != 0) && (uVar4 = 0xffff0000, uVar5 != 0xffff8000)) {
    uVar5 = LZCOUNT(iVar6);
    uVar4 = ((uint)*(ushort *)
                    (param_1 + 0x3460 +
                    (ulong)(uVar5 & 1 | (uint)(iVar6 << (uVar5 & 0x1f)) >> 0x16 & 0x1fe) * 2) << 0xe
            | 0x40000000) >> ((byte)(uVar5 >> 1) ^ 0xf) ^ uVar3;
  }
  auVar1 = vpshufb_avx(auStack_18,
                       *(undefined1 (*) [16])(param_1 + 0x4060 + (ulong)((uVar2 & 0xf) << 4)));
  *(undefined1 *)(param_1 + 0x86fa) = 0;
  *(short *)(param_1 + 0x86f2) = (short)(uVar4 >> 0x10);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(short *)((ulong)(~param_2 >> 10 & 0xe) + param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) =
       (short)uVar4;
  return;
}

