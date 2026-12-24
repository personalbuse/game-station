
/* WARNING: Possible PIC construction at 0x01eb8207: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01eb820c) */

void FUN_01eb8140(long param_1,ulong param_2)

{
  ulong uVar1;
  code *pcVar2;
  undefined4 uVar3;
  long lVar4;
  uint uVar5;
  uint uVar6;
  uint uVar7;
  int iVar8;
  long lVar9;
  undefined *puVar10;
  undefined4 *puVar11;
  ulong uVar12;
  uint uVar13;
  ulong uStack_40;
  char cStack_38;
  char cStack_37;
  
  uVar12 = (long)(short)param_2 +
           *(long *)(param_1 + 0x48b80 + (ulong)((uint)(param_2 >> 0x12) & 0xf8));
  uVar5 = (uint)uVar12;
  uVar1 = uVar12 & 7;
  if ((uVar5 & 0xc0000000) == 0x80000000) {
LAB_01eb81a5:
    uStack_40 = (ulong)((uint)uVar12 & 0x1fffffff);
    cStack_38 = (uVar12 & 0x20000000) == 0;
  }
  else {
    if ((int)(uVar12 >> 0x20) == -0x70000000) {
      uVar12 = uVar12 | 0xa0000000;
      goto LAB_01eb81a5;
    }
    func_0x0205ff30(&uStack_40,param_1,uVar12,0);
    if (cStack_37 != '\0') {
      return;
    }
  }
  iVar8 = (uVar5 & 7) << 3;
  uVar5 = (uint)(-(ulong)(uVar1 == 0) >> 0x20) |
          ~(uint)((ulong)(-1L << ((ulong)(byte)-(char)iVar8 & 0x3f)) >> 0x20);
  puVar10 = (undefined *)(uStack_40 & 0xfffffffffffffff8);
  uVar1 = *(ulong *)(param_1 + 0x48b80 + (ulong)((uint)(param_2 >> 0xd) & 0xf8));
  if (cStack_38 != '\x01') {
    lVar4 = 7;
    if ((uStack_40 & 0xffffffffff000000) != 0x4000000) {
      lVar4 = 0;
    }
    lVar9 = 0xc;
    if (&UNK_03efffff < puVar10) {
      lVar9 = lVar4;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar9;
    if ((undefined *)0x1fffffff < puVar10) {
      (*(code *)PTR_DAT_0415a238)(uStack_40 >> 0x10,0x2000,&UNK_040043b0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + (uStack_40 >> 0x10) * 8))();
    return;
  }
  uVar12 = (ulong)((uint)(uVar12 >> 4) & 0x1ff);
  lVar4 = param_1 + uVar12 * 0x18;
  puVar11 = (undefined4 *)(lVar4 + 0x8720);
  uVar13 = (uint)puVar10;
  if (*(char *)(param_1 + 0x8736 + uVar12 * 0x18) != '\0') {
    uVar7 = *(uint *)(lVar4 + 0x8730);
    if ((uVar7 & 0x1ffffffc) == (uVar13 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar4 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar6 = (*(ushort *)(lVar4 + 0x8734) | uVar7) & 0x1ffffffc;
      uVar12 = (ulong)(uVar7 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar12))(param_1,uVar6,*puVar11,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar12))
                (param_1,uVar6 | 4,*(undefined4 *)(lVar4 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar12))
                (param_1,uVar6 | 8,*(undefined4 *)(lVar4 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar12))
                (param_1,uVar6 | 0xc,*(undefined4 *)(lVar4 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar4 + 0x8736) = 1;
  *(uint *)(lVar4 + 0x8730) = uVar13 & 0xfffff000;
  uVar7 = ((uint)*(ushort *)(lVar4 + 0x8734) | uVar13 & 0xfffff000) & 0x1ffffffc;
  uVar12 = (ulong)(uVar13 >> 0xd & 0xfff8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar12))(param_1,uVar7,0x10);
  *puVar11 = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar12))(param_1,uVar7 | 4,0x10);
  *(undefined4 *)(lVar4 + 0x8724) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar12))(param_1,uVar7 | 8,0x10);
  *(undefined4 *)(lVar4 + 0x8728) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar12))(param_1,uVar7 | 0xc,0x10);
  *(undefined4 *)(lVar4 + 0x872c) = uVar3;
code_r0x01e832b7:
  *(uint *)((long)puVar11 + (ulong)(uVar13 & 0xc)) =
       (uint)((uVar1 >> iVar8) >> 0x20) & uVar5 |
       ~uVar5 & *(uint *)((long)puVar11 + (ulong)(uVar13 & 0xc));
  *(undefined1 *)(lVar4 + 0x8737) = 1;
  return;
}

