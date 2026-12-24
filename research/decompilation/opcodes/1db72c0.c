
void FUN_01eb72c0(long param_1,uint param_2)

{
  undefined4 uVar1;
  code *pcVar2;
  undefined4 uVar3;
  long lVar4;
  uint uVar5;
  uint uVar6;
  long lVar7;
  ulong uVar8;
  undefined4 *puVar9;
  uint uVar10;
  char cVar11;
  undefined *in_stack_ffffffffffffffd8;
  undefined8 in_stack_ffffffffffffffe0;
  
  uVar8 = (long)(short)param_2 + *(long *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0x12 & 0xf8));
  if (((uint)uVar8 & 0xc0000000) == 0x80000000) {
LAB_01eb730a:
    in_stack_ffffffffffffffd8 = (undefined *)(ulong)((uint)uVar8 & 0x1fffffff);
    cVar11 = (uVar8 & 0x20000000) == 0;
  }
  else {
    if ((int)(uVar8 >> 0x20) == -0x70000000) {
      uVar8 = uVar8 | 0xa0000000;
      goto LAB_01eb730a;
    }
    func_0x0205ff30(&stack0xffffffffffffffd8,param_1,uVar8,0);
    if ((char)((ulong)in_stack_ffffffffffffffe0 >> 8) != '\0') {
      return;
    }
    cVar11 = (char)in_stack_ffffffffffffffe0;
  }
  uVar1 = *(undefined4 *)(param_1 + 0x48b80 + (ulong)(param_2 >> 0xd & 0xf8));
  if (cVar11 != '\x01') {
    lVar4 = 7;
    if (((ulong)in_stack_ffffffffffffffd8 & 0xffffffffff000000) != 0x4000000) {
      lVar4 = 0;
    }
    lVar7 = 0xc;
    if (&UNK_03efffff < in_stack_ffffffffffffffd8) {
      lVar7 = lVar4;
    }
    *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + lVar7;
    if ((undefined *)0x1fffffff < in_stack_ffffffffffffffd8) {
      (*(code *)PTR_DAT_0415a238)((ulong)in_stack_ffffffffffffffd8 >> 0x10,0x2000,&UNK_040043b0);
      pcVar2 = (code *)swi(3);
      (*pcVar2)();
      return;
    }
                    /* WARNING: Could not recover jumptable at 0x01e83203. Too many branches */
                    /* WARNING: Treating indirect jump as call */
    (**(code **)(param_1 + 0x38720 + ((ulong)in_stack_ffffffffffffffd8 >> 0x10) * 8))();
    return;
  }
  uVar8 = (ulong)((uint)(uVar8 >> 4) & 0x1ff);
  lVar4 = param_1 + uVar8 * 0x18;
  puVar9 = (undefined4 *)(lVar4 + 0x8720);
  uVar10 = (uint)in_stack_ffffffffffffffd8;
  if (*(char *)(param_1 + 0x8736 + uVar8 * 0x18) != '\0') {
    uVar6 = *(uint *)(lVar4 + 0x8730);
    if ((uVar6 & 0x1ffffffc) == (uVar10 & 0xfffff000)) goto code_r0x01e832b7;
    if (*(char *)(lVar4 + 0x8737) == '\x01') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x24;
      uVar5 = (*(ushort *)(lVar4 + 0x8734) | uVar6) & 0x1ffffffc;
      uVar8 = (ulong)(uVar6 >> 0xd & 0xfff8);
      (**(code **)(param_1 + 0x38720 + uVar8))(param_1,uVar5,*puVar9,0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar8))
                (param_1,uVar5 | 4,*(undefined4 *)(lVar4 + 0x8724),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar8))
                (param_1,uVar5 | 8,*(undefined4 *)(lVar4 + 0x8728),0xffffffff);
      (**(code **)(param_1 + 0x38720 + uVar8))
                (param_1,uVar5 | 0xc,*(undefined4 *)(lVar4 + 0x872c),0xffffffff);
    }
  }
  *(undefined2 *)(lVar4 + 0x8736) = 1;
  *(uint *)(lVar4 + 0x8730) = uVar10 & 0xfffff000;
  uVar6 = ((uint)*(ushort *)(lVar4 + 0x8734) | uVar10 & 0xfffff000) & 0x1ffffffc;
  uVar8 = (ulong)(uVar10 >> 0xd & 0xfff8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar6,0x10);
  *puVar9 = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar6 | 4,0x10);
  *(undefined4 *)(lVar4 + 0x8724) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar6 | 8,0x10);
  *(undefined4 *)(lVar4 + 0x8728) = uVar3;
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar8))(param_1,uVar6 | 0xc,0x10);
  *(undefined4 *)(lVar4 + 0x872c) = uVar3;
code_r0x01e832b7:
  *(undefined4 *)((long)puVar9 + (ulong)(uVar10 & 0xc)) = uVar1;
  *(undefined1 *)(lVar4 + 0x8737) = 1;
  return;
}

