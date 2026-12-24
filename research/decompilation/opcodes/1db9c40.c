
void FUN_01eb9c40(long param_1,uint param_2)

{
  undefined8 uVar1;
  uint **ppuVar2;
  undefined *puVar3;
  ulong uVar4;
  uint uStack_34;
  uint *puStack_30;
  undefined8 uStack_28;
  
  uVar4 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((((uint)uVar4 & 0xc0000000) != 0x80000000) &&
      ((uVar4 & 0xffffffff00000000) != 0x9000000000000000)) &&
     (func_0x0205ff30(&puStack_30,param_1,uVar4,1), uStack_28._1_1_ != '\0')) {
    return;
  }
  uStack_34 = param_2 >> 0x10 & 0x1f;
  if (uStack_34 < 0x1a) {
                    /* WARNING: Could not recover jumptable at 0x01eb9d18. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (*(code *)(&UNK_006850f0 + *(int *)(&UNK_006850f0 + (ulong)uStack_34 * 4)))();
    return;
  }
  puStack_30 = &uStack_34;
  puVar3 = &UNK_0035a56a;
  ppuVar2 = &puStack_30;
  uStack_28 = PTR_DAT_0415c400;
  (*(code *)PTR_DAT_0415a6f0)(&UNK_0035a56a,ppuVar2,&UNK_04005df8);
  if (SCARRY8((long)(short)ppuVar2,
              *(long *)(puVar3 + (ulong)((uint)((ulong)ppuVar2 >> 0x12) & 0xf8) + 0x48b80))) {
    *(ulong *)(puVar3 + 0x4a940) = (ulong)(byte)puVar3[0x4a941] * 0x100 + 0x30;
    uVar4 = *(ulong *)(puVar3 + 0x4a938);
    if ((uVar4 & 2) == 0) {
      *(long *)(puVar3 + 0x4a948) = *(long *)(puVar3 + 0x48d90);
      if (((byte)puVar3[0x48d88] < 9) && ((0x118U >> ((byte)puVar3[0x48d88] & 0x1f) & 1) != 0)) {
        *(ulong *)(puVar3 + 0x4a940) = (ulong)(byte)puVar3[0x4a941] * 0x100 | 0x80000030;
        *(long *)(puVar3 + 0x4a948) = *(long *)(puVar3 + 0x48d90) + -4;
      }
    }
    *(ulong *)(puVar3 + 0x4a938) = uVar4 | 2;
    uVar1 = 0xffffffffbfc00380;
    if ((uVar4 & 0x400000) == 0) {
      uVar1 = 0xffffffff80000180;
    }
    *(undefined8 *)(puVar3 + 0x48d90) = uVar1;
    puVar3[0x48d88] = 6;
    *(long *)(puVar3 + 0x4a920) = *(long *)(puVar3 + 0x4a920) + 2;
    return;
  }
  *(long *)(puVar3 + (ulong)((uint)ppuVar2 >> 0xd & 0xf8) + 0x48b80) =
       (long)(short)ppuVar2 +
       *(long *)(puVar3 + (ulong)((uint)((ulong)ppuVar2 >> 0x12) & 0xf8) + 0x48b80);
  return;
}

