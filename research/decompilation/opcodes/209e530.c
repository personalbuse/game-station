
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0219e530(long param_1,uint param_2)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  int iVar4;
  ushort uVar5;
  ushort uVar6;
  ushort uVar7;
  ushort uVar8;
  ushort uVar9;
  ushort uVar10;
  ushort uVar11;
  ushort uVar12;
  uint uVar13;
  uint uVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  uint uVar18;
  uint uVar19;
  uint uVar20;
  uint uVar21;
  undefined1 auVar22 [32];
  undefined1 auVar23 [32];
  
  uVar5 = *(ushort *)(param_1 + 0x46c0);
  uVar6 = *(ushort *)(param_1 + 0x46c2);
  uVar7 = *(ushort *)(param_1 + 0x46c4);
  uVar8 = *(ushort *)(param_1 + 0x46c6);
  uVar9 = *(ushort *)(param_1 + 0x46c8);
  uVar10 = *(ushort *)(param_1 + 0x46ca);
  uVar11 = *(ushort *)(param_1 + 0x46cc);
  uVar12 = *(ushort *)(param_1 + 0x46ce);
  auVar1 = *(undefined1 (*) [16])(param_1 + 0x46d0);
  iVar4 = (uint)auVar1._14_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar12;
  if ((iVar4 < 0) && ((uVar12 & 0x20) == 0)) {
    uVar13 = uVar14 | 0x20;
  }
  else {
    uVar13 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar13 = uVar14;
    }
    if ((uVar12 & 0x20) != 0) {
      uVar13 = uVar14;
    }
  }
  iVar4 = (uint)auVar1._12_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar11;
  if ((iVar4 < 0) && ((uVar11 & 0x20) == 0)) {
    uVar15 = uVar14 | 0x20;
  }
  else {
    uVar15 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar15 = uVar14;
    }
    if ((uVar11 & 0x20) != 0) {
      uVar15 = uVar14;
    }
  }
  iVar4 = (uint)auVar1._10_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar10;
  if ((iVar4 < 0) && ((uVar10 & 0x20) == 0)) {
    uVar16 = uVar14 | 0x20;
  }
  else {
    uVar16 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar16 = uVar14;
    }
    if ((uVar10 & 0x20) != 0) {
      uVar16 = uVar14;
    }
  }
  iVar4 = (uint)auVar1._8_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar9;
  if ((iVar4 < 0) && ((uVar9 & 0x20) == 0)) {
    uVar18 = uVar14 | 0x20;
  }
  else {
    uVar18 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar18 = uVar14;
    }
    if ((uVar9 & 0x20) != 0) {
      uVar18 = uVar14;
    }
  }
  iVar4 = (uint)auVar1._6_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar8;
  if ((iVar4 < 0) && ((uVar8 & 0x20) == 0)) {
    uVar19 = uVar14 | 0x20;
  }
  else {
    uVar19 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar19 = uVar14;
    }
    if ((uVar8 & 0x20) != 0) {
      uVar19 = uVar14;
    }
  }
  iVar4 = (uint)auVar1._4_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar7;
  if ((iVar4 < 0) && ((uVar7 & 0x20) == 0)) {
    uVar20 = uVar14 | 0x20;
  }
  else {
    uVar20 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar20 = uVar14;
    }
    if ((uVar7 & 0x20) != 0) {
      uVar20 = uVar14;
    }
  }
  iVar4 = (uint)auVar1._2_2_ * 0x10000;
  uVar14 = iVar4 + (uint)uVar6;
  if ((iVar4 < 0) && ((uVar6 & 0x20) == 0)) {
    uVar21 = uVar14 | 0x20;
  }
  else {
    uVar21 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar21 = uVar14;
    }
    if ((uVar6 & 0x20) != 0) {
      uVar21 = uVar14;
    }
  }
  uVar14 = auVar1._0_4_ * 0x10000 + (uint)uVar5;
  if ((auVar1._0_4_ << 0x10 < 0) && ((uVar5 & 0x20) == 0)) {
    uVar17 = uVar14 | 0x20;
  }
  else {
    uVar17 = uVar14 - 0x20;
    if ((int)uVar14 < 0x20) {
      uVar17 = uVar14;
    }
    if ((uVar5 & 0x20) != 0) {
      uVar17 = uVar14;
    }
  }
  auVar22._16_16_ = ZEXT116(1) * ZEXT416(uVar18);
  auVar22._0_16_ = ZEXT116(0) * ZEXT416(uVar18) | ZEXT116(1) * ZEXT416(uVar17);
  auVar23 = vpsrld_avx2(auVar22,0x10);
  auVar22 = vpsrad_avx2(auVar22,1);
  auVar2 = vpackusdw_avx(auVar23._0_16_,auVar23._16_16_);
  auVar1 = vpinsrw_avx(ZEXT416(uVar17),uVar21,1);
  auVar1 = vpinsrw_avx(auVar1,uVar20,2);
  auVar1 = vpinsrw_avx(auVar1,uVar19,3);
  auVar1 = vpinsrw_avx(auVar1,uVar18,4);
  auVar1 = vpinsrw_avx(auVar1,uVar16,5);
  auVar1 = vpinsrw_avx(auVar1,uVar15,6);
  auVar3 = vpinsrw_avx(auVar1,uVar13,7);
  auVar1 = vpackssdw_avx(auVar22._0_16_,auVar22._16_16_);
  auVar1 = vpand_avx(auVar1,_DAT_00330a30);
  *(undefined1 (*) [16])(param_1 + 0x46d0) = auVar2;
  *(undefined1 (*) [16])(param_1 + 0x46c0) = auVar3;
  *(undefined1 (*) [16])(param_1 + 0x3860 + (ulong)(param_2 >> 2 & 0x1f0)) = auVar1;
  return;
}

