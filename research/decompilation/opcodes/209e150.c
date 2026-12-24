
void FUN_0219e150(long param_1,uint param_2)

{
  short sVar1;
  undefined1 auVar2 [16];
  uint uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined1 auStack_18 [16];
  
  auStack_18 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  sVar1 = *(short *)(auStack_18 + (ulong)(~(param_2 >> 0x15) & 7) * 2);
  uVar3 = (int)sVar1 >> 0x1f;
  uVar6 = (int)sVar1 ^ uVar3;
  uVar4 = 0;
  if (sVar1 != -0x8000) {
    uVar4 = uVar3;
  }
  uVar5 = 0xffff0000;
  if (uVar6 == uVar4) {
    uVar5 = 0x7fffffff;
  }
  if ((sVar1 != -0x8000) && (uVar6 != uVar4)) {
    uVar4 = LZCOUNT(uVar6 - uVar3);
    uVar5 = ((uint)*(ushort *)
                    (param_1 + 0x3460 +
                    (ulong)(uVar4 & 1 | (uVar6 - uVar3 << (uVar4 & 0x1f)) >> 0x16 & 0x1fe) * 2) <<
             0xe | 0x40000000) >> ((byte)(uVar4 >> 1) ^ 0xf) ^ uVar3;
  }
  auVar2 = vpshufb_avx(auStack_18,
                       *(undefined1 (*) [16])
                        (param_1 + 0x4060 + (ulong)((param_2 >> 0x15 & 0xf) << 4)));
  *(undefined1 *)(param_1 + 0x86fa) = 0;
  *(short *)(param_1 + 0x86f2) = (short)(uVar5 >> 0x10);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar2;
  *(short *)((ulong)(~param_2 >> 10 & 0xe) + param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) =
       (short)uVar5;
  return;
}

