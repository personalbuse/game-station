
void FUN_0212d3a0(long param_1,uint param_2)

{
  uint uVar1;
  byte bVar2;
  long lVar4;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  undefined8 uStack_30;
  undefined8 uStack_28;
  undefined8 uStack_20;
  undefined8 uStack_18;
  undefined8 uStack_10;
  byte bVar3;
  
  uVar1 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 8 +
          *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar3 = (byte)(param_2 >> 7);
  bVar2 = bVar3 & 0xf;
  lVar4 = (ulong)(param_2 >> 0xc & 0x1f0) + param_1;
  if ((param_2 >> 7 & 8) == 0) {
    uStack_98 = *(undefined8 *)(lVar4 + 0x3860);
    uStack_90 = *(undefined8 *)(lVar4 + 0x3868);
    uStack_18 = uStack_98;
    uStack_10 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_18 + (ulong)(~bVar3 & 7) * 2) >> 7);
  }
  else {
    uStack_98 = *(undefined8 *)(lVar4 + 0x3860);
    uStack_90 = *(undefined8 *)(lVar4 + 0x3868);
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)(bVar2 * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 1 & 8) == 0) {
    uStack_28 = uStack_98;
    uStack_20 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 1 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_28 + (ulong)(~(bVar2 + 1) & 7) * 2) >> 7);
  }
  else {
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 1 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 1) * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 2 & 8) == 0) {
    uStack_38 = uStack_98;
    uStack_30 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 2 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_38 + (ulong)(~(bVar2 + 2) & 7) * 2) >> 7);
  }
  else {
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 2 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 2) * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 3 & 8) == 0) {
    uStack_48 = uStack_98;
    uStack_40 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 3 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_48 + (ulong)(~(bVar2 + 3) & 7) * 2) >> 7);
  }
  else {
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 3 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 3) * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 4 & 8) == 0) {
    uStack_58 = uStack_98;
    uStack_50 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 4 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_58 + (ulong)(~(bVar2 + 4) & 7) * 2) >> 7);
  }
  else {
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 4 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 4) * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 5 & 8) == 0) {
    uStack_68 = uStack_98;
    uStack_60 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 5 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_68 + (ulong)(~(bVar2 + 5) & 7) * 2) >> 7);
  }
  else {
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 5 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 5) * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 6 & 8) == 0) {
    uStack_78 = uStack_98;
    uStack_70 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 6 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_78 + (ulong)(~(bVar2 + 6) & 7) * 2) >> 7);
  }
  else {
    *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 6 & 0xfff)) =
         *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 6) * '\x02' & 0xe) ^ 0xf));
  }
  if ((bVar2 + 7 & 8) == 0) {
    uStack_88 = uStack_98;
    uStack_80 = uStack_90;
    *(char *)(param_1 + 0x1020 + (ulong)(uVar1 + 7 & 0xfff)) =
         (char)(*(ushort *)((long)&uStack_88 + (ulong)(~(bVar2 + 7) & 7) * 2) >> 7);
    return;
  }
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar1 + 7 & 0xfff)) =
       *(undefined1 *)((long)&uStack_98 + ((ulong)((bVar2 + 7) * '\x02' & 0xe) ^ 0xf));
  return;
}

