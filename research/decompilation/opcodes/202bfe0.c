
void FUN_0212bfe0(long param_1,uint param_2)

{
  undefined4 uVar1;
  uint uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  
  uVar2 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) + param_2 & 0xfff;
  uVar1 = *(undefined4 *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c));
  uVar3 = (undefined1)uVar1;
  uVar4 = (undefined1)((uint)uVar1 >> 8);
  if (uVar2 == 0xfff) {
    *(undefined1 *)(param_1 + 0x201f) = uVar4;
    *(undefined1 *)(param_1 + 0x1020) = uVar3;
    return;
  }
  *(ushort *)(param_1 + 0x1020 + (ulong)uVar2) = CONCAT11(uVar3,uVar4);
  return;
}

