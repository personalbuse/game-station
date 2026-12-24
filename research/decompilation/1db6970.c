
void FUN_01eb6970(long param_1,uint param_2)

{
  long lVar1;
  int iVar2;
  ulong uVar3;
  undefined1 uVar4;
  ulong uVar5;
  
  if ((*(char *)(param_1 + 0x48d88) != '\x03') && (*(char *)(param_1 + 0x48d88) != '\b')) {
    lVar1 = (*(long *)(param_1 + 0x48d90) + 4U & 0xfffffffff0000000) +
            (ulong)(param_2 & 0x3ffffff) * 4;
    if (*(long *)(param_1 + 0x48d90) == lVar1) {
      uVar5 = *(ulong *)(param_1 + 0x48d98);
      uVar3 = uVar5 >> 0x10;
      if (0x1fffffff < uVar5) {
        uVar5 = 0;
        (*(code *)PTR_DAT_0415a238)(uVar3,0x2000,&UNK_04005dc8);
        if ((*(char *)(uVar3 + 0x48d88) != '\b') && (*(char *)(uVar3 + 0x48d88) != '\x03')) {
          uVar5 = *(ulong *)(uVar3 + 0x48b80 + (ulong)((uint)(uVar5 >> 0x12) & 0xf8));
          uVar4 = 7;
          if ((uVar5 & 3) == 0) {
            uVar4 = 1;
          }
          *(undefined1 *)(uVar3 + 0x48d88) = uVar4;
          *(ulong *)(uVar3 + 0x48d80) = uVar5;
        }
        return;
      }
      iVar2 = (**(code **)(param_1 + 0x18720 + uVar3 * 8))(param_1,uVar5 + 4,4);
      if (iVar2 == 0) {
        *(undefined8 *)(param_1 + 0x4a920) = *(undefined8 *)(param_1 + 0x48db8);
      }
    }
    *(undefined1 *)(param_1 + 0x48d88) = 1;
    *(long *)(param_1 + 0x48d80) = lVar1;
  }
  return;
}

