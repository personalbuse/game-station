
void FUN_01eb7ce0(long param_1,uint param_2)

{
  int iVar1;
  ulong uVar2;
  uint uVar3;
  uint uVar4;
  ulong uVar5;
  ulong uStack_30;
  undefined1 uStack_28;
  char cStack_27;
  
  uVar5 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  uVar3 = (uint)uVar5;
  if ((uVar3 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar5 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_30,param_1,uVar5,1);
      if (cStack_27 != '\0') {
        return;
      }
      goto LAB_01eb7d4d;
    }
    uVar5 = uVar5 | 0xa0000000;
  }
  uStack_30 = (ulong)((uint)uVar5 & 0x1fffffff);
  uStack_28 = (uVar5 & 0x20000000) == 0;
LAB_01eb7d4d:
  uVar4 = uVar3 * 8 & 0x18;
  uVar2 = (ulong)(param_2 >> 0xd & 0xf8);
  uVar3 = *(uint *)(param_1 + 0x48b80 + uVar2);
  iVar1 = func_0x01e836a0(param_1,uStack_30 & 0xfffffffffffffffc,4,uStack_28,uVar5);
  *(long *)(param_1 + 0x48b80 + uVar2) = (long)(int)(iVar1 << uVar4 | ~(-1 << uVar4) & uVar3);
  return;
}

