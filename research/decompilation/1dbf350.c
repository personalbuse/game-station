
void FUN_01ebf350(long param_1,uint param_2)

{
  ulong uVar1;
  code *pcVar2;
  long lVar3;
  uint uVar4;
  ulong uVar5;
  undefined8 uVar6;
  
  uVar1 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar1 & 0x20000000) == 0) {
    uVar5 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(ulong *)(param_1 + 0x4a940) = uVar5 + 0x1000002c;
    if ((uVar1 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(ulong *)(param_1 + 0x4a940) = uVar5 | 0x9000002c;
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
      }
    }
    *(ulong *)(param_1 + 0x4a938) = uVar1 | 2;
    uVar6 = 0xffffffffbfc00380;
    if ((uVar1 & 0x400000) == 0) {
      uVar6 = 0xffffffff80000180;
    }
    *(undefined8 *)(param_1 + 0x48d90) = uVar6;
    *(undefined1 *)(param_1 + 0x48d88) = 6;
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
    return;
  }
  lVar3 = 0x498c8;
  uVar4 = param_2 >> 0xb & 0x1f;
  if (uVar4 != 0) {
    if (uVar4 != 0x1f) {
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00686076,0x29,&UNK_04005ed0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    lVar3 = 0x498cc;
  }
  *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8)) = (long)*(int *)(param_1 + lVar3);
  return;
}

