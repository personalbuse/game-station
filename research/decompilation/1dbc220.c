
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01ebc220(long param_1,uint param_2,uint param_3,uint param_4)

{
  undefined4 uVar1;
  long lVar2;
  code *pcVar3;
  long lVar4;
  ulong uVar5;
  uint *puVar6;
  ulong uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  long lVar12;
  uint uVar13;
  undefined4 *puVar14;
  undefined4 *puVar15;
  uint *puVar16;
  ulong uVar17;
  undefined8 uVar18;
  long lVar19;
  undefined4 *puVar20;
  bool bVar21;
  undefined1 auVar22 [32];
  undefined1 auVar23 [32];
  
  uVar13 = param_2 >> 2 & 0x3fff;
  uVar9 = (ulong)uVar13;
  if (uVar13 == 1) {
    uVar13 = *(uint *)(param_1 + 0xa40);
    lVar19 = func_0x0212f0a0(param_1);
    uVar9 = *(ulong *)(param_1 + 0x4afb8);
    uVar7 = *(ulong *)(param_1 + 0x4afa0);
    uVar11 = *(ulong *)(param_1 + 0x4afa8);
    uVar17 = *(ulong *)(param_1 + 0x4afb0) ^ uVar7;
    uVar8 = uVar9 ^ uVar11;
    *(ulong *)(param_1 + 0x4afa8) = uVar11 ^ uVar17;
    *(ulong *)(param_1 + 0x4afa0) = uVar7 ^ uVar8;
    *(ulong *)(param_1 + 0x4afb0) = uVar17 ^ uVar11 << 0x11;
    *(ulong *)(param_1 + 0x4afb8) = uVar8 >> 0x13 | uVar8 << 0x2d;
    *(undefined8 *)(param_1 + 0xa30) = 0;
    *(ulong *)(param_1 + 0xa38) = (ulong)(uVar13 & 0xffffff);
    *(byte *)(param_1 + 0xa58) = *(byte *)(param_1 + 0xa58) | 1;
    *(ulong *)(param_1 + 0x499f8) =
         (ulong)((uint)(uVar9 + uVar7 >> 0x29) + (int)uVar7 & 0xff) + lVar19 +
         *(long *)(param_1 + 0x4a920);
    *(undefined1 *)(param_1 + 0x49a00) = 1;
    goto LAB_01ebc6f4;
  }
  if (uVar13 != 4) {
    if (uVar13 == 6) {
      *(byte *)(param_1 + 0xa59) = *(byte *)(param_1 + 0xa59) & 0xef;
      uVar13 = *(uint *)(param_1 + 0x4af38) & 0xfffffffd;
      *(uint *)(param_1 + 0x4af38) = uVar13;
      if ((*(uint *)(param_1 + 0x4af3c) & uVar13) == 0) {
        *(byte *)(param_1 + 0x4a941) = *(byte *)(param_1 + 0x4a941) & 0xfb;
      }
    }
    else {
      if (6 < uVar13) {
        (*(code *)PTR_DAT_0415a238)(uVar9,7,&UNK_04005e88);
        pcVar3 = (code *)swi(3);
        (*pcVar3)();
        return;
      }
      *(uint *)(param_1 + 0xa40 + uVar9 * 4) =
           param_3 & param_4 | ~param_4 & *(uint *)(param_1 + 0xa40 + uVar9 * 4);
    }
    return;
  }
  uVar7 = (ulong)(param_3 & 0x7fc);
  uVar9 = 0x7c0;
  if (0x7c0 < uVar7) {
    uVar9 = uVar7;
  }
  uVar11 = 0x7c0;
  if (uVar7 < 0x7c0) {
    uVar11 = uVar7;
  }
  uVar18 = 2;
  lVar19 = 0xc1c;
  if (uVar9 < uVar11 + 0x40) {
    lVar4 = param_1 + 0xa0;
    puVar20 = (undefined4 *)(lVar4 + uVar9);
    if (puVar20 != (undefined4 *)0x0) {
      uVar11 = (uVar11 - uVar9) + 0x40;
      uVar13 = *(uint *)(param_1 + 0xa40) & 0xffffff;
      (*(code *)PTR_DAT_0415f520)(((int)uVar9 - (param_3 & 0x7fc)) + uVar13,uVar11 & 0xffffffff,0);
      uVar18 = 1;
      lVar19 = 6000;
      uVar11 = uVar11 & 0x7ffffffffffffffc;
      if (uVar11 != 0) {
        lVar2 = *(long *)(param_1 + 0xa68);
        uVar8 = *(ulong *)(param_1 + 0xa70);
        if (uVar11 - 4 < 0x1c) {
          uVar10 = 0;
          puVar15 = puVar20;
        }
        else {
          uVar5 = (uVar11 - 4 >> 2) + 1;
          uVar10 = uVar5 & 0x7ffffffffffffff8;
          puVar15 = puVar20 + uVar10;
          lVar12 = uVar13 - uVar7;
          lVar19 = lVar2 + lVar12;
          auVar22._16_16_ = _DAT_0032ea80;
          auVar22._0_16_ = _DAT_0032ea80;
          uVar17 = uVar10;
          do {
            puVar16 = (uint *)(lVar19 + uVar9);
            if (uVar8 < uVar9 + lVar12 + 4) {
              puVar16 = (uint *)&UNK_003332b0;
            }
            if (0xfffffffffffffffb < uVar9 + lVar12) {
              puVar16 = (uint *)&UNK_003332b0;
            }
            puVar6 = (uint *)(lVar19 + 0x10 + uVar9);
            if (uVar8 < uVar9 + 0x14 + lVar12) {
              puVar6 = (uint *)&UNK_003332b0;
            }
            if (0xfffffffffffffffb < uVar9 + 0x10 + lVar12) {
              puVar6 = (uint *)&UNK_003332b0;
            }
            auVar23._16_16_ = ZEXT116(1) * ZEXT416(*puVar6);
            auVar23._0_16_ = ZEXT116(0) * ZEXT416(*puVar6) | ZEXT116(1) * ZEXT416(*puVar16);
            auVar23 = vpshufb_avx2(auVar23,auVar22);
            *(undefined1 (*) [32])(lVar4 + uVar9) = auVar23;
            lVar19 = lVar19 + 0x20;
            lVar12 = lVar12 + 0x20;
            lVar4 = lVar4 + 0x20;
            uVar17 = uVar17 - 8;
          } while (uVar17 != 0);
          uVar18 = 1;
          lVar19 = 6000;
          if (uVar5 == uVar10) goto LAB_01ebc667;
        }
        lVar19 = 6000;
        uVar18 = 1;
        uVar7 = (uVar9 + uVar10 * 4 + (ulong)uVar13) - uVar7;
        do {
          puVar14 = (undefined4 *)(lVar2 + uVar7);
          if (uVar8 < uVar7 + 4) {
            puVar14 = (undefined4 *)&UNK_003332b0;
          }
          bVar21 = 0xfffffffffffffffb < uVar7;
          uVar7 = uVar7 + 4;
          if (bVar21) {
            puVar14 = (undefined4 *)&UNK_003332b0;
          }
          uVar1 = *puVar14;
          *puVar15 = CONCAT13((char)uVar1,
                              CONCAT12((char)((uint)uVar1 >> 8),
                                       CONCAT11((char)((uint)uVar1 >> 0x10),
                                                (char)((uint)uVar1 >> 0x18))));
          puVar15 = puVar15 + 1;
        } while (puVar15 != (undefined4 *)((long)puVar20 + uVar11));
      }
    }
  }
LAB_01ebc667:
  uVar9 = *(ulong *)(param_1 + 0x4afb8);
  uVar7 = *(ulong *)(param_1 + 0x4afa0);
  uVar11 = *(ulong *)(param_1 + 0x4afa8);
  uVar17 = *(ulong *)(param_1 + 0x4afb0) ^ uVar7;
  uVar8 = uVar9 ^ uVar11;
  *(ulong *)(param_1 + 0x4afa8) = uVar11 ^ uVar17;
  *(ulong *)(param_1 + 0x4afa0) = uVar7 ^ uVar8;
  *(ulong *)(param_1 + 0x4afb0) = uVar17 ^ uVar11 << 0x11;
  *(ulong *)(param_1 + 0x4afb8) = uVar8 >> 0x13 | uVar8 << 0x2d;
  *(undefined8 *)(param_1 + 0xa30) = uVar18;
  *(byte *)(param_1 + 0xa58) = *(byte *)(param_1 + 0xa58) | 1;
  *(ulong *)(param_1 + 0x499f8) =
       (ulong)((uint)(uVar9 + uVar7 >> 0x29) + (int)uVar7 & 0xff) + lVar19 +
       *(long *)(param_1 + 0x4a920);
  *(undefined1 *)(param_1 + 0x49a00) = 1;
LAB_01ebc6f4:
  *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
  uVar9 = 0xffffffffffffffff;
  if ((*(char *)(param_1 + 0x499e0) != '\0') &&
     (uVar7 = *(ulong *)(param_1 + 0x499d8), uVar7 != 0xffffffffffffffff)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x499e8), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 1;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x499f8), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 2;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a08), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 3;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a18), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 4;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a28), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 5;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a38), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 6;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a48), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 7;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a58), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 8;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a68), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 9;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a78), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 10;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a88), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49a98), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49aa8), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
     (uVar7 = *(ulong *)(param_1 + 0x49ab8), uVar7 < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = uVar7;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
    uVar9 = uVar7;
  }
  if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar9)) {
    *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
    *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
  }
  return;
}

