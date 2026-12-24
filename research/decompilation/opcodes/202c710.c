
void FUN_0212c710(long param_1,uint param_2)

{
  int iVar1;
  uint uVar2;
  byte bVar3;
  ulong uVar4;
  undefined1 *puVar5;
  
  iVar1 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar3 = ((byte)(param_2 >> 7) & 0xf | 0x10) - ((byte)iVar1 & 0xf);
  if (bVar3 < 0x10) {
    uVar2 = iVar1 + (char)(((byte)param_2 & 0x7f) - ((byte)param_2 * '\x02' & 0x80)) * 0x10 &
            0xfffffff0;
    uVar4 = (ulong)bVar3;
    puVar5 = (undefined1 *)(((param_2 >> 0xc & 0x1f0) - uVar4) + param_1 + 0x386f);
    do {
      uVar4 = uVar4 + 1;
      *puVar5 = *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
      uVar2 = uVar2 + 1;
      puVar5 = puVar5 + -1;
    } while ((char)uVar4 != '\x10');
  }
  return;
}

