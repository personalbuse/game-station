
void FUN_01e827b0(long param_1,ulong param_2)

{
  uint uVar1;
  code *pcVar2;
  ulong uVar3;
  uint uVar4;
  long lVar5;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x29;
  if (param_2 < 0x200) {
    lVar5 = param_2 * 0x68;
    uVar1 = *(uint *)(param_1 + 0xb780 + lVar5);
    uVar4 = (*(ushort *)(param_1 + 0xb784 + lVar5) | uVar1) & 0x1ffffffc;
    uVar3 = (ulong)(uVar1 >> 0xd & 0xfff8);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4,*(undefined4 *)(param_1 + 0xb760 + lVar5),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 4,*(undefined4 *)(param_1 + 0xb764 + lVar5),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 8,*(undefined4 *)(param_1 + 0xb768 + lVar5),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 0xc,*(undefined4 *)(param_1 + 0xb76c + lVar5),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 0x10,*(undefined4 *)(param_1 + 0xb770 + lVar5),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 0x14,*(undefined4 *)(param_1 + 0xb774 + lVar5),0xffffffff);
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 0x18,*(undefined4 *)(param_1 + 0xb778 + lVar5),0xffffffff);
                    /* WARNING: Could not recover jumptable at 0x01e828f1. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + uVar3))
              (param_1,uVar4 | 0x1c,*(undefined4 *)(param_1 + 0xb77c + lVar5),0xffffffff);
    return;
  }
  (*(code *)PTR_DAT_0415a238)(param_2,0x200,&UNK_04004338);
  pcVar2 = (code *)swi(3);
  (*pcVar2)();
  return;
}

