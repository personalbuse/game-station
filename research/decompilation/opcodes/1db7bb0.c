
void FUN_01eb7bb0(long param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  ulong uVar3;
  ulong uStack_40;
  undefined1 uStack_38;
  char cStack_37;
  
  uVar3 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar3 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar3 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_40,param_1,uVar3,1);
      if (cStack_37 != '\0') {
        return;
      }
      goto LAB_01eb7c21;
    }
    uVar3 = uVar3 | 0xa0000000;
  }
  uStack_40 = (ulong)((uint)uVar3 & 0x1fffffff);
  uStack_38 = (uVar3 & 0x20000000) == 0;
LAB_01eb7c21:
  uVar1 = func_0x01e836a0(param_1,uStack_40,8,uStack_38,uVar3);
  uVar2 = func_0x01e836a0(param_1,uStack_40 + 4,8,uStack_38,uVar3);
  *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) = CONCAT44(uVar1,uVar2);
  *(undefined1 *)(param_1 + 0x4af29) = 1;
  *(ulong *)(param_1 + 0x4a960) = uStack_40 >> 4;
  return;
}

