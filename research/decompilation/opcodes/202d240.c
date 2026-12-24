
void FUN_0212d240(long param_1,uint param_2)

{
  undefined8 *puVar1;
  uint uVar2;
  byte bVar3;
  byte bVar4;
  uint uVar5;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar2 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  if ((uVar2 & 0xf) != 0) {
    bVar4 = (byte)(param_2 >> 7) & 0xf;
    bVar3 = ((byte)uVar2 & 0xf) + bVar4;
    uVar5 = uVar2 + (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 & 0xfffffff0
    ;
    puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
    uStack_18 = *puVar1;
    uStack_10 = puVar1[1];
    do {
      *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar5 & 0xfff)) =
           *(undefined1 *)((long)&uStack_18 + ((ulong)(bVar4 - (byte)uVar2 & 0xf) ^ 0xf));
      uVar5 = uVar5 + 1;
      bVar4 = bVar4 + 1;
    } while (bVar4 < bVar3);
  }
  return;
}

