
void FUN_01eb8010(long param_1,uint param_2)

{
  ulong uVar1;
  ulong uVar2;
  ulong uStack_38;
  undefined1 uStack_30;
  char cStack_2f;
  
  if (*(char *)(param_1 + 0x4af29) != '\x01') {
    *(undefined8 *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) = 0;
    return;
  }
  uVar2 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar2 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar2 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_38,param_1,uVar2,0);
      if (cStack_2f != '\0') {
        return;
      }
      goto LAB_01eb808a;
    }
    uVar2 = uVar2 | 0xa0000000;
  }
  uStack_38 = (ulong)((uint)uVar2 & 0x1fffffff);
  uStack_30 = (uVar2 & 0x20000000) == 0;
LAB_01eb808a:
  uVar1 = (ulong)(param_2 >> 0xd & 0xf8);
  func_0x01e830b0(param_1,uStack_38,*(undefined4 *)(param_1 + 0x48b84 + uVar1),0xffffffff,uStack_30,
                  uVar2);
  func_0x01e830b0(param_1,uStack_38 + 4,*(undefined4 *)(param_1 + 0x48b80 + uVar1),0xffffffff,
                  uStack_30,uVar2);
  *(undefined8 *)(param_1 + 0x48b80 + uVar1) = 1;
  return;
}

