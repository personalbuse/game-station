
void FUN_0219f100(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auStack_18 [16];
  
  auStack_18 = *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  auVar1 = vpshufb_avx(auStack_18,
                       *(undefined1 (*) [16])
                        (param_1 + 0x4060 + (ulong)((param_2 >> 0x15 & 0xf) << 4)));
  *(undefined1 (*) [16])(param_1 + 0x46b0) = auVar1;
  *(undefined1 *)(param_1 + 0x86fa) = 1;
  *(undefined2 *)(param_1 + 0x86f0) =
       *(undefined2 *)(auStack_18 + (ulong)(~(param_2 >> 0x15) & 7) * 2);
  *(undefined2 *)((ulong)(~param_2 >> 10 & 0xe) + (ulong)(param_2 >> 2 & 0x1f0) + param_1 + 0x3860)
       = *(undefined2 *)(param_1 + 0x86f2);
  return;
}

