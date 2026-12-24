
void FUN_0201ff70(long param_1,short param_2)

{
  ulong uVar1;
  code *pcVar2;
  undefined1 uVar3;
  int iVar4;
  
  uVar3 = 5;
  if ((*(byte *)(param_1 + 0x498ce) & 0x80) != 0) {
    if (param_2 == -1) {
      uVar1 = *(ulong *)(param_1 + 0x48d98);
      if (0x1fffffff < uVar1) {
        (*(code *)PTR_DAT_0415a238)(uVar1 >> 0x10,0x2000,&UNK_04005de0);
        pcVar2 = (code *)swi(3);
        (*pcVar2)();
        return;
      }
      iVar4 = (**(code **)(param_1 + 0x18720 + (uVar1 >> 0x10) * 8))(param_1,uVar1 + 4,4);
      if (iVar4 == 0) {
        *(undefined8 *)(param_1 + 0x4a920) = *(undefined8 *)(param_1 + 0x48db8);
      }
    }
    *(long *)(param_1 + 0x48d80) = *(long *)(param_1 + 0x48d90) + (long)param_2 * 4 + 4;
    uVar3 = 1;
  }
  *(undefined1 *)(param_1 + 0x48d88) = uVar3;
  return;
}

