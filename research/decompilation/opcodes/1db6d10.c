
void FUN_01eb6d10(long param_1,uint param_2)

{
  int iVar1;
  ulong uVar2;
  ulong uStack_30;
  undefined1 uStack_28;
  char cStack_27;
  
  uVar2 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar2 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar2 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_30,param_1,uVar2,1);
      if (cStack_27 != '\0') {
        return;
      }
      goto LAB_01eb6d78;
    }
    uVar2 = uVar2 | 0xa0000000;
  }
  uStack_28 = (uVar2 & 0x20000000) == 0;
  uStack_30 = (ulong)((uint)uVar2 & 0x1fffffff);
LAB_01eb6d78:
  iVar1 = func_0x01e836a0(param_1,uStack_30,4,uStack_28,uVar2);
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) = (long)iVar1;
  *(undefined1 *)(param_1 + 0x4af29) = 1;
  *(ulong *)(param_1 + 0x4a960) = uStack_30 >> 4;
  return;
}

