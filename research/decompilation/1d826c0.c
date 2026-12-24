
void FUN_01e826c0(long param_1,ulong param_2)

{
  uint uVar1;
  code *pcVar2;
  ulong uVar3;
  uint uVar4;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
  if (param_2 < 0x200) {
    uVar1 = *(uint *)(param_1 + 0x8730 + param_2 * 0x18);
    uVar4 = (*(ushort *)(param_1 + 0x8734 + param_2 * 0x18) | uVar1) & 0x1ffffffc;
    uVar3 = (ulong)(uVar1 >> 0xd & 0xfff8);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4,*(undefined4 *)(param_1 + 0x8720 + param_2 * 0x18),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 4,*(undefined4 *)(param_1 + 0x8724 + param_2 * 0x18),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 8,*(undefined4 *)(param_1 + 0x8728 + param_2 * 0x18),0xffffffff);
                    /* WARNING: Could not recover jumptable at 0x01e82785. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 0xc,*(undefined4 *)(param_1 + 0x872c + param_2 * 0x18),0xffffffff);
    return;
  }
  (*(code *)PTR_DAT_0415a238)(param_2,0x200,&UNK_04004320);
  pcVar2 = (code *)swi(3);
  (*pcVar2)();
  return;
}

