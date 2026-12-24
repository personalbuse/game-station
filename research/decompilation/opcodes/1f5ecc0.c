
void FUN_0205ecc0(long param_1,uint param_2)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  uint uVar4;
  ulong uVar5;
  uint uVar6;
  uint uVar7;
  
  uVar1 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar3 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar1 & 0xfffffff8;
  uVar7 = (uVar1 & 8) + (param_2 >> 7) & 0xf;
  uVar6 = param_2 >> 0x10 & 0x18;
  param_2 = param_2 >> 8;
  uVar1 = uVar3 + 0x10;
  uVar5 = (ulong)(((param_2 & 7) + uVar6) * 0x10);
  *(undefined1 *)(param_1 + 0x386f + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 + uVar3 & 0xfff));
  uVar7 = uVar7 + uVar3 + 1;
  if (uVar7 == uVar1) {
    uVar7 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x386e + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  uVar5 = (ulong)((param_2 + 1 & 7 | uVar6) << 4);
  *(undefined1 *)(param_1 + 0x386d + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x386c + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar5 = (ulong)((param_2 + 2 & 7 | uVar6) << 4);
  *(undefined1 *)(param_1 + 0x386b + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x386a + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  uVar5 = (ulong)((param_2 + 3 & 7 | uVar6) << 4);
  *(undefined1 *)(param_1 + 0x3869 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x3868 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar4 = param_2 & 7 ^ 4;
  uVar5 = (ulong)((uVar4 + uVar6) * 0x10);
  *(undefined1 *)(param_1 + 0x3867 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x3866 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  uVar5 = (ulong)((uVar4 + 1 & 7 | uVar6) << 4);
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x3865 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  *(undefined1 *)(param_1 + 0x3864 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  uVar5 = (ulong)((uVar4 + 2 & 7 | uVar6) << 4);
  *(undefined1 *)(param_1 + 0x3863 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x3862 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  uVar2 = uVar7 + 1;
  if (uVar7 + 1 == uVar1) {
    uVar2 = uVar3;
  }
  uVar5 = (ulong)((uVar4 + 3 & 7 | uVar6) << 4);
  uVar7 = uVar2 + 1;
  if (uVar2 + 1 == uVar1) {
    uVar7 = uVar3;
  }
  *(undefined1 *)(param_1 + 0x3861 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar2 & 0xfff));
  *(undefined1 *)(param_1 + 0x3860 + uVar5) =
       *(undefined1 *)(param_1 + 0x1020 + (ulong)(uVar7 & 0xfff));
  return;
}

