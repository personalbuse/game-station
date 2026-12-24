
void FUN_0205eb50(long param_1,uint param_2)

{
  byte bVar1;
  byte bVar2;
  byte bVar3;
  byte bVar4;
  int iVar5;
  byte bVar6;
  uint uVar7;
  ulong uVar8;
  
  iVar5 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar6 = ((byte)iVar5 & 7) - (char)(param_2 >> 7);
  uVar7 = iVar5 + (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 8 & 0xff8;
  bVar1 = *(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 4 & 0xf) + uVar7 & 0xfff));
  bVar2 = *(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 5 & 0xf) + uVar7 & 0xfff));
  bVar3 = *(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 6 & 0xf) + uVar7 & 0xfff));
  bVar4 = *(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 7 & 0xf) + uVar7 & 0xfff));
  uVar8 = (ulong)(param_2 >> 0xc & 0x1f0);
  *(ulong *)(param_1 + 0x3868 + uVar8) =
       (ulong)*(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 3 & 0xf) + uVar7 & 0xfff)) << 8 |
       (ulong)*(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 2 & 0xf) + uVar7 & 0xfff)) << 0x18 |
       (ulong)*(byte *)(param_1 + 0x1020 + (ulong)((bVar6 + 1 & 0xf) + uVar7 & 0xfff)) << 0x28 |
       (ulong)*(byte *)(param_1 + 0x1020 + (ulong)((bVar6 & 0xf) + uVar7 & 0xfff)) << 0x38;
  *(ulong *)(param_1 + 0x3860 + uVar8) =
       (ulong)bVar4 << 8 | (ulong)bVar3 << 0x18 | (ulong)bVar2 << 0x28 | (ulong)bVar1 << 0x38;
  return;
}

