
void FUN_01eb8490(long param_1,uint param_2)

{
  int *piVar1;
  int iVar2;
  ulong uVar3;
  ulong uVar4;
  undefined8 uVar5;
  
  iVar2 = *(int *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  piVar1 = (int *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  if (!SBORROW4(iVar2,*piVar1)) {
    *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 8 & 0xf8)) = (long)(iVar2 - *piVar1);
    return;
  }
  uVar4 = (ulong)*(byte *)(param_1 + 0x4a941) * 0x100;
  *(ulong *)(param_1 + 0x4a940) = uVar4 + 0x30;
  uVar3 = *(ulong *)(param_1 + 0x4a938);
  if ((uVar3 & 2) == 0) {
    *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
    if ((*(byte *)(param_1 + 0x48d88) < 9) &&
       ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
      *(ulong *)(param_1 + 0x4a940) = uVar4 | 0x80000030;
      *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
    }
  }
  *(ulong *)(param_1 + 0x4a938) = uVar3 | 2;
  uVar5 = 0xffffffffbfc00380;
  if ((uVar3 & 0x400000) == 0) {
    uVar5 = 0xffffffff80000180;
  }
  *(undefined8 *)(param_1 + 0x48d90) = uVar5;
  *(undefined1 *)(param_1 + 0x48d88) = 6;
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 2;
  return;
}

