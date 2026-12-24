
void FUN_0205f1f0(long param_1,uint param_2)

{
  undefined8 *puVar1;
  char cVar2;
  char cVar3;
  uint uVar4;
  uint uVar5;
  char cVar6;
  byte bVar7;
  ulong uVar8;
  undefined8 uStack_18;
  undefined8 uStack_10;
  
  uVar4 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  bVar7 = (byte)uVar4 & 7;
  uVar5 = (uint)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar4 & 0xff8;
  puVar1 = (undefined8 *)(param_1 + 0x3860 + (ulong)(param_2 >> 0xc & 0x1f0));
  uStack_18 = *puVar1;
  uStack_10 = puVar1[1];
  uVar8 = (ulong)(param_2 >> 7 & 0xf);
  cVar6 = (char)(param_2 >> 7);
  *(byte *)(param_1 + 0x1020 + (ulong)(uVar4 & 7 | uVar5)) =
       *(char *)((long)&uStack_18 + (uVar8 ^ 0xf)) * '\x02' |
       *(byte *)((long)&uStack_18 + (ulong)((byte)(0xe - cVar6) & 0xf)) >> 7;
  *(byte *)(param_1 + 0x1020 + (ulong)(uVar5 + bVar7 + 2 & 0xfff)) =
       *(byte *)((long)&uStack_18 + (ulong)((byte)(0xc - cVar6) & 0xf)) >> 7 |
       *(char *)((long)&uStack_18 + (ulong)((byte)(0xd - cVar6) & 0xf)) * '\x02';
  *(byte *)(param_1 + 0x1020 + (ulong)(uVar5 + bVar7 + 4 & 0xfff)) =
       *(byte *)((long)&uStack_18 + (ulong)((byte)(10 - cVar6) & 0xf)) >> 7 |
       *(char *)((long)&uStack_18 + (ulong)((byte)(0xb - cVar6) & 0xf)) * '\x02';
  cVar2 = *(char *)((long)&uStack_18 + (uVar8 ^ 7));
  *(byte *)(param_1 + 0x1020 + (ulong)(uVar5 + bVar7 + 6 & 0xfff)) =
       *(byte *)((long)&uStack_18 + (ulong)((byte)(8 - cVar6) & 0xf)) >> 7 |
       *(char *)((long)&uStack_18 + (ulong)((byte)(9 - cVar6) & 0xf)) * '\x02';
  cVar3 = *(char *)((long)&uStack_18 + (ulong)((byte)(5 - cVar6) & 0xf));
  *(byte *)(param_1 + 0x1020 + (ulong)(uVar5 + bVar7 + 8 & 0xfff)) =
       cVar2 * '\x02' | *(byte *)((long)&uStack_18 + (ulong)((byte)(6 - cVar6) & 0xf)) >> 7;
  *(byte *)(param_1 + 0x1020 + (ulong)((bVar7 + 10 & 0xf) + uVar5 & 0xfff)) =
       *(byte *)((long)&uStack_18 + (ulong)((byte)(4 - cVar6) & 0xf)) >> 7 | cVar3 * '\x02';
  *(byte *)(param_1 + 0x1020 + (ulong)((bVar7 + 0xc & 0xf) + uVar5 & 0xfff)) =
       *(byte *)((long)&uStack_18 + (ulong)((byte)(2 - cVar6) & 0xf)) >> 7 |
       *(char *)((long)&uStack_18 + (ulong)((byte)(3 - cVar6) & 0xf)) * '\x02';
  *(byte *)(param_1 + 0x1020 + (ulong)((bVar7 + 0xe & 0xf) + uVar5 & 0xfff)) =
       *(byte *)((long)&uStack_18 + (ulong)((byte)-cVar6 & 0xf)) >> 7 |
       *(char *)((long)&uStack_18 + (ulong)((byte)(1 - cVar6) & 0xf)) * '\x02';
  return;
}

