
void FUN_01eb74e0(long param_1,uint param_2)

{
  ulong uVar1;
  code *pcVar2;
  int iVar3;
  
  if (*(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8)) ==
      *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8))) {
    *(undefined1 *)(param_1 + 0x48d88) = 2;
    return;
  }
  if ((short)param_2 == -1) {
    uVar1 = *(ulong *)(param_1 + 0x48d98);
    if (0x1fffffff < uVar1) {
      (*(code *)PTR_DAT_0415a238)(uVar1 >> 0x10,0x2000,&UNK_04005de0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
    iVar3 = (**(code **)(param_1 + 0x18720 + (uVar1 >> 0x10) * 8))(param_1,uVar1 + 4,4);
    if (iVar3 == 0) {
      *(undefined8 *)(param_1 + 0x4a920) = *(undefined8 *)(param_1 + 0x48db8);
    }
  }
  *(undefined1 *)(param_1 + 0x48d88) = 1;
  *(long *)(param_1 + 0x48d80) = *(long *)(param_1 + 0x48d90) + (long)(short)param_2 * 4 + 4;
  return;
}

