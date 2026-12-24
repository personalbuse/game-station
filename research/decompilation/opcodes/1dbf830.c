
void FUN_01ebf830(long param_1,uint param_2)

{
  uint uVar1;
  long lVar2;
  undefined8 uVar3;
  uint uVar4;
  ulong uVar5;
  bool bVar6;
  ulong uStack_30;
  undefined1 uStack_28;
  char cStack_27;
  
  uVar5 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar5 & 0x20000000) == 0) {
    lVar2 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(long *)(param_1 + 0x4a940) = lVar2 + 0x1000002c;
    if ((uVar5 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(long *)(param_1 + 0x4a940) = lVar2 + 0x9000002c;
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
      }
    }
    *(ulong *)(param_1 + 0x4a938) = uVar5 | 2;
    uVar3 = 0xffffffffbfc00380;
    if ((uVar5 & 0x400000) == 0) {
      uVar3 = 0xffffffff80000180;
    }
    *(undefined8 *)(param_1 + 0x48d90) = uVar3;
    *(undefined1 *)(param_1 + 0x48d88) = 6;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
    return;
  }
  uVar5 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar5 & 0xc0000000) != 0x80000000) {
    if ((int)(uVar5 >> 0x20) != -0x70000000) {
      func_0x0205ff30(&uStack_30,param_1,uVar5,1);
      if (cStack_27 == '\x01') {
        return;
      }
      goto LAB_01ebf94e;
    }
    uVar5 = uVar5 | 0xa0000000;
  }
  uStack_30 = (ulong)((uint)uVar5 & 0x1fffffff);
  uStack_28 = (uVar5 & 0x20000000) == 0;
LAB_01ebf94e:
  uVar1 = func_0x01e836a0(param_1,uStack_30,4,uStack_28,uVar5);
  bVar6 = (*(uint *)(param_1 + 0x4a938) & 0x4000000) == 0;
  uVar4 = 0;
  if (bVar6) {
    uVar4 = param_2 >> 0xb & 0x20;
  }
  uVar5 = (ulong)((bVar6 ^ 0x1f) & param_2 >> 0x10);
  *(ulong *)(param_1 + 0x497c8 + uVar5 * 8) =
       (ulong)uVar1 << uVar4 | ~(0xffffffffL << uVar4) & *(ulong *)(param_1 + 0x497c8 + uVar5 * 8);
  return;
}

