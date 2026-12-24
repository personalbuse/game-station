
void FUN_01eb95c0(long param_1,uint param_2)

{
  ulong uVar1;
  ulong uVar2;
  undefined8 uVar3;
  
  if (*(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) <=
      *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8))) {
    uVar2 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(ulong *)(param_1 + 0x4a940) = uVar2 + 0x34;
    uVar1 = *(ulong *)(param_1 + 0x4a938);
    if ((uVar1 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(ulong *)(param_1 + 0x4a940) = uVar2 | 0x80000034;
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
      }
    }
    *(ulong *)(param_1 + 0x4a938) = uVar1 | 2;
    uVar3 = 0xffffffffbfc00380;
    if ((uVar1 & 0x400000) == 0) {
      uVar3 = 0xffffffff80000180;
    }
    *(undefined8 *)(param_1 + 0x48d90) = uVar3;
    *(undefined1 *)(param_1 + 0x48d88) = 6;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
  }
  return;
}

