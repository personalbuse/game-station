
void FUN_01eb7ee0(long param_1,uint param_2)

{
  uint uVar1;
  ulong uVar2;
  ulong uStack_28;
  undefined1 uStack_20;
  char cStack_1f;
  
  uVar2 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar2 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar2 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_28,param_1,uVar2,1);
      if (cStack_1f != '\0') {
        return;
      }
      goto LAB_01eb7f44;
    }
    uVar2 = uVar2 | 0xa0000000;
  }
  uStack_28 = (ulong)((uint)uVar2 & 0x1fffffff);
  uStack_20 = (uVar2 & 0x20000000) == 0;
LAB_01eb7f44:
  uVar1 = func_0x01e836a0(param_1,uStack_28,4,uStack_20,uVar2);
  *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) = (ulong)uVar1;
  return;
}

