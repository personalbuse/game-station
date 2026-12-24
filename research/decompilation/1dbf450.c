
undefined8 FUN_01ebf450(long param_1,uint param_2)

{
  ulong uVar1;
  code *pcVar2;
  undefined8 in_RAX;
  uint uVar3;
  uint uVar4;
  long lVar5;
  undefined8 uVar6;
  ulong uVar7;
  undefined8 uStack_8;
  
  uVar1 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar1 & 0x20000000) == 0) {
    lVar5 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
    *(long *)(param_1 + 0x4a940) = lVar5 + 0x1000002c;
    if ((uVar1 & 2) == 0) {
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
      if ((*(byte *)(param_1 + 0x48d88) < 9) &&
         ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
        *(long *)(param_1 + 0x4a940) = lVar5 + 0x9000002c;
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
    return in_RAX;
  }
  uVar3 = param_2 >> 0xb & 0x1f;
  uStack_8 = in_RAX;
  if (uVar3 != 0) {
    if (uVar3 != 0x1f) {
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00686076,0x29,&UNK_04005ee8);
      pcVar2 = (code *)swi(3);
      uVar6 = (*pcVar2)();
      return uVar6;
    }
    uVar7 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
    uVar3 = *(uint *)(param_1 + 0x498cc);
    uVar4 = (uint)uVar7;
    *(uint *)(param_1 + 0x498cc) = uVar4 & 0x183ffff;
    if ((uVar7 & 0x20000) != 0 || ((uint)(uVar7 >> 5) & 0x7ffffff & uVar4 & 0xf80) != 0) {
      uVar7 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
      *(ulong *)(param_1 + 0x4a940) = uVar7 + 0x3c;
      if ((uVar1 & 2) == 0) {
        *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
        if ((*(byte *)(param_1 + 0x48d88) < 9) &&
           ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
          *(ulong *)(param_1 + 0x4a940) = uVar7 | 0x8000003c;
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
    }
    if (((uVar3 ^ uVar4) & 0x1000002) != 0) {
      uVar3 = 0x8040;
      if ((~uVar4 & 0x1000002) == 0) {
        uVar3 = 0;
      }
      uVar3 = uVar3 | MXCSR & 0xffff7fbf;
      uStack_8 = CONCAT44(uVar3,MXCSR);
      if (uVar3 != MXCSR) {
        MXCSR = uVar3;
        return uStack_8;
      }
    }
  }
  return uStack_8;
}

