
void FUN_0212c030(long param_1,uint param_2)

{
  undefined4 uVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  uint uVar4;
  undefined1 uVar5;
  
  uVar4 = *(int *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c)) + param_2 & 0xfff;
  uVar1 = *(undefined4 *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c));
  uVar5 = (undefined1)((uint)uVar1 >> 8);
  uVar2 = (undefined1)((uint)uVar1 >> 0x10);
  uVar3 = (undefined1)((uint)uVar1 >> 0x18);
  if (uVar4 < 0xffd) {
    *(uint *)(param_1 + 0x1020 + (ulong)uVar4) =
         CONCAT13((char)uVar1,CONCAT12(uVar5,CONCAT11(uVar2,uVar3)));
    return;
  }
  *(undefined1 *)(param_1 + 0x1020 + (ulong)uVar4) = uVar3;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar4 + 1 & 0xfff)) = uVar2;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar4 + 2 & 0xfff)) = uVar5;
  *(char *)(param_1 + 0x1020 + (ulong)(uVar4 + 3 & 0xfff)) = (char)uVar1;
  return;
}

