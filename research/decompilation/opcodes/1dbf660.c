
void FUN_01ebf660(long param_1,uint param_2)

{
  undefined4 uVar1;
  undefined4 uVar2;
  long lVar3;
  undefined8 uVar4;
  ulong uVar5;
  ulong uStack_40;
  undefined1 uStack_38;
  char cStack_37;
  
  uVar5 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar5 & 0x20000000) == 0) {
    lVar3 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(long *)(param_1 + 0x4a940) = lVar3 + 0x1000002c;
    if ((uVar5 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(long *)(param_1 + 0x4a940) = lVar3 + 0x9000002c;
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
      }
    }
    *(ulong *)(param_1 + 0x4a938) = uVar5 | 2;
    uVar4 = 0xffffffffbfc00380;
    if ((uVar5 & 0x400000) == 0) {
      uVar4 = 0xffffffff80000180;
    }
    *(undefined8 *)(param_1 + 0x48d90) = uVar4;
    *(undefined1 *)(param_1 + 0x48d88) = 6;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
    return;
  }
  uVar5 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar5 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar5 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_40,param_1,uVar5,1);
      if (cStack_37 == '\x01') {
        return;
      }
      goto LAB_01ebf784;
    }
    uVar5 = uVar5 | 0xa0000000;
  }
  uStack_40 = (ulong)((uint)uVar5 & 0x1fffffff);
  uStack_38 = (uVar5 & 0x20000000) == 0;
LAB_01ebf784:
  uVar1 = func_0x01e836a0(param_1,uStack_40,8,uStack_38,uVar5);
  uVar2 = func_0x01e836a0(param_1,uStack_40 + 4,8,uStack_38,uVar5);
  *(ulong *)(param_1 + 0x497c8 +
            (ulong)(0x1f - ((*(ulong *)(param_1 + 0x4a938) & 0x4000000) == 0) & param_2 >> 0x10) * 8
            ) = CONCAT44(uVar1,uVar2);
  return;
}

