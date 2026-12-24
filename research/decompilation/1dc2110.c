
/* WARNING: Possible PIC construction at 0x01ec236b: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x01ec2370) */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01ec2110(long param_1,ulong param_2,uint param_3,uint param_4)

{
  undefined8 *puVar1;
  undefined4 uVar2;
  undefined1 auVar3 [32];
  long lVar4;
  ulong uVar5;
  code *pcVar6;
  double dVar7;
  double dVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  undefined8 uVar18;
  ulong uVar19;
  ulong uVar20;
  long lVar21;
  ulong uVar22;
  uint uVar23;
  undefined8 uVar24;
  ulong uVar25;
  long lVar26;
  double dVar27;
  undefined1 auVar28 [16];
  undefined1 auVar29 [16];
  
  lVar21 = *(long *)(param_1 + 0x4b288);
  uVar23 = (uint)param_2;
  if (lVar21 != 0) {
    lVar4 = *(long *)(param_1 + 0x4b280);
    lVar26 = 0;
    do {
      if ((byte)(*(char *)(lVar4 + lVar26) - 2U) < 3) {
        lVar26 = 0;
        goto LAB_01ec21b0;
      }
      lVar26 = lVar26 + 1;
    } while (lVar21 != lVar26);
  }
  if ((uVar23 & 0x7ffffff) == 0x10000) {
    param_4 = param_4 & param_3;
    uVar23 = param_4 >> 0x18;
    if (uVar23 < 0xb4) {
      if (uVar23 < 0x78) {
        if (uVar23 == 0x3c) {
          *(undefined8 *)(param_1 + 0x8a0) = 1;
        }
        else if (uVar23 == 0x4b) {
          *(undefined8 *)(param_1 + 0x8a0) = 2;
          *(ulong *)(param_1 + 0x8a8) = (ulong)(param_4 >> 7 & 7);
        }
      }
      else if (uVar23 == 0x78) {
        if (*(long *)(param_1 + 0x8a0) != 0) {
          if ((int)*(long *)(param_1 + 0x8a0) == 1) {
            lVar21 = *(long *)(param_1 + 0x4b380);
            uVar24 = *(undefined8 *)(param_1 + 0x4b388);
          }
          else {
            lVar21 = *(long *)(param_1 + 0x8a8) * 0x4000;
            auVar29._8_8_ = *(ulong *)(param_1 + 0x4b388);
            auVar29._0_8_ = lVar21;
            if (*(ulong *)(param_1 + 0x4b388) <= lVar21 + 0x3fffU) goto LAB_01ec2598;
            lVar21 = lVar21 + *(long *)(param_1 + 0x4b380);
            uVar24 = 0x4000;
          }
          (*(code *)PTR_memset_0415a700)(lVar21,0xff,uVar24);
          *(undefined8 *)(param_1 + 0x8a0) = 0;
          *(undefined1 *)(param_1 + 0x930) = 1;
          *(undefined1 *)(param_1 + 0x4b390) = 1;
          *(long *)(param_1 + 0x49a98) = *(long *)(param_1 + 0x4a920) + *(long *)(param_1 + 0x48db0)
          ;
          *(undefined1 *)(param_1 + 0x49aa0) = 1;
          goto code_r0x01ec0150;
        }
      }
      else if (uVar23 == 0xa5) {
        uVar19 = (ulong)((param_4 & 0x3ff) << 7);
        if (*(ulong *)(param_1 + 0x4b388) < uVar19 + 0x80) {
          auVar29 = (*(code *)PTR_DAT_0415a1e0)
                              (uVar19,uVar19 + 0x80,*(ulong *)(param_1 + 0x4b388),&UNK_04005f48);
LAB_01ec2598:
          (*(code *)PTR_DAT_0415a1e0)
                    (auVar29._0_8_,auVar29._0_8_ + 0x4000,auVar29._8_8_,&UNK_04005f30);
          pcVar6 = (code *)swi(3);
          (*pcVar6)();
          return;
        }
        lVar21 = *(long *)(param_1 + 0x4b380);
        auVar3 = *(undefined1 (*) [32])(param_1 + 0x8b0);
        uVar24 = *(undefined8 *)(param_1 + 0x8d0);
        uVar9 = *(undefined8 *)(param_1 + 0x8d8);
        uVar10 = *(undefined8 *)(param_1 + 0x8e0);
        uVar11 = *(undefined8 *)(param_1 + 0x8e8);
        uVar12 = *(undefined8 *)(param_1 + 0x8f0);
        uVar13 = *(undefined8 *)(param_1 + 0x8f8);
        uVar14 = *(undefined8 *)(param_1 + 0x900);
        uVar15 = *(undefined8 *)(param_1 + 0x908);
        uVar16 = *(undefined8 *)(param_1 + 0x918);
        uVar17 = *(undefined8 *)(param_1 + 0x920);
        uVar18 = *(undefined8 *)(param_1 + 0x928);
        puVar1 = (undefined8 *)(lVar21 + 0x60 + uVar19);
        *puVar1 = *(undefined8 *)(param_1 + 0x910);
        puVar1[1] = uVar16;
        puVar1[2] = uVar17;
        puVar1[3] = uVar18;
        puVar1 = (undefined8 *)(lVar21 + 0x40 + uVar19);
        *puVar1 = uVar12;
        puVar1[1] = uVar13;
        puVar1[2] = uVar14;
        puVar1[3] = uVar15;
        puVar1 = (undefined8 *)(lVar21 + 0x20 + uVar19);
        *puVar1 = uVar24;
        puVar1[1] = uVar9;
        puVar1[2] = uVar10;
        puVar1[3] = uVar11;
        *(undefined1 (*) [32])(lVar21 + uVar19) = auVar3;
        auVar3 = vpcmpeqd_avx2(auVar3,auVar3);
        *(undefined1 (*) [32])(param_1 + 0x8b0) = auVar3;
        *(undefined1 (*) [32])(param_1 + 0x8d0) = auVar3;
        *(undefined1 (*) [32])(param_1 + 0x8f0) = auVar3;
        *(undefined1 (*) [32])(param_1 + 0x910) = auVar3;
        *(undefined1 *)(param_1 + 0x930) = 1;
        *(undefined1 *)(param_1 + 0x4b390) = 1;
        goto LAB_01ec2349;
      }
    }
    else if (uVar23 < 0xe1) {
      if (uVar23 == 0xb4) {
        *(undefined1 *)(param_1 + 0x930) = 3;
      }
      else if (uVar23 == 0xd2) {
        *(undefined1 *)(param_1 + 0x930) = 1;
      }
    }
    else if (uVar23 == 0xe1) {
      *(undefined1 *)(param_1 + 0x930) = 2;
    }
    else if (uVar23 == 0xf0) {
      *(undefined1 *)(param_1 + 0x930) = 0;
    }
  }
  goto LAB_01ec2373;
  while (lVar26 = lVar26 + 1, lVar21 != lVar26) {
LAB_01ec21b0:
    if (*(char *)(lVar4 + lVar26) == '\x03') {
      param_2 = (ulong)(uVar23 & 0x7fff | (uint)(param_2 >> 3) & 0x18000);
      if (*(ulong *)(param_1 + 0x4b368) < param_2 + 4) goto LAB_01ec2373;
      goto LAB_01ec2326;
    }
  }
  lVar26 = 0;
  do {
    if (*(char *)(lVar4 + lVar26) == '\x04') {
      param_2 = (ulong)(uVar23 & 0x1ffff);
      if (*(ulong *)(param_1 + 0x4b368) < param_2 + 4) goto LAB_01ec2373;
      goto LAB_01ec2326;
    }
    lVar26 = lVar26 + 1;
  } while (lVar21 != lVar26);
  param_2 = param_2 & 0xffff;
  if (param_2 + 4 <= *(ulong *)(param_1 + 0x4b368)) {
LAB_01ec2326:
    uVar2 = *(undefined4 *)(*(long *)(param_1 + 0x4b360) + param_2);
    uVar23 = param_3 & param_4 |
             ~param_4 &
             CONCAT13((char)uVar2,
                      CONCAT12((char)((uint)uVar2 >> 8),
                               CONCAT11((char)((uint)uVar2 >> 0x10),(char)((uint)uVar2 >> 0x18))));
    *(uint *)(*(long *)(param_1 + 0x4b360) + param_2) =
         CONCAT13((char)uVar23,
                  CONCAT12((char)(uVar23 >> 8),
                           CONCAT11((char)(uVar23 >> 0x10),(char)(uVar23 >> 0x18))));
    *(undefined1 *)(param_1 + 0x4b370) = 1;
LAB_01ec2349:
    *(long *)(param_1 + 0x49a98) = *(long *)(param_1 + 0x4a920) + *(long *)(param_1 + 0x48db0);
    *(undefined1 *)(param_1 + 0x49aa0) = 1;
    goto code_r0x01ec0150;
  }
LAB_01ec2373:
  *(byte *)(param_1 + 0x4b5e0) = *(byte *)(param_1 + 0x4b5e0) | 2;
  dVar27 = (double)(*(code *)PTR_exp2_0415f5f8)((double)(*(int *)(param_1 + 0x4b5fc) + 2));
  dVar7 = (double)(*(int *)(param_1 + 0x4b5f8) + 1) + (double)(*(int *)(param_1 + 0x4b600) + 1);
  auVar28._0_8_ = _DAT_003f1028 / dVar27;
  auVar28._8_8_ = 0;
  auVar29 = vroundsd_avx(auVar28,auVar28,10);
  dVar27 = (double)(*(int *)(param_1 + 0x4b5f4) + 1) + _DAT_003f22e0;
  dVar8 = auVar29._0_8_ * _DAT_003f1ef8;
  uVar19 = *(ulong *)(param_1 + 0x4afb8);
  uVar22 = *(ulong *)(param_1 + 0x4afa0);
  uVar5 = *(ulong *)(param_1 + 0x4afa8);
  uVar25 = *(ulong *)(param_1 + 0x4afb0) ^ uVar22;
  uVar20 = uVar19 ^ uVar5;
  *(ulong *)(param_1 + 0x4afa8) = uVar5 ^ uVar25;
  *(ulong *)(param_1 + 0x4afa0) = uVar22 ^ uVar20;
  *(ulong *)(param_1 + 0x4afb0) = uVar25 ^ uVar5 << 0x11;
  *(ulong *)(param_1 + 0x4afb8) = uVar20 >> 0x13 | uVar20 << 0x2d;
  dVar7 = (dVar8 + dVar27 * auVar29._0_8_ + dVar7 + dVar7 +
          (double)((uint)(uVar19 + uVar22 >> 0x29) + (int)uVar22 & 0xf)) * _DAT_003f2578;
  uVar19 = 0;
  if (0.0 <= dVar7) {
    uVar19 = (long)(dVar7 - _DAT_003f1dc8) & (long)dVar7 >> 0x3f | (long)dVar7;
  }
  uVar22 = 0xffffffffffffffff;
  if (dVar7 <= _DAT_003f0da8) {
    uVar22 = uVar19;
  }
  *(ulong *)(param_1 + 0x49a18) = uVar22 + *(long *)(param_1 + 0x4a920);
  *(undefined1 *)(param_1 + 0x49a20) = 1;
code_r0x01ec0150:
  *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
  uVar19 = 0xffffffffffffffff;
  if ((*(char *)(param_1 + 0x499e0) != '\0') &&
     (uVar22 = *(ulong *)(param_1 + 0x499d8), uVar22 != 0xffffffffffffffff)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 0;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x499e8), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 1;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x499f8), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 2;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a08), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 3;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a18), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 4;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a28), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 5;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a38), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 6;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a48), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 7;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a58), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 8;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a68), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 9;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a78), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 10;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a88), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49a98), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49aa8), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
     (uVar22 = *(ulong *)(param_1 + 0x49ab8), uVar22 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar22;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
    uVar19 = uVar22;
  }
  if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
    *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
  }
  return;
}

