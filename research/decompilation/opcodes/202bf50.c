
void FUN_0212bf50(long param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  
  uVar2 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) + param_2 & 0xfff;
  if (uVar2 < 0xffd) {
    uVar1 = *(undefined4 *)(param_1 + 0x1020 + (ulong)uVar2);
    *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) =
         CONCAT13((char)uVar1,
                  CONCAT12((char)((uint)uVar1 >> 8),
                           CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))));
    return;
  }
  *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) =
       (uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar2 + 3 & 0xfff)) |
       (uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar2 + 2 & 0xfff)) << 8 |
       (uint)*(byte *)(param_1 + 0x1020 + (ulong)(uVar2 + 1 & 0xfff)) << 0x10 |
       (uint)*(byte *)(param_1 + 0x1020 + (ulong)uVar2) << 0x18;
  return;
}

