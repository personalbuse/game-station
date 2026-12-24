
void FUN_01eb84d0(long param_1,uint param_2)

{
  ulong uVar1;
  code *pcVar2;
  undefined4 uVar3;
  long lVar4;
  undefined *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  int iVar9;
  long lVar10;
  ulong uVar11;
  undefined4 *puVar12;
  uint uVar13;
  undefined *puStack_38;
  undefined1 auStack_30 [8];
  
  uVar11 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  uVar6 = (uint)uVar11;
  uVar1 = uVar11 & 3;
  if ((uVar6 & 0xc0000000) == 0x80000000) {
LAB_01eb852a:
    puStack_38 = (undefined *)(ulong)((uint)uVar11 & 0x1fffffff);
    auStack_30[0] = (uVar11 & 0x20000000) == 0;
  }
  else {
    if ((int)(uVar11 >> 0x20) == -0x70000000) {
      uVar11 = uVar11 | 0xa0000000;
      goto LAB_01eb852a;
    }
    auStack_30._0_2_ = auStack_30._1_2_;
    func_0x0205ff30(&puStack_38,param_1,uVar11,0);
    if (auStack_30[1] != '\0') {
      return;
    }
  }
  iVar9 = (uVar6 & 3) << 3;
  uVar6 = -(uint)(uVar1 == 0) | (int)(0x100000000 >> iVar9) - 1U;
  puVar5 = (undefined *)((ulong)puStack_38 & 0xfffffffffffffffc);
  uVar1 = *(ulong *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  if (auStack_30[0] != '\x01') {
    lVar4 = 7;
    if (((ulong)puStack_38 & 0xffffffffff000000) != 0x4000000) {
      lVar4 = 0;
    }
    lVar10 = 0xc;
    if (&UNK_03efffff < puVar5) {
      lVar10 = lVar4;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar10;
    if ((undefined *)0x1fffffff < puVar5) {
      (*(code *)PTR_DAT_0415a238)((ulong)puStack_38 >> 0x10,0x2000,&UNK_040043b0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + ((ulong)puStack_38 >> 0x10) * 8))();
    return;
  }
  uVar11 = (ulong)((uint)(uVar11 >> 4) & 0x1ff);
  lVar4 = param_1 + uVar11 * 0x18;
  puVar12 = (undefined4 *)(lVar4 + 0x8720);
  uVar13 = (uint)puVar5;
  puStack_38 = puVar5;
  if (*(char *)(param_1 + 0x8736 + uVar11 * 0x18) != '\0') {
    uVar8 = *(uint *)(lVar4 + 0x8730);
    if ((uVar8 & 0x1ffffffc) == (uVar13 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar4 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar7 = (*(ushort *)(lVar4 + 0x8734) | uVar8) & 0x1ffffffc;
      uVar11 = (ulong)(uVar8 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar11))(param_1,uVar7,*puVar12,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar11))
                (param_1,uVar7 | 4,*(undefined4 *)(lVar4 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar11))
                (param_1,uVar7 | 8,*(undefined4 *)(lVar4 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar11))
                (param_1,uVar7 | 0xc,*(undefined4 *)(lVar4 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar4 + 0x8736) = 1;
  *(uint *)(lVar4 + 0x8730) = uVar13 & 0xfffff000;
  uVar8 = ((uint)*(ushort *)(lVar4 + 0x8734) | uVar13 & 0xfffff000) & 0x1ffffffc;
  uVar11 = (ulong)(uVar13 >> 0xd & 0xfff8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar11))(param_1,uVar8,0x10);
  *puVar12 = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar11))(param_1,uVar8 | 4,0x10);
  *(undefined4 *)(lVar4 + 0x8724) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar11))(param_1,uVar8 | 8,0x10);
  *(undefined4 *)(lVar4 + 0x8728) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar11))(param_1,uVar8 | 0xc,0x10);
  *(undefined4 *)(lVar4 + 0x872c) = uVar3;
code_r0x01e832b7:
  uVar11 = (ulong)((uint)puStack_38 & 0xc);
  *(uint *)((long)puVar12 + uVar11) =
       (uint)(uVar1 >> iVar9) & uVar6 | ~uVar6 & *(uint *)((long)puVar12 + uVar11);
  *(undefined1 *)(lVar4 + 0x8737) = 1;
  return;
}

