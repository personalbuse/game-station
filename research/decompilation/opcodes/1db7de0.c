
void FUN_01eb7de0(long param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  ulong uVar3;
  uint uVar4;
  ulong uVar5;
  uint uVar6;
  ulong uStack_38;
  undefined1 uStack_30;
  char cStack_2f;
  
  uVar5 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  uVar6 = (uint)uVar5 & 3;
  uVar4 = -0x100 << uVar6 * 8;
  if (uVar6 == 3) {
    uVar4 = 0;
  }
  if (((uint)uVar5 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar5 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_38,param_1,uVar5,1);
      if (cStack_2f != '\0') {
        return;
      }
      goto LAB_01eb7e69;
    }
    uVar5 = uVar5 | 0xa0000000;
  }
  uStack_38 = (ulong)((uint)uVar5 & 0x1fffffff);
  uStack_30 = (uVar5 & 0x20000000) == 0;
LAB_01eb7e69:
  uVar3 = (ulong)(param_2 >> 0xd & 0xf8);
  uVar1 = *(uint *)(param_1 + 0x48b80 + uVar3);
  uVar2 = func_0x01e836a0(param_1,uStack_38 & 0xfffffffffffffffc,4,uStack_30,uVar5);
  *(long *)(param_1 + 0x48b80 + uVar3) =
       (long)(int)(uVar2 >> ((byte)(uVar6 << 3) ^ 0x18) | uVar4 & uVar1);
  return;
}

