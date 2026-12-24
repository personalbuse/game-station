
void FUN_01eb7650(long param_1,uint param_2)

{
  long lVar1;
  char cVar2;
  ulong uVar3;
  code *pcVar4;
  int iVar5;
  
  cVar2 = *(char *)(param_1 + 0x48d88);
  if ((cVar2 == '\x03') || (cVar2 == '\b')) {
    *(long *)(param_1 + 0x48c78) = *(long *)(param_1 + 0x48d80) + 4;
  }
  else {
    *(long *)(param_1 + 0x48c78) = *(long *)(param_1 + 0x48d90) + 8;
  }
  if ((cVar2 != '\x03') && (cVar2 != '\b')) {
    lVar1 = (*(long *)(param_1 + 0x48d90) + 4U & 0xfffffffff0000000) +
            (ulong)(param_2 & 0x3ffffff) * 4;
    if (*(long *)(param_1 + 0x48d90) == lVar1) {
      uVar3 = *(ulong *)(param_1 + 0x48d98);
      if (0x1fffffff < uVar3) {
        (*(code *)PTR_DAT_0415a238)(uVar3 >> 0x10,0x2000,&UNK_04005dc8);
        pcVar4 = (code *)swi(3);
        (*pcVar4)();
        return;
      }
      iVar5 = (**(code **)(param_1 + 0x18720 + (uVar3 >> 0x10) * 8))(param_1,uVar3 + 4,4);
      if (iVar5 == 0) {
        *(undefined8 *)(param_1 + 0x4a920) = *(undefined8 *)(param_1 + 0x48db8);
      }
    }
    *(undefined1 *)(param_1 + 0x48d88) = 1;
    *(long *)(param_1 + 0x48d80) = lVar1;
    return;
  }
  return;
}

