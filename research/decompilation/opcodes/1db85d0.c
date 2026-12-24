
void FUN_01eb85d0(long param_1,uint param_2)

{
  int iVar1;
  code *pcVar2;
  undefined4 uVar3;
  long lVar4;
  undefined *puVar5;
  uint uVar6;
  uint uVar7;
  uint uVar8;
  uint uVar9;
  ulong uVar10;
  long lVar11;
  undefined4 *puVar12;
  uint uVar13;
  char cVar14;
  ulong in_stack_ffffffffffffffd8;
  undefined8 in_stack_ffffffffffffffe0;
  
  uVar10 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  uVar6 = (uint)uVar10;
  if ((uVar6 & 0xc0000000) == 0x80000000) {
LAB_01eb8621:
    in_stack_ffffffffffffffd8 = (ulong)((uint)uVar10 & 0x1fffffff);
    cVar14 = (uVar10 & 0x20000000) == 0;
  }
  else {
    if ((int)(uVar10 >> 0x20) == -0x70000000) {
      uVar10 = uVar10 | 0xa0000000;
      goto LAB_01eb8621;
    }
    func_0x0205ff30(&stack0xffffffffffffffd8,param_1,uVar10,0);
    if ((char)((ulong)in_stack_ffffffffffffffe0 >> 8) != '\0') {
      return;
    }
    cVar14 = (char)in_stack_ffffffffffffffe0;
  }
  uVar7 = uVar6 * 8 & 0x18;
  uVar6 = -(int)(0x1000000L >> uVar7);
  puVar5 = (undefined *)(in_stack_ffffffffffffffd8 & 0xfffffffffffffffc);
  iVar1 = *(int *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  if (cVar14 != '\x01') {
    lVar4 = 7;
    if ((in_stack_ffffffffffffffd8 & 0xffffffffff000000) != 0x4000000) {
      lVar4 = 0;
    }
    lVar11 = 0xc;
    if (&UNK_03efffff < puVar5) {
      lVar11 = lVar4;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar11;
    if ((undefined *)0x1fffffff < puVar5) {
      (*(code *)PTR_DAT_0415a238)(in_stack_ffffffffffffffd8 >> 0x10,0x2000,&UNK_040043b0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + (in_stack_ffffffffffffffd8 >> 0x10) * 8))();
    return;
  }
  uVar10 = (ulong)((uint)(uVar10 >> 4) & 0x1ff);
  lVar4 = param_1 + uVar10 * 0x18;
  puVar12 = (undefined4 *)(lVar4 + 0x8720);
  uVar13 = (uint)puVar5;
  if (*(char *)(param_1 + 0x8736 + uVar10 * 0x18) != '\0') {
    uVar9 = *(uint *)(lVar4 + 0x8730);
    if ((uVar9 & 0x1ffffffc) == (uVar13 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar4 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar8 = (*(ushort *)(lVar4 + 0x8734) | uVar9) & 0x1ffffffc;
      uVar10 = (ulong)(uVar9 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar10))(param_1,uVar8,*puVar12,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar10))
                (param_1,uVar8 | 4,*(undefined4 *)(lVar4 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar10))
                (param_1,uVar8 | 8,*(undefined4 *)(lVar4 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar10))
                (param_1,uVar8 | 0xc,*(undefined4 *)(lVar4 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar4 + 0x8736) = 1;
  *(uint *)(lVar4 + 0x8730) = uVar13 & 0xfffff000;
  uVar9 = ((uint)*(ushort *)(lVar4 + 0x8734) | uVar13 & 0xfffff000) & 0x1ffffffc;
  uVar10 = (ulong)(uVar13 >> 0xd & 0xfff8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar10))(param_1,uVar9,0x10);
  *puVar12 = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar10))(param_1,uVar9 | 4,0x10);
  *(undefined4 *)(lVar4 + 0x8724) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar10))(param_1,uVar9 | 8,0x10);
  *(undefined4 *)(lVar4 + 0x8728) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar10))(param_1,uVar9 | 0xc,0x10);
  *(undefined4 *)(lVar4 + 0x872c) = uVar3;
code_r0x01e832b7:
  *(uint *)((long)puVar12 + (ulong)(uVar13 & 0xc)) =
       iVar1 << (uVar7 ^ 0x18) & uVar6 | ~uVar6 & *(uint *)((long)puVar12 + (ulong)(uVar13 & 0xc));
  *(undefined1 *)(lVar4 + 0x8737) = 1;
  return;
}

