
ulong FUN_01e836a0(long param_1,ulong param_2,undefined1 param_3,long param_4,ulong param_5)

{
  long lVar1;
  undefined4 uVar2;
  ulong uVar3;
  uint uVar4;
  uint uVar5;
  uint uVar6;
  undefined4 *puVar7;
  
  if (param_4 != 1) {
    if (0x1fffffff < param_2) {
      uVar6 = 0x2000;
      (*(code *)PTR_DAT_0415a238)(param_2 >> 0x10,0x2000,&UNK_040043c8);
      return (ulong)(uVar6 << 0x10 | uVar6 & 0xffff);
    }
                    /* WARNING: Could not recover jumptable at 0x01e83725. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    uVar3 = (**(code **)(param_1 + 0x28720 + (param_2 >> 0x10) * 8))(param_1,param_2,param_3);
    return uVar3;
  }
  uVar3 = (ulong)((uint)(param_5 >> 4) & 0x1ff);
  lVar1 = param_1 + uVar3 * 0x18;
  puVar7 = (undefined4 *)(lVar1 + 0x8720);
  uVar6 = (uint)param_2;
  if (*(char *)(param_1 + 0x8736 + uVar3 * 0x18) != '\0') {
    uVar4 = *(uint *)(lVar1 + 0x8730);
    if ((uVar4 & 0x1ffffffc) == (uVar6 & 0xfffff000)) {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 1;
      goto LAB_01e837c7;
    }
    if (*(char *)(lVar1 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar5 = (*(ushort *)(lVar1 + 0x8734) | uVar4) & 0x1ffffffc;
      uVar3 = (ulong)(uVar4 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar3))(param_1,uVar5,*puVar7,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar3))
                (param_1,uVar5 | 4,*(undefined4 *)(lVar1 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar3))
                (param_1,uVar5 | 8,*(undefined4 *)(lVar1 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar3))
                (param_1,uVar5 | 0xc,*(undefined4 *)(lVar1 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar1 + 0x8736) = 1;
  *(uint *)(lVar1 + 0x8730) = uVar6 & 0xfffff000;
  uVar4 = ((uint)*(ushort *)(lVar1 + 0x8734) | uVar6 & 0xfffff000) & 0x1ffffffc;
  uVar3 = (ulong)(uVar6 >> 0xd & 0xfff8);
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar3))(param_1,uVar4,0x10);
  *puVar7 = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar3))(param_1,uVar4 | 4,0x10);
  *(undefined4 *)(lVar1 + 0x8724) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar3))(param_1,uVar4 | 8,0x10);
  *(undefined4 *)(lVar1 + 0x8728) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar3))(param_1,uVar4 | 0xc,0x10);
  *(undefined4 *)(lVar1 + 0x872c) = uVar2;
LAB_01e837c7:
  return (ulong)*(uint *)((long)puVar7 + (ulong)(uVar6 & 0xc));
}

