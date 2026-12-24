
void FUN_01e830b0(long param_1,undefined *param_2,uint param_3,uint param_4,long param_5,
                 ulong param_6)

{
  code *pcVar1;
  undefined4 uVar2;
  long lVar3;
  uint uVar4;
  uint uVar5;
  ulong uVar6;
  uint uVar7;
  long lVar8;
  undefined4 *puVar9;
  
  if (param_5 != 1) {
    lVar3 = 7;
    if (((ulong)param_2 & 0xffffffffff000000) != 0x4000000) {
      lVar3 = 0;
    }
    lVar8 = 0xc;
    if (&UNK_03efffff < param_2) {
      lVar8 = lVar3;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar8;
    if ((undefined *)0x1fffffff < param_2) {
      (*(code *)PTR_DAT_0415a238)((ulong)param_2 >> 0x10,0x2000,&UNK_040043b0);
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + ((ulong)param_2 >> 0x10) * 8))();
    return;
  }
  uVar6 = (ulong)((uint)(param_6 >> 4) & 0x1ff);
  lVar3 = param_1 + uVar6 * 0x18;
  puVar9 = (undefined4 *)(lVar3 + 0x8720);
  uVar7 = (uint)param_2;
  if (*(char *)(param_1 + 0x8736 + uVar6 * 0x18) != '\0') {
    uVar5 = *(uint *)(lVar3 + 0x8730);
    if ((uVar5 & 0x1ffffffc) == (uVar7 & 0xfffff000)) goto LAB_01e832b7;
    if (*(char *)(lVar3 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar4 = (*(ushort *)(lVar3 + 0x8734) | uVar5) & 0x1ffffffc;
      uVar6 = (ulong)(uVar5 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar6))(param_1,uVar4,*puVar9,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar6))
                (param_1,uVar4 | 4,*(undefined4 *)(lVar3 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar6))
                (param_1,uVar4 | 8,*(undefined4 *)(lVar3 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar6))
                (param_1,uVar4 | 0xc,*(undefined4 *)(lVar3 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar3 + 0x8736) = 1;
  *(uint *)(lVar3 + 0x8730) = uVar7 & 0xfffff000;
  uVar5 = ((uint)*(ushort *)(lVar3 + 0x8734) | uVar7 & 0xfffff000) & 0x1ffffffc;
  uVar6 = (ulong)(uVar7 >> 0xd & 0xfff8);
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar6))(param_1,uVar5,0x10);
  *puVar9 = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar6))(param_1,uVar5 | 4,0x10);
  *(undefined4 *)(lVar3 + 0x8724) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar6))(param_1,uVar5 | 8,0x10);
  *(undefined4 *)(lVar3 + 0x8728) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar6))(param_1,uVar5 | 0xc,0x10);
  *(undefined4 *)(lVar3 + 0x872c) = uVar2;
LAB_01e832b7:
  *(uint *)((long)puVar9 + (ulong)(uVar7 & 0xc)) =
       param_3 & param_4 | ~param_4 & *(uint *)((long)puVar9 + (ulong)(uVar7 & 0xc));
  *(undefined1 *)(lVar3 + 0x8737) = 1;
  return;
}

