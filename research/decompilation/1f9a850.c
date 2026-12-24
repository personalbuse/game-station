
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong FUN_0209a850(ulong param_1,uint param_2)

{
  undefined4 uVar1;
  long lVar2;
  ulong uVar3;
  ulong uVar4;
  double dVar5;
  double dVar6;
  uint uVar7;
  ulong uVar8;
  long lVar9;
  undefined *puVar10;
  ulong uVar11;
  uint extraout_EDX;
  uint uVar12;
  ulong uVar13;
  uint uVar14;
  ulong uVar15;
  undefined *puVar16;
  bool bVar17;
  double dVar18;
  undefined1 auVar19 [16];
  undefined8 in_XMM15_Qb;
  
  if ((param_2 & 0x2000) == 0) {
    uVar8 = (ulong)(param_2 & 0x1fff);
    uVar11 = uVar8 + 4;
    lVar9 = 0x970;
    if (uVar11 <= *(ulong *)(param_1 + 0x978)) goto LAB_0209a8a2;
    (*(code *)PTR_DAT_0415a1e0)();
    param_2 = (uint)uVar11;
    param_1 = uVar8;
  }
  uVar8 = (ulong)(param_2 & 0xfff);
  uVar11 = uVar8 + 4;
  lVar9 = 0x4b340;
  if (*(ulong *)(param_1 + 0x4b348) < uVar11) {
    puVar10 = &UNK_04018aa0;
    (*(code *)PTR_DAT_0415a1e0)();
    uVar12 = extraout_EDX & 0xffffff;
    uVar14 = uVar12 + (int)puVar10;
    if (uVar12 < uVar14) {
      bVar17 = (uVar11 & 0x2000) == 0;
      lVar9 = 0x4b338;
      if (bVar17) {
        lVar9 = 0x968;
      }
      uVar7 = ((uint)bVar17 << 0xc | 0xfff) & (uint)uVar11;
      uVar15 = (ulong)uVar12;
      uVar11 = *(ulong *)(uVar8 + 0x10 + lVar9);
      lVar2 = *(long *)(uVar8 + 0xa68);
      uVar3 = *(ulong *)(uVar8 + 0xa70);
      uVar4 = *(ulong *)(uVar8 + 0x4b5c8);
      uVar13 = uVar15;
      if ((uVar14 - uVar12 & 1) != 0) {
        if (uVar7 < uVar11) {
          puVar16 = (undefined *)((ulong)uVar7 + *(long *)(uVar8 + 8 + lVar9));
        }
        else {
          puVar16 = &UNK_003698f0;
        }
        if ((uVar4 ^ uVar15) < uVar3) {
          *(undefined *)(lVar2 + (uVar4 ^ uVar15)) = *puVar16;
        }
        uVar7 = uVar7 + 1;
        uVar13 = uVar15 + 1;
      }
      if ((ulong)uVar14 - 1 != uVar15) {
        do {
          puVar16 = &UNK_003698f0;
          if (uVar7 < uVar11) {
            puVar16 = (undefined *)(*(long *)(uVar8 + 8 + lVar9) + (ulong)uVar7);
          }
          if ((uVar4 ^ uVar13) < uVar3) {
            *(undefined *)(lVar2 + (uVar4 ^ uVar13)) = *puVar16;
          }
          puVar16 = &UNK_003698f0;
          if (uVar7 + 1 < uVar11) {
            puVar16 = (undefined *)((ulong)(uVar7 + 1) + *(long *)(uVar8 + 8 + lVar9));
          }
          uVar15 = uVar4 ^ uVar13 + 1;
          if (uVar15 < uVar3) {
            *(undefined *)(lVar2 + uVar15) = *puVar16;
          }
          uVar7 = uVar7 + 2;
          uVar13 = uVar13 + 2;
        } while (uVar13 != uVar14);
      }
    }
    dVar18 = (double)(*(code *)PTR_exp2_0415f5f8)((double)(*(int *)(uVar8 + 0x4b5ec) + 2));
    auVar19._0_8_ = (double)((ulong)puVar10 & 0xffffffff) / dVar18;
    auVar19._8_8_ = in_XMM15_Qb;
    auVar19 = vroundsd_avx(auVar19,auVar19,10);
    dVar18 = (double)(*(int *)(uVar8 + 0x4b5e4) + 1) + _DAT_003f22e0;
    dVar5 = (double)((ulong)puVar10 & 0xffffffff) * _UNK_003f2028;
    dVar6 = auVar19._0_8_ * _DAT_003f1ef8;
    uVar11 = *(ulong *)(uVar8 + 0x4afb8);
    uVar3 = *(ulong *)(uVar8 + 0x4afa0);
    uVar4 = *(ulong *)(uVar8 + 0x4afa8);
    uVar15 = *(ulong *)(uVar8 + 0x4afb0) ^ uVar3;
    uVar13 = uVar11 ^ uVar4;
    *(ulong *)(uVar8 + 0x4afa8) = uVar4 ^ uVar15;
    *(ulong *)(uVar8 + 0x4afa0) = uVar3 ^ uVar13;
    *(ulong *)(uVar8 + 0x4afb0) = uVar15 ^ uVar4 << 0x11;
    *(ulong *)(uVar8 + 0x4afb8) = uVar13 >> 0x13 | uVar13 << 0x2d;
    dVar18 = (dVar6 + dVar18 * auVar19._0_8_ +
                      dVar5 * ((double)(*(int *)(uVar8 + 0x4b5e8) + 1) +
                              (double)(*(int *)(uVar8 + 0x4b5f0) + 1)) +
             (double)((uint)(uVar11 + uVar3 >> 0x29) + (int)uVar3 & 0xf)) * _DAT_003f2578;
    uVar11 = 0;
    if (0.0 <= dVar18) {
      uVar11 = (long)(dVar18 - _DAT_003f1dc8) & (long)dVar18 >> 0x3f | (long)dVar18;
    }
    uVar8 = 0xffffffffffffffff;
    if (dVar18 <= _DAT_003f0da8) {
      uVar8 = uVar11;
    }
    return uVar8;
  }
LAB_0209a8a2:
  uVar1 = *(undefined4 *)(*(long *)(param_1 + lVar9) + uVar8);
  return (ulong)CONCAT13((char)uVar1,
                         CONCAT12((char)((uint)uVar1 >> 8),
                                  CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18)))
                        );
}

