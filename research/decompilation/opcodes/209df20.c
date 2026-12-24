
void FUN_0219df20(long param_1,uint param_2)

{
  ulong uVar1;
  undefined1 auStack_18 [16];
  
  auStack_18 = vpshufb_avx(*(undefined1 (*) [16])
                            (param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0)),
                           *(undefined1 (*) [16])
                            (param_1 + 0x4060 + (ulong)(param_2 >> 0x11 & 0xf0)));
  uVar1 = (ulong)(~param_2 >> 10 & 0xe);
  *(undefined2 *)(uVar1 + (ulong)(param_2 >> 2 & 0x1f0) + param_1 + 0x3860) =
       *(undefined2 *)(auStack_18 + uVar1);
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auStack_18;
  return;
}

