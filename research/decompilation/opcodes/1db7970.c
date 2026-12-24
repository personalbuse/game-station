
void FUN_01eb7970(long param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  uint uVar3;
  ulong uVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uStack_40;
  undefined1 uStack_38;
  char cStack_37;
  
  uVar6 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  uVar3 = (uint)uVar6 & 7;
  uVar4 = (ulong)(uVar3 * 8);
  uVar5 = 0;
  if (uVar3 != 7) {
    uVar5 = -0x100L << uVar4;
  }
  if (((uint)uVar6 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar6 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_40,param_1,uVar6,1);
      if (cStack_37 != '\0') {
        return;
      }
      goto LAB_01eb7a10;
    }
    uVar6 = uVar6 | 0xa0000000;
  }
  uStack_40 = (ulong)((uint)uVar6 & 0x1fffffff);
  uStack_38 = (uVar6 & 0x20000000) == 0;
LAB_01eb7a10:
  uVar1 = func_0x01e836a0(param_1,uStack_40 & 0xfffffffffffffff8,8,uStack_38,uVar6);
  uVar2 = func_0x01e836a0(param_1,uStack_40 & 0xfffffffffffffff8 | 4,8,uStack_38,uVar6);
  uVar6 = (ulong)(param_2 >> 0xd & 0xf8);
  *(ulong *)(param_1 + 0x48b80 + uVar6) =
       CONCAT44(uVar1,uVar2) >> (uVar4 ^ 0x38) | uVar5 & *(ulong *)(param_1 + 0x48b80 + uVar6);
  return;
}

