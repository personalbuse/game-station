
/* WARNING: Possible PIC construction at 0x01eb8348: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01eb834d) */

void FUN_01eb8280(long param_1,uint param_2)

{
  code *pcVar1;
  undefined4 uVar2;
  uint uVar3;
  long lVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  long lVar8;
  ulong uVar9;
  undefined4 *puVar10;
  uint uVar11;
  undefined *puVar12;
  ulong uStack_40;
  char cStack_38;
  char cStack_37;
  
  uVar9 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  uVar3 = (uint)uVar9;
  if ((uVar3 & 0xc0000000) == 0x80000000) {
LAB_01eb82de:
    uStack_40 = (ulong)((uint)uVar9 & 0x1fffffff);
    cStack_38 = (uVar9 & 0x20000000) == 0;
  }
  else {
    if ((int)(uVar9 >> 0x20) == -0x70000000) {
      uVar9 = uVar9 | 0xa0000000;
      goto LAB_01eb82de;
    }
    func_0x0205ff30(&uStack_40,param_1,uVar9,0);
    if (cStack_37 != '\0') {
      return;
    }
  }
  uVar3 = uVar3 * 8 & 0x38;
  puVar12 = (undefined *)(uStack_40 & 0xfffffffffffffff8);
  lVar4 = *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  uVar5 = (uint)(-(0x100000000000000U >> uVar3) >> 0x20);
  if (cStack_38 != '\x01') {
    lVar4 = 7;
    if ((uStack_40 & 0xffffffffff000000) != 0x4000000) {
      lVar4 = 0;
    }
    lVar8 = 0xc;
    if (&UNK_03efffff < puVar12) {
      lVar8 = lVar4;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar8;
    if ((undefined *)0x1fffffff < puVar12) {
      (*(code *)PTR_DAT_0415a238)(uStack_40 >> 0x10,0x2000,&UNK_040043b0);
      pcVar1 = (code *)swi(3);
      (*pcVar1)();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + (uStack_40 >> 0x10) * 8))();
    return;
  }
  uVar9 = (ulong)((uint)(uVar9 >> 4) & 0x1ff);
  lVar8 = param_1 + uVar9 * 0x18;
  puVar10 = (undefined4 *)(lVar8 + 0x8720);
  uVar11 = (uint)puVar12;
  if (*(char *)(param_1 + 0x8736 + uVar9 * 0x18) != '\0') {
    uVar7 = *(uint *)(lVar8 + 0x8730);
    if ((uVar7 & 0x1ffffffc) == (uVar11 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar8 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar6 = (*(ushort *)(lVar8 + 0x8734) | uVar7) & 0x1ffffffc;
      uVar9 = (ulong)(uVar7 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar9))(param_1,uVar6,*puVar10,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar9))
                (param_1,uVar6 | 4,*(undefined4 *)(lVar8 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar9))
                (param_1,uVar6 | 8,*(undefined4 *)(lVar8 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar9))
                (param_1,uVar6 | 0xc,*(undefined4 *)(lVar8 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar8 + 0x8736) = 1;
  *(uint *)(lVar8 + 0x8730) = uVar11 & 0xfffff000;
  uVar7 = ((uint)*(ushort *)(lVar8 + 0x8734) | uVar11 & 0xfffff000) & 0x1ffffffc;
  uVar9 = (ulong)(uVar11 >> 0xd & 0xfff8);
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar9))(param_1,uVar7,0x10);
  *puVar10 = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar9))(param_1,uVar7 | 4,0x10);
  *(undefined4 *)(lVar8 + 0x8724) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar9))(param_1,uVar7 | 8,0x10);
  *(undefined4 *)(lVar8 + 0x8728) = uVar2;
  uVar2 = (**(code **)(param_1 + 0x28720 + uVar9))(param_1,uVar7 | 0xc,0x10);
  *(undefined4 *)(lVar8 + 0x872c) = uVar2;
code_r0x01e832b7:
  *(uint *)((long)puVar10 + (ulong)(uVar11 & 0xc)) =
       (uint)((ulong)(lVar4 << (uVar3 ^ 0x38)) >> 0x20) & uVar5 |
       ~uVar5 & *(uint *)((long)puVar10 + (ulong)(uVar11 & 0xc));
  *(undefined1 *)(lVar8 + 0x8737) = 1;
  return;
}

