
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong FUN_01e799f0(long param_1,ulong param_2)

{
  ushort uVar1;
  code *pcVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  undefined1 auVar5 [16];
  char cVar6;
  byte bVar7;
  byte bVar8;
  short sVar9;
  short sVar10;
  int iVar11;
  uint uVar12;
  ulong uVar13;
  long lVar14;
  undefined8 uVar15;
  int iVar16;
  ulong uVar17;
  long lVar18;
  ulong uVar19;
  uint uVar20;
  long lVar21;
  uint uVar22;
  ulong uVar23;
  ulong uVar24;
  long lVar25;
  long lVar26;
  long lVar27;
  short *psVar28;
  ulong uVar29;
  long lVar30;
  bool bVar31;
  double dVar32;
  undefined1 auVar33 [16];
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  undefined1 auVar36 [16];
  undefined1 auVar37 [16];
  double dVar38;
  undefined1 auVar39 [16];
  undefined1 auVar40 [16];
  undefined1 auVar41 [16];
  undefined1 auVar42 [16];
  undefined1 auVar43 [16];
  undefined1 auVar44 [16];
  undefined1 auVar45 [16];
  undefined1 auVar46 [16];
  double dStack_118;
  ulong uStack_110;
  double dStack_d8;
  ulong uStack_d0;
  long lStack_c0;
  undefined1 auStack_b8 [8];
  undefined *puStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined1 auStack_98 [32];
  undefined1 auStack_78 [32];
  undefined1 auStack_58 [32];
  
  uVar13 = (*(code *)PTR_DAT_0415f498)();
  if ((int)uVar13 == 0) goto LAB_01e7a218;
  if ((uVar13 >> 0x20 & 1) != 0) {
    lVar21 = *(long *)(param_1 + 0x1c8);
    if (lVar21 != 0) {
      lVar14 = *(long *)(param_1 + 0x1d0);
      uVar15 = *(undefined8 *)(param_1 + 0x50);
      uVar23 = *(ulong *)(param_1 + 0x58);
      uVar1 = *(ushort *)(lVar21 + 0x1502);
      do {
        uVar24 = (ulong)uVar1;
        if (uVar24 != 0) {
          lVar18 = 0;
          lVar25 = 0;
          uVar29 = 0;
          do {
            uVar19 = *(ulong *)(lVar21 + 0x1408 + lVar25);
            uVar17 = uVar19;
            if (uVar23 < uVar19) {
              uVar17 = uVar23;
            }
            iVar11 = (*(code *)PTR_memcmp_0415b110)
                               (uVar15,*(undefined8 *)(lVar21 + 0x1400 + lVar25),uVar17);
            lVar27 = uVar23 - uVar19;
            if (iVar11 != 0) {
              lVar27 = (long)iVar11;
            }
            if ((char)((0 < lVar27) - (lVar27 < 0)) != '\x01') {
              uVar24 = uVar29;
              if (0 < lVar27 == lVar27 < 0) {
                if (*(char *)(lVar21 + 0x1cc + lVar18) == '\0') {
                  if ((*(long *)(param_1 + 0x500) == 0) &&
                     (auVar33 = (*(code *)PTR_DAT_0415f4c8)(uVar13 & 0xffffffff),
                     auVar33 == *(undefined1 (*) [16])(param_1 + 0x4f0))) {
                    uVar15 = (*(code *)PTR_DAT_0415f4d0)(uVar13 & 0xffffffff);
                    *(undefined8 *)(param_1 + 0x500) = uVar15;
                  }
                }
                else if ((*(long *)(param_1 + 0x508) == 0) &&
                        (auVar33 = (*(code *)PTR_DAT_0415f4b8)(uVar13 & 0xffffffff),
                        auVar33 == *(undefined1 (*) [16])(param_1 + 0x4f0))) {
                  uVar15 = (*(code *)PTR_DAT_0415f4c0)(uVar13 & 0xffffffff);
                  *(undefined8 *)(param_1 + 0x508) = uVar15;
                }
                goto LAB_01e79cad;
              }
              break;
            }
            uVar29 = uVar29 + 1;
            lVar25 = lVar25 + 0x18;
            lVar18 = lVar18 + 0x1d0;
          } while ((ulong)((uint)uVar1 * 8) * 3 != lVar25);
        }
        bVar31 = lVar14 == 0;
        lVar14 = lVar14 + -1;
        if (bVar31) goto LAB_01e79cad;
        lVar21 = *(long *)(lVar21 + 0x1508 + uVar24 * 8);
        uVar1 = *(ushort *)(lVar21 + 0x1502);
      } while( true );
    }
    goto LAB_01e7a218;
  }
  lVar21 = *(long *)(param_1 + 0x508);
  if ((lVar21 == 0) || (lVar14 = (*(code *)PTR_DAT_0415f4a0)(uVar13 & 0xffffffff), lVar21 != lVar14)
     ) {
    lVar21 = *(long *)(param_1 + 0x500);
    if ((lVar21 == 0) ||
       (lVar14 = (*(code *)PTR_DAT_0415f4a8)(uVar13 & 0xffffffff), lVar21 != lVar14)) {
      lVar21 = *(long *)(param_1 + 0x530);
      goto joined_r0x01e79a71;
    }
    (*(code *)PTR_DAT_0415f4b0)(lVar21);
    *(undefined8 *)(param_1 + 0x500) = 0;
    lVar21 = *(long *)(param_1 + 0x530);
    if (lVar21 != 0) goto LAB_01e79a73;
LAB_01e79a85:
    lVar21 = *(long *)(param_1 + 0x528);
    if ((lVar21 == 0) ||
       (lVar14 = (*(code *)PTR_DAT_0415f4a8)(uVar13 & 0xffffffff), lVar21 != lVar14)) {
      lVar21 = *(long *)(param_1 + 0x558);
      goto joined_r0x01e79e3d;
    }
    (*(code *)PTR_DAT_0415f4b0)(lVar21);
    *(undefined8 *)(param_1 + 0x528) = 0;
    lVar21 = *(long *)(param_1 + 0x558);
    if (lVar21 != 0) goto LAB_01e79aaf;
LAB_01e79ac1:
    lVar21 = *(long *)(param_1 + 0x550);
    if ((lVar21 == 0) ||
       (lVar14 = (*(code *)PTR_DAT_0415f4a8)(uVar13 & 0xffffffff), lVar21 != lVar14)) {
      lVar21 = *(long *)(param_1 + 0x580);
    }
    else {
      (*(code *)PTR_DAT_0415f4b0)(lVar21);
      *(undefined8 *)(param_1 + 0x550) = 0;
      lVar21 = *(long *)(param_1 + 0x580);
    }
  }
  else {
    (*(code *)PTR_DAT_0415f4d8)(lVar21);
    *(undefined8 *)(param_1 + 0x508) = 0;
    lVar21 = *(long *)(param_1 + 0x530);
joined_r0x01e79a71:
    if (lVar21 == 0) goto LAB_01e79a85;
LAB_01e79a73:
    lVar14 = (*(code *)PTR_DAT_0415f4a0)(uVar13 & 0xffffffff);
    if (lVar21 != lVar14) goto LAB_01e79a85;
    (*(code *)PTR_DAT_0415f4d8)(lVar21);
    *(undefined8 *)(param_1 + 0x530) = 0;
    lVar21 = *(long *)(param_1 + 0x558);
joined_r0x01e79e3d:
    if (lVar21 == 0) goto LAB_01e79ac1;
LAB_01e79aaf:
    lVar14 = (*(code *)PTR_DAT_0415f4a0)(uVar13 & 0xffffffff);
    if (lVar21 != lVar14) goto LAB_01e79ac1;
    (*(code *)PTR_DAT_0415f4d8)(lVar21);
    *(undefined8 *)(param_1 + 0x558) = 0;
    lVar21 = *(long *)(param_1 + 0x580);
  }
  if ((lVar21 == 0) || (lVar14 = (*(code *)PTR_DAT_0415f4a0)(uVar13 & 0xffffffff), lVar21 != lVar14)
     ) {
    lVar21 = *(long *)(param_1 + 0x578);
    if ((lVar21 != 0) &&
       (lVar14 = (*(code *)PTR_DAT_0415f4a8)(uVar13 & 0xffffffff), lVar21 == lVar14)) {
      (*(code *)PTR_DAT_0415f4b0)(lVar21);
      *(undefined8 *)(param_1 + 0x578) = 0;
    }
  }
  else {
    (*(code *)PTR_DAT_0415f4d8)(lVar21);
    *(undefined8 *)(param_1 + 0x580) = 0;
  }
  goto LAB_01e7a218;
LAB_01e79f3b:
  lVar21 = *(long *)(param_1 + 0x1c8);
  if (lVar21 != 0) {
    lVar14 = *(long *)(param_1 + 0x1d0);
    uVar15 = *(undefined8 *)(param_1 + 0x80);
    uVar23 = *(ulong *)(param_1 + 0x88);
    uVar1 = *(ushort *)(lVar21 + 0x1502);
    do {
      uVar24 = (ulong)uVar1;
      if (uVar24 != 0) {
        lVar18 = 0;
        lVar25 = 0;
        uVar29 = 0;
        do {
          uVar19 = *(ulong *)(lVar21 + 0x1408 + lVar25);
          uVar17 = uVar19;
          if (uVar23 < uVar19) {
            uVar17 = uVar23;
          }
          iVar11 = (*(code *)PTR_memcmp_0415b110)
                             (uVar15,*(undefined8 *)(lVar21 + 0x1400 + lVar25),uVar17);
          lVar27 = uVar23 - uVar19;
          if (iVar11 != 0) {
            lVar27 = (long)iVar11;
          }
          if ((char)((0 < lVar27) - (lVar27 < 0)) != '\x01') {
            uVar24 = uVar29;
            if (0 < lVar27 == lVar27 < 0) {
              if (*(char *)(lVar21 + 0x1cc + lVar18) == '\0') {
                if ((*(long *)(param_1 + 0x550) == 0) &&
                   (auVar33 = (*(code *)PTR_DAT_0415f4c8)(uVar13 & 0xffffffff),
                   auVar33 == *(undefined1 (*) [16])(param_1 + 0x540))) {
                  uVar15 = (*(code *)PTR_DAT_0415f4d0)(uVar13 & 0xffffffff);
                  *(undefined8 *)(param_1 + 0x550) = uVar15;
                }
              }
              else if ((*(long *)(param_1 + 0x558) == 0) &&
                      (auVar33 = (*(code *)PTR_DAT_0415f4b8)(uVar13 & 0xffffffff),
                      auVar33 == *(undefined1 (*) [16])(param_1 + 0x540))) {
                uVar15 = (*(code *)PTR_DAT_0415f4c0)(uVar13 & 0xffffffff);
                *(undefined8 *)(param_1 + 0x558) = uVar15;
              }
              goto LAB_01e7a0a8;
            }
            break;
          }
          uVar29 = uVar29 + 1;
          lVar25 = lVar25 + 0x18;
          lVar18 = lVar18 + 0x1d0;
        } while ((ulong)((uint)uVar1 * 8) * 3 != lVar25);
      }
      bVar31 = lVar14 == 0;
      lVar14 = lVar14 + -1;
      if (bVar31) goto LAB_01e7a0a8;
      lVar21 = *(long *)(lVar21 + 0x1508 + uVar24 * 8);
      uVar1 = *(ushort *)(lVar21 + 0x1502);
    } while( true );
  }
  goto LAB_01e7a218;
  while( true ) {
    psVar28 = psVar28 + 0xc;
    lVar25 = lVar25 + 1;
    if (lVar25 == 0xe) break;
LAB_01e7a411:
    uVar20 = 1 << ((uint)lVar25 & 0x1f);
    iVar11 = *(int *)(psVar28 + -10);
    if ((~bVar8 & iVar11 == 0) == 0) {
      if (iVar11 == 2) {
        sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(psVar28 + -8));
        if (0 < (long)psVar28[-6] * (long)sVar9) {
          if (sVar9 < 0) {
            sVar10 = -sVar9;
            bVar31 = SBORROW2(0,sVar9);
            sVar9 = -sVar9;
            if (bVar31) {
              sVar9 = (-1 < sVar10) + 0x7fff;
            }
          }
          if (0x3fff < sVar9) goto LAB_01e7a4a4;
        }
      }
      else if ((iVar11 == 1) &&
              (cVar6 = (*(code *)PTR_DAT_0415f4e0)(lVar18,*(undefined4 *)(psVar28 + -8)),
              cVar6 != '\0')) {
LAB_01e7a4a4:
        uVar12 = uVar12 | uVar20;
      }
    }
    else {
      uVar22 = 0;
      if (*(char *)(lVar30 + *(int *)(psVar28 + -8)) != '\0') {
        uVar22 = uVar20;
      }
      uVar12 = uVar12 | uVar22;
    }
    iVar11 = *(int *)(psVar28 + -4);
    if (iVar11 == 0 && bVar8 == 0) {
      if (*(char *)(lVar30 + *(int *)(psVar28 + -2)) == '\0') {
        uVar20 = 0;
      }
LAB_01e7a3f4:
      uVar12 = uVar12 | uVar20;
    }
    else if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(psVar28 + -2));
      if (0 < (long)*psVar28 * (long)sVar9) {
        if (sVar9 < 0) {
          sVar10 = -sVar9;
          bVar31 = SBORROW2(0,sVar9);
          sVar9 = -sVar9;
          if (bVar31) {
            sVar9 = (-1 < sVar10) + 0x7fff;
          }
        }
        if (0x3fff < sVar9) goto LAB_01e7a3f4;
      }
    }
    else if ((iVar11 == 1) &&
            (cVar6 = (*(code *)PTR_DAT_0415f4e0)(lVar18,*(undefined4 *)(psVar28 + -2)),
            cVar6 != '\0')) goto LAB_01e7a3f4;
  }
  goto LAB_01e7acdf;
  while( true ) {
    psVar28 = psVar28 + 0xc;
    lVar25 = lVar25 + 1;
    if (lVar25 == 0xe) break;
LAB_01e7a5fc:
    uVar20 = 1 << ((uint)lVar25 & 0x1f);
    iVar11 = *(int *)(psVar28 + -0xb);
    if (iVar11 == 0 && bVar8 == 0) {
      uVar22 = 0;
      if (*(char *)(lVar30 + *(int *)(psVar28 + -9)) != '\0') {
        uVar22 = uVar20;
      }
      uVar12 = uVar12 | uVar22;
      goto LAB_01e7a6d0;
    }
    if (iVar11 == 3) {
      bVar7 = (*(code *)PTR_DAT_0415f500)(lVar26,*(undefined4 *)(psVar28 + -9));
joined_r0x01e7a6ca:
      if (bVar7 != 0) {
LAB_01e7a6cc:
        uVar12 = uVar12 | uVar20;
      }
    }
    else if (iVar11 == 5) {
      sVar9 = (*(code *)PTR_DAT_0415f4f8)(lVar26,*(undefined4 *)(psVar28 + -9));
      if (0 < (long)psVar28[-7] * (long)sVar9 || psVar28[-6] != 0) {
        iVar16 = (int)psVar28[-6];
        iVar11 = (int)sVar9;
        uVar22 = iVar16 - iVar11;
        if (iVar16 < iVar11) {
          uVar22 = iVar11 - iVar16;
        }
        if (0x3fff < (uVar22 & 0xffff)) goto LAB_01e7a6cc;
      }
    }
    else if (iVar11 == 4) {
      bVar7 = (*(code *)PTR_DAT_0415f4f0)(lVar26,*(undefined4 *)(psVar28 + -9));
      bVar7 = *(byte *)(psVar28 + -7) & bVar7;
      goto joined_r0x01e7a6ca;
    }
LAB_01e7a6d0:
    iVar11 = *(int *)(psVar28 + -5);
    if (iVar11 == 0 && bVar8 == 0) {
      if (*(char *)(lVar30 + *(int *)(psVar28 + -3)) == '\0') {
        uVar20 = 0;
      }
LAB_01e7a5e4:
      uVar12 = uVar12 | uVar20;
    }
    else if (iVar11 == 3) {
      bVar7 = (*(code *)PTR_DAT_0415f500)(lVar26,*(undefined4 *)(psVar28 + -3));
joined_r0x01e7a77e:
      if (bVar7 != 0) goto LAB_01e7a5e4;
    }
    else if (iVar11 == 5) {
      sVar9 = (*(code *)PTR_DAT_0415f4f8)(lVar26,*(undefined4 *)(psVar28 + -3));
      if (0 < (long)psVar28[-1] * (long)sVar9 || *psVar28 != 0) {
        iVar16 = (int)*psVar28;
        iVar11 = (int)sVar9;
        uVar22 = iVar16 - iVar11;
        if (iVar16 < iVar11) {
          uVar22 = iVar11 - iVar16;
        }
        if (0x3fff < (uVar22 & 0xffff)) goto LAB_01e7a5e4;
      }
    }
    else if (iVar11 == 4) {
      bVar7 = (*(code *)PTR_DAT_0415f4f0)(lVar26,*(undefined4 *)(psVar28 + -3));
      bVar7 = *(byte *)(psVar28 + -1) & bVar7;
      goto joined_r0x01e7a77e;
    }
  }
LAB_01e7acdf:
  lVar25 = *(long *)(param_1 + 0x590);
  uStack_a8 = _DAT_00340ec0;
  uStack_a0 = _UNK_00340ec8;
  auStack_98._8_8_ = _UNK_00340ed8;
  auStack_98._0_8_ = _UNK_00340ed0;
  if (lVar26 != 0) {
    dStack_118 = 0.0;
    uStack_110 = 0;
    bVar31 = false;
    lVar27 = 0;
    dStack_d8 = 0.0;
    uStack_d0 = 0;
    do {
      uVar13 = (&uStack_a8)[lVar27];
      if (0x12 < uVar13) {
LAB_01e7bcc1:
        (*(code *)PTR_DAT_0415a238)(uVar13,0x13,&UNK_04003f00);
        goto LAB_01e7bcd9;
      }
      lVar30 = lVar14 + uVar13 * 0x18;
      iVar11 = *(int *)(lVar21 + lVar30);
      dVar38 = dStack_118;
      uVar23 = uStack_110;
      if ((lVar18 == 0) || (iVar11 != 2)) {
        if (iVar11 == 0) {
          if (*(char *)(lVar25 + *(int *)(lVar21 + 4 + lVar30)) != '\x01') goto LAB_01e7b000;
          switch(uVar13) {
          case 0xe:
            iVar11 = *(int *)(lVar21 + 0xc + lVar30);
            dVar38 = _DAT_003f2430;
            uVar23 = 0;
            break;
          case 0xf:
            uVar23 = 0;
            iVar11 = *(int *)(lVar21 + 0xc + lVar30);
            dVar38 = _DAT_003f2e80;
            break;
          case 0x10:
            uStack_d0 = 0;
            iVar11 = *(int *)(lVar21 + 0xc + lVar30);
            dStack_d8 = _DAT_003f2430;
            break;
          case 0x11:
            dStack_d8 = _DAT_003f2e80;
            uStack_d0 = 0;
            goto LAB_01e7b000;
          default:
            goto LAB_01e7bca5;
          }
        }
        else {
          if (iVar11 == 5) {
            sVar9 = (*(code *)PTR_DAT_0415f4f8)(lVar26,*(undefined4 *)(lVar21 + 4 + lVar30));
            if ((long)*(short *)(lVar21 + 8 + lVar30) * (long)sVar9 < 1) {
              iVar11 = *(int *)(lVar21 + 0xc + lVar30);
            }
            else {
              if (3 < uVar13 - 0xe) goto LAB_01e7bca5;
              dVar32 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                               _DAT_00326050);
              bVar31 = true;
              dVar38 = dVar32;
              uVar23 = 0;
              uVar24 = 0;
              switch(uVar13) {
              case 0xe:
                goto LAB_01e7b000;
              case 0xf:
                dVar38 = (double)((ulong)dVar32 ^ _DAT_00330320);
                iVar11 = *(int *)(lVar21 + 0xc + lVar30);
                uVar23 = _UNK_00330328;
                break;
              case 0x11:
                dVar32 = (double)((ulong)dVar32 ^ _DAT_00330320);
                uVar24 = _UNK_00330328;
              case 0x10:
                iVar11 = *(int *)(lVar21 + 0xc + lVar30);
                dVar38 = dStack_118;
                uVar23 = uStack_110;
                dStack_d8 = dVar32;
                uStack_d0 = uVar24;
              }
            }
            goto joined_r0x01e7afdb;
          }
LAB_01e7b000:
          iVar11 = *(int *)(lVar21 + 0xc + lVar30);
        }
joined_r0x01e7afdb:
        if (lVar18 != 0) goto joined_r0x01e7aea3;
LAB_01e7b011:
        dStack_118 = dVar38;
        uStack_110 = uVar23;
        if (iVar11 == 5) {
          sVar9 = (*(code *)PTR_DAT_0415f4f8)(lVar26,*(undefined4 *)(lVar21 + 0x10 + lVar30));
          if (0 < (long)*(short *)(lVar21 + 0x14 + lVar30) * (long)sVar9) {
            uVar13 = uVar13 - 0xe;
            if (3 < uVar13) goto LAB_01e7bca5;
            dVar32 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                             _DAT_00326050);
            bVar31 = true;
            dStack_118 = dVar32;
            uStack_110 = 0;
            uVar24 = 0;
            switch(uVar13) {
            case 1:
              goto code_r0x01e7b0c9;
            case 3:
code_r0x01e7ad23:
              uStack_110 = uVar23;
              dStack_118 = dVar38;
              dVar32 = (double)((ulong)dVar32 ^ _DAT_00330320);
              uVar24 = _UNK_00330328;
              dVar38 = dStack_118;
              uVar23 = uStack_110;
            case 2:
code_r0x01e7ad2b:
              uStack_110 = uVar23;
              dStack_118 = dVar38;
              bVar31 = true;
              dStack_d8 = dVar32;
              uStack_d0 = uVar24;
            }
          }
        }
        else if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar21 + 0x10 + lVar30)) == '\x01'))
        {
          uVar13 = uVar13 - 0xe;
          switch(uVar13) {
          case 0:
            dStack_118 = _DAT_003f2430;
            uStack_110 = 0;
            break;
          case 1:
            dStack_118 = _DAT_003f2e80;
            uStack_110 = 0;
            break;
          case 2:
            dStack_d8 = _DAT_003f2430;
            uStack_d0 = 0;
            break;
          case 3:
            uStack_d0 = 0;
            dStack_d8 = _DAT_003f2e80;
            break;
          default:
            goto LAB_01e7bca5;
          }
        }
        goto LAB_01e7ad36;
      }
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar21 + 4 + lVar30));
      if (0 < (long)*(short *)(lVar21 + 8 + lVar30) * (long)sVar9) {
        if (uVar13 - 0xe < 4) {
          dVar32 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                           _DAT_00326050);
          bVar31 = true;
          dVar38 = dVar32;
          uVar23 = 0;
          uVar24 = 0;
          switch(uVar13) {
          case 0xf:
            dVar38 = (double)((ulong)dVar32 ^ _DAT_00330320);
            uVar23 = _UNK_00330328;
            break;
          case 0x11:
            dVar32 = (double)((ulong)dVar32 ^ _DAT_00330320);
            uVar24 = _UNK_00330328;
          case 0x10:
            dVar38 = dStack_118;
            uVar23 = uStack_110;
            dStack_d8 = dVar32;
            uStack_d0 = uVar24;
          }
          goto code_r0x01e7af0a;
        }
LAB_01e7bca5:
        (*(code *)PTR_DAT_0415ab08)(&UNK_004588c0,0x28,&UNK_04003df8);
        goto LAB_01e7bcc1;
      }
code_r0x01e7af0a:
      iVar11 = *(int *)(lVar21 + 0xc + lVar30);
joined_r0x01e7aea3:
      if (iVar11 != 2) goto LAB_01e7b011;
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar21 + 0x10 + lVar30));
      dStack_118 = dVar38;
      uStack_110 = uVar23;
      if (0 < (long)*(short *)(lVar21 + 0x14 + lVar30) * (long)sVar9) {
        uVar13 = uVar13 - 0xe;
        if (3 < uVar13) goto LAB_01e7bca5;
        dVar32 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                         _DAT_00326050);
        bVar31 = true;
        dStack_118 = dVar32;
        uStack_110 = 0;
        uVar24 = 0;
        switch(uVar13) {
        case 0:
          goto LAB_01e7ad36;
        case 2:
          goto code_r0x01e7ad2b;
        case 3:
          goto code_r0x01e7ad23;
        }
code_r0x01e7b0c9:
        bVar31 = true;
        dStack_118 = (double)((ulong)dVar32 ^ _DAT_00330320);
        uStack_110 = _UNK_00330328;
      }
LAB_01e7ad36:
      lVar27 = lVar27 + 1;
    } while (lVar27 != 4);
    goto LAB_01e7b73d;
  }
  iVar11 = *(int *)(lVar14 + 0x168 + lVar21);
  if (lVar18 == 0) {
    auVar33 = SUB6416(ZEXT864(0),0) << 0x40;
    if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 0x16c + lVar21)) != '\0')) {
      auVar33._8_8_ = 0;
      auVar33._0_8_ = _DAT_003f2e80;
    }
    if ((*(int *)(lVar14 + 0x174 + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 0x178 + lVar21)) != '\0')) {
      auVar33._8_8_ = 0;
      auVar33._0_8_ = _DAT_003f2e80;
    }
    if ((*(int *)(lVar14 + 0x150 + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 0x154 + lVar21)) != '\0')) {
      auVar33._8_8_ = 0;
      auVar33._0_8_ = _DAT_003f2430;
    }
    if ((*(int *)(lVar14 + 0x15c + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 0x160 + lVar21)) != '\0')) {
      auVar33._8_8_ = 0;
      auVar33._0_8_ = _DAT_003f2430;
    }
    dVar38 = 0.0;
    if ((*(int *)(lVar14 + 0x180 + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 0x184 + lVar21)) != '\0')) {
      dVar38 = _DAT_003f2430;
    }
    if ((*(int *)(lVar14 + 0x18c + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 400 + lVar21)) != '\0')) {
      dVar38 = _DAT_003f2430;
    }
    if ((*(int *)(lVar14 + 0x198 + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 0x19c + lVar21)) != '\0')) {
      dVar38 = _DAT_003f2e80;
    }
    if ((*(int *)(lVar14 + 0x1a4 + lVar21) == 0) &&
       (*(char *)(lVar25 + *(int *)(lVar14 + 0x1a8 + lVar21)) != '\0')) {
      dVar38 = _DAT_003f2e80;
    }
    auVar39._0_8_ = (ulong)dVar38 ^ _DAT_00330320;
    auVar39._8_8_ = _UNK_00330328;
    auVar40 = vunpcklpd_avx(auVar39,auVar33);
  }
  else {
    if (iVar11 == 0) {
      dStack_118 = _DAT_003f2e80;
      if (*(char *)(lVar25 + *(int *)(lVar14 + 0x16c + lVar21)) == '\0') {
        dStack_118 = 0.0;
      }
LAB_01e7b380:
      uStack_110 = 0;
      bVar31 = false;
      iVar11 = *(int *)(lVar14 + 0x174 + lVar21);
joined_r0x01e7b38d:
      if (iVar11 == 2) goto LAB_01e7b1ba;
LAB_01e7b393:
      if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 0x178 + lVar21)) != '\0')) {
        uStack_110 = 0;
        dStack_118 = _DAT_003f2e80;
      }
    }
    else {
      dStack_118 = 0.0;
      if (iVar11 != 2) goto LAB_01e7b380;
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x16c + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x170 + lVar21) * (long)sVar9) {
        dStack_118 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) |
                             _DAT_00330320);
        bVar31 = true;
        iVar11 = *(int *)(lVar14 + 0x174 + lVar21);
        uStack_110 = _UNK_00330328;
        goto joined_r0x01e7b38d;
      }
      bVar31 = false;
      dStack_118 = 0.0;
      uStack_110 = 0;
      iVar11 = *(int *)(lVar14 + 0x174 + lVar21);
      if (iVar11 != 2) goto LAB_01e7b393;
LAB_01e7b1ba:
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x178 + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x17c + lVar21) * (long)sVar9) {
        bVar31 = true;
        dStack_118 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) |
                             _DAT_00330320);
        uStack_110 = _UNK_00330328;
      }
    }
    iVar11 = *(int *)(lVar14 + 0x150 + lVar21);
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x154 + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x158 + lVar21) * (long)sVar9) {
        dStack_118 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                             _DAT_00326050);
        uStack_110 = 0;
        bVar31 = true;
      }
    }
    else if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 0x154 + lVar21)) != '\0')) {
      uStack_110 = 0;
      dStack_118 = _DAT_003f2430;
    }
    iVar11 = *(int *)(lVar14 + 0x15c + lVar21);
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x160 + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x164 + lVar21) * (long)sVar9) {
        dStack_118 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                             _DAT_00326050);
        uStack_110 = 0;
        bVar31 = true;
      }
    }
    else if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 0x160 + lVar21)) != '\0')) {
      uStack_110 = 0;
      dStack_118 = _DAT_003f2430;
    }
    iVar11 = *(int *)(lVar14 + 0x180 + lVar21);
    dStack_d8 = 0.0;
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x184 + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x188 + lVar21) * (long)sVar9) {
        bVar31 = true;
        dStack_d8 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                            _DAT_00326050);
      }
    }
    else if ((iVar11 == 0) &&
            (dStack_d8 = 0.0, *(char *)(lVar25 + *(int *)(lVar14 + 0x184 + lVar21)) != '\0')) {
      dStack_d8 = _DAT_003f2430;
    }
    iVar11 = *(int *)(lVar14 + 0x18c + lVar21);
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 400 + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x194 + lVar21) * (long)sVar9) {
        dStack_d8 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) &
                            _DAT_00326050);
        bVar31 = true;
      }
    }
    else if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 400 + lVar21)) != '\0')) {
      dStack_d8 = _DAT_003f2430;
    }
    uStack_d0 = 0;
    iVar11 = *(int *)(lVar14 + 0x198 + lVar21);
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x19c + lVar21));
      if (0 < (long)*(short *)(lVar14 + 0x1a0 + lVar21) * (long)sVar9) {
        dStack_d8 = (double)((ulong)(((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0) |
                            _DAT_00330320);
        uStack_d0 = _UNK_00330328;
        bVar31 = true;
      }
    }
    else if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 0x19c + lVar21)) != '\0')) {
      dStack_d8 = _DAT_003f2e80;
      uStack_d0 = 0;
    }
    iVar11 = *(int *)(lVar14 + 0x1a4 + lVar21);
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x1a8 + lVar21));
      if ((long)*(short *)(lVar14 + 0x1ac + lVar21) * (long)sVar9 < 1) goto LAB_01e7b73d;
      dStack_d8 = ((double)(int)sVar9 * _DAT_003f2430) / _DAT_003f15c0;
      auVar34._0_8_ = (ulong)dStack_d8 & _DAT_00326050;
      auVar34._8_8_ = 0;
      dStack_d8 = (double)((ulong)dStack_d8 | _DAT_00330320);
LAB_01e7b75a:
      dVar38 = ((double)*(int *)(lVar14 + 0x1c8 + lVar21) / _DAT_003f2040) * _DAT_003f2430;
      auVar3._8_8_ = uStack_110;
      auVar3._0_8_ = dStack_118;
      dVar32 = SQRT(dStack_118 * dStack_118 + dStack_d8 * dStack_d8);
      auVar40 = ZEXT816(0);
      if (dVar38 < dVar32) {
        dVar38 = ((dVar32 - dVar38) * _DAT_003f2430) / (_DAT_003f2430 - dVar38);
        auVar33 = vunpcklpd_avx(auVar34,auVar3);
        auVar41._8_8_ = dVar32;
        auVar41._0_8_ = dVar32;
        auVar33 = vdivpd_avx(auVar33,auVar41);
        auVar40._0_8_ = auVar33._0_8_ * dVar38;
        auVar40._8_8_ = auVar33._8_8_ * dVar38;
      }
    }
    else if ((iVar11 == 0) && (*(char *)(lVar25 + *(int *)(lVar14 + 0x1a8 + lVar21)) == '\x01')) {
      if (bVar31) {
        dStack_d8 = _DAT_003f2e80;
        auVar34._8_8_ = 0;
        auVar34._0_8_ = (ulong)_DAT_003f2430;
        goto LAB_01e7b75a;
      }
      auVar37._8_8_ = _DAT_003f2430;
      auVar37._0_8_ = _DAT_003f2430;
      auVar5._8_8_ = uStack_110;
      auVar5._0_8_ = dStack_118;
      auVar40 = vunpcklpd_avx(auVar37,auVar5);
    }
    else {
LAB_01e7b73d:
      auVar34._0_8_ = (ulong)dStack_d8 ^ _DAT_00330320;
      auVar34._8_8_ = uStack_d0 ^ _UNK_00330328;
      if (bVar31) goto LAB_01e7b75a;
      auVar4._8_8_ = uStack_110;
      auVar4._0_8_ = dStack_118;
      auVar40 = vunpcklpd_avx(auVar34,auVar4);
    }
  }
  param_1 = param_1 + param_2 * 0x28;
  auVar33 = vshufpd_avx(auVar40,auVar40,1);
  dVar38 = auVar33._0_8_;
  dVar32 = auVar40._0_8_;
  auVar35._0_8_ = SQRT(dVar32 * dVar32 + dVar38 * dVar38);
  auVar35._8_8_ = 0;
  auVar44._8_8_ = 0;
  auVar44._0_8_ = _DAT_003f1c70;
  auVar33 = vcmpsd_avx(auVar44,auVar35,1);
  auVar45._8_8_ = 0;
  auVar45._0_8_ = dVar32 * (_DAT_003f1c70 / auVar35._0_8_);
  auVar33 = vblendvpd_avx(auVar40,auVar45,auVar33);
  if (_DAT_003f1c70 < auVar35._0_8_) {
    dVar38 = dVar38 * (_DAT_003f1c70 / auVar35._0_8_);
  }
  auVar42._8_8_ = 0;
  auVar42._0_8_ = dVar38 + (double)((ulong)dVar38 & _DAT_003f1ff8 | _DAT_003f12f0);
  auVar40 = vroundsd_avx(auVar42,auVar42,0xb);
  auVar43._8_8_ = 0;
  auVar43._0_8_ = _DAT_003f33e8;
  auVar40 = vmaxsd_avx(auVar43,auVar40);
  auVar46._8_8_ = 0;
  auVar46._0_8_ = _DAT_003f2570;
  auVar40 = vminsd_avx(auVar46,auVar40);
  auVar36._8_8_ = 0;
  auVar36._0_8_ = auVar33._0_8_ + (double)((ulong)auVar33._0_8_ & _DAT_003f1ff8 | _DAT_003f12f0);
  auVar33 = vroundsd_avx(auVar36,auVar36,0xb);
  auVar33 = vmaxsd_avx(auVar43,auVar33);
  auVar33 = vminsd_avx(auVar46,auVar33);
  uVar22 = (int)auVar33._0_8_ << 0x18 | ((int)auVar40._0_8_ & 0xffU) << 0x10 | uVar12;
  uVar13 = (ulong)uVar22;
  uVar20 = *(uint *)(param_1 + 0x510);
  *(uint *)(param_1 + 0x510) = uVar22;
  if (lVar18 == 0) {
    if (lVar26 == 0) {
      return uVar13;
    }
    iVar11 = *(int *)(lVar14 + 0x1b0 + lVar21);
    if (iVar11 == 3) {
      bVar8 = (*(code *)PTR_DAT_0415f500)(lVar26,*(undefined4 *)(lVar14 + 0x1b4 + lVar21));
joined_r0x01e7ba84:
      if (bVar8 != 0) goto LAB_01e7bb86;
    }
    else if (iVar11 == 5) {
      sVar10 = (*(code *)PTR_DAT_0415f4f8)(lVar26,*(undefined4 *)(lVar14 + 0x1b4 + lVar21));
      sVar9 = *(short *)(lVar14 + 0x1ba + lVar21);
      if ((0 < (long)*(short *)(lVar14 + 0x1b8 + lVar21) * (long)sVar10) || (sVar9 != 0)) {
        iVar16 = (int)sVar9;
        iVar11 = (int)sVar10;
        uVar22 = iVar16 - iVar11;
        if (iVar16 < iVar11) {
          uVar22 = iVar11 - iVar16;
        }
        if (0x3fff < (uVar22 & 0xffff)) goto LAB_01e7bb86;
      }
    }
    else if (iVar11 == 4) {
      bVar8 = (*(code *)PTR_DAT_0415f4f0)(lVar26,*(undefined4 *)(lVar14 + 0x1b4 + lVar21));
      bVar8 = *(byte *)(lVar14 + 0x1b8 + lVar21) & bVar8;
      goto joined_r0x01e7ba84;
    }
    iVar11 = *(int *)(lVar14 + 0x1bc + lVar21);
    if (iVar11 == 3) {
      bVar8 = (*(code *)PTR_DAT_0415f500)(lVar26,*(undefined4 *)(lVar14 + 0x1c0 + lVar21));
    }
    else {
      if (iVar11 == 5) {
        sVar10 = (*(code *)PTR_DAT_0415f4f8)(lVar26,*(undefined4 *)(lVar14 + 0x1c0 + lVar21));
        sVar9 = *(short *)(lVar14 + 0x1c6 + lVar21);
        if (((long)*(short *)(lVar14 + 0x1c4 + lVar21) * (long)sVar10 < 1) && (sVar9 == 0)) {
          return uVar13;
        }
        iVar16 = (int)sVar9;
        iVar11 = (int)sVar10;
        uVar22 = iVar16 - iVar11;
        if (iVar16 < iVar11) {
          uVar22 = iVar11 - iVar16;
        }
        if ((uVar22 & 0xffff) < 0x4000) {
          return uVar13;
        }
        goto LAB_01e7bb86;
      }
      if (iVar11 != 4) {
        return uVar13;
      }
      bVar8 = (*(code *)PTR_DAT_0415f4f0)(lVar26,*(undefined4 *)(lVar14 + 0x1c0 + lVar21));
      bVar8 = *(byte *)(lVar14 + 0x1c4 + lVar21) & bVar8;
    }
  }
  else {
    iVar11 = *(int *)(lVar14 + 0x1b0 + lVar21);
    if (iVar11 == 1) {
      cVar6 = (*(code *)PTR_DAT_0415f4e0)(lVar18,*(undefined4 *)(lVar14 + 0x1b4 + lVar21));
      if (cVar6 != '\0') goto LAB_01e7bb86;
    }
    else if ((iVar11 == 2) &&
            (sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x1b4 + lVar21)),
            0 < (long)*(short *)(lVar14 + 0x1b8 + lVar21) * (long)sVar9)) {
      sVar10 = sVar9;
      if (sVar9 < 0) {
        sVar10 = -sVar9;
        if (SBORROW2(0,sVar9)) {
          sVar10 = (-1 < -sVar9) + 0x7fff;
        }
      }
      if (0x3fff < sVar10) goto LAB_01e7bb86;
    }
    iVar11 = *(int *)(lVar14 + 0x1bc + lVar21);
    if (iVar11 == 2) {
      sVar9 = (*(code *)PTR_DAT_0415f4e8)(lVar18,*(undefined4 *)(lVar14 + 0x1c0 + lVar21));
      if ((long)*(short *)(lVar14 + 0x1c4 + lVar21) * (long)sVar9 < 1) {
        return uVar13;
      }
      sVar10 = sVar9;
      if (sVar9 < 0) {
        sVar10 = -sVar9;
        if (SBORROW2(0,sVar9)) {
          sVar10 = (-1 < -sVar9) + 0x7fff;
        }
      }
      if (sVar10 < 0x4000) {
        return uVar13;
      }
      goto LAB_01e7bb86;
    }
    if (iVar11 != 1) {
      return uVar13;
    }
    bVar8 = (*(code *)PTR_DAT_0415f4e0)(lVar18,*(undefined4 *)(lVar14 + 0x1c0 + lVar21));
  }
  if (bVar8 == 0) {
    return uVar13;
  }
LAB_01e7bb86:
  auVar33 = ZEXT816(0);
  auStack_58 = ZEXT1632(auVar33);
  auStack_98 = ZEXT1632(auVar33);
  stack0xffffffffffffff4c = ZEXT1228(auVar33._4_12_);
  auStack_b8._0_4_ = 0x8000;
  auStack_78 = auStack_98;
  if (((uVar12 & 0x2000) != 0) && ((uVar20 & 0x2000) == 0)) {
    uStack_a8._4_4_ = 1;
    uStack_a0 = 0;
    (*(code *)PTR_DAT_0415f508)(auStack_b8);
  }
  if (((uVar12 & 0x1000) != 0) && ((uVar20 & 0x1000) == 0)) {
    uStack_a8._4_4_ = 2;
    (*(code *)PTR_DAT_0415f508)(auStack_b8);
  }
  if (((uVar12 & 0x10) != 0) && ((uVar20 & 0x10) == 0)) {
    uStack_a8._4_4_ = 3;
    (*(code *)PTR_DAT_0415f508)(auStack_b8);
  }
  if (((uVar12 & 0x20) != 0) && ((uVar20 & 0x20) == 0)) {
    uStack_a8._4_4_ = 4;
    (*(code *)PTR_DAT_0415f508)(auStack_b8);
  }
  if ((uVar12 & 0x200) == 0) {
    return 0;
  }
  if ((uVar20 & 0x200) != 0) {
    return 0;
  }
  uStack_a8._4_4_ = 5;
  (*(code *)PTR_DAT_0415f508)(auStack_b8);
  return 0;
LAB_01e79cad:
  lVar21 = *(long *)(param_1 + 0x1c8);
  if (lVar21 != 0) {
    lVar14 = *(long *)(param_1 + 0x1d0);
    uVar15 = *(undefined8 *)(param_1 + 0x68);
    uVar23 = *(ulong *)(param_1 + 0x70);
    uVar1 = *(ushort *)(lVar21 + 0x1502);
    do {
      uVar24 = (ulong)uVar1;
      if (uVar24 != 0) {
        lVar18 = 0;
        lVar25 = 0;
        uVar29 = 0;
        do {
          uVar19 = *(ulong *)(lVar21 + 0x1408 + lVar25);
          uVar17 = uVar19;
          if (uVar23 < uVar19) {
            uVar17 = uVar23;
          }
          iVar11 = (*(code *)PTR_memcmp_0415b110)
                             (uVar15,*(undefined8 *)(lVar21 + 0x1400 + lVar25),uVar17);
          lVar27 = uVar23 - uVar19;
          if (iVar11 != 0) {
            lVar27 = (long)iVar11;
          }
          if ((char)((0 < lVar27) - (lVar27 < 0)) != '\x01') {
            uVar24 = uVar29;
            if (0 < lVar27 == lVar27 < 0) {
              if (*(char *)(lVar21 + 0x1cc + lVar18) == '\0') {
                if ((*(long *)(param_1 + 0x528) == 0) &&
                   (auVar33 = (*(code *)PTR_DAT_0415f4c8)(uVar13 & 0xffffffff),
                   auVar33 == *(undefined1 (*) [16])(param_1 + 0x518))) {
                  uVar15 = (*(code *)PTR_DAT_0415f4d0)(uVar13 & 0xffffffff);
                  *(undefined8 *)(param_1 + 0x528) = uVar15;
                }
              }
              else if ((*(long *)(param_1 + 0x530) == 0) &&
                      (auVar33 = (*(code *)PTR_DAT_0415f4b8)(uVar13 & 0xffffffff),
                      auVar33 == *(undefined1 (*) [16])(param_1 + 0x518))) {
                uVar15 = (*(code *)PTR_DAT_0415f4c0)(uVar13 & 0xffffffff);
                *(undefined8 *)(param_1 + 0x530) = uVar15;
              }
              goto LAB_01e79f3b;
            }
            break;
          }
          uVar29 = uVar29 + 1;
          lVar25 = lVar25 + 0x18;
          lVar18 = lVar18 + 0x1d0;
        } while ((ulong)((uint)uVar1 * 8) * 3 != lVar25);
      }
      bVar31 = lVar14 == 0;
      lVar14 = lVar14 + -1;
      if (bVar31) goto LAB_01e79f3b;
      lVar21 = *(long *)(lVar21 + 0x1508 + uVar24 * 8);
      uVar1 = *(ushort *)(lVar21 + 0x1502);
    } while( true );
  }
LAB_01e7a0a8:
  lVar21 = *(long *)(param_1 + 0x1c8);
  if (lVar21 != 0) {
    lVar14 = *(long *)(param_1 + 0x1d0);
    uVar15 = *(undefined8 *)(param_1 + 0x98);
    uVar23 = *(ulong *)(param_1 + 0xa0);
    uVar1 = *(ushort *)(lVar21 + 0x1502);
    do {
      uVar24 = (ulong)uVar1;
      if (uVar24 != 0) {
        lVar18 = 0;
        lVar25 = 0;
        uVar29 = 0;
        do {
          uVar19 = *(ulong *)(lVar21 + 0x1408 + lVar25);
          uVar17 = uVar19;
          if (uVar23 < uVar19) {
            uVar17 = uVar23;
          }
          iVar11 = (*(code *)PTR_memcmp_0415b110)
                             (uVar15,*(undefined8 *)(lVar21 + 0x1400 + lVar25),uVar17);
          lVar27 = uVar23 - uVar19;
          if (iVar11 != 0) {
            lVar27 = (long)iVar11;
          }
          if ((char)((0 < lVar27) - (lVar27 < 0)) != '\x01') {
            uVar24 = uVar29;
            if (0 < lVar27 == lVar27 < 0) {
              if (*(char *)(lVar21 + 0x1cc + lVar18) == '\0') {
                if ((*(long *)(param_1 + 0x578) == 0) &&
                   (auVar33 = (*(code *)PTR_DAT_0415f4c8)(uVar13 & 0xffffffff),
                   auVar33 == *(undefined1 (*) [16])(param_1 + 0x568))) {
                  uVar15 = (*(code *)PTR_DAT_0415f4d0)(uVar13 & 0xffffffff);
                  *(undefined8 *)(param_1 + 0x578) = uVar15;
                }
              }
              else if ((*(long *)(param_1 + 0x580) == 0) &&
                      (auVar33 = (*(code *)PTR_DAT_0415f4b8)(uVar13 & 0xffffffff),
                      auVar33 == *(undefined1 (*) [16])(param_1 + 0x568))) {
                uVar15 = (*(code *)PTR_DAT_0415f4c0)(uVar13 & 0xffffffff);
                *(undefined8 *)(param_1 + 0x580) = uVar15;
              }
              goto LAB_01e7a218;
            }
            break;
          }
          uVar29 = uVar29 + 1;
          lVar25 = lVar25 + 0x18;
          lVar18 = lVar18 + 0x1d0;
        } while ((ulong)((uint)uVar1 * 8) * 3 != lVar25);
      }
      bVar31 = lVar14 == 0;
      lVar14 = lVar14 + -1;
      if (bVar31) break;
      lVar21 = *(long *)(lVar21 + 0x1508 + uVar24 * 8);
      uVar1 = *(ushort *)(lVar21 + 0x1502);
    } while( true );
  }
LAB_01e7a218:
  if (param_2 < 4) {
    lVar21 = param_1 + param_2 * 0x18;
    lStack_c0 = lVar21 + 0x48;
    lVar14 = *(long *)(param_1 + 0x1c8);
    if (lVar14 == 0) {
LAB_01e7a574:
      puStack_b0 = &UNK_01f567f0;
      auStack_b8 = (undefined1  [8])&lStack_c0;
      (*(code *)PTR_DAT_0415deb8)(&UNK_00389de0,auStack_b8);
      return 0;
    }
    lVar18 = *(long *)(param_1 + 0x1d0);
    uVar15 = *(undefined8 *)(lVar21 + 0x50);
    uVar13 = *(ulong *)(lVar21 + 0x58);
    uVar1 = *(ushort *)(lVar14 + 0x1502);
    do {
      uVar23 = (ulong)uVar1;
      if (uVar23 != 0) {
        lVar25 = -0x14;
        lVar27 = -0x16;
        lVar21 = 0;
        lVar30 = 0;
        uVar24 = 0;
        do {
          uVar29 = *(ulong *)(lVar14 + 0x1408 + lVar30);
          uVar19 = uVar29;
          if (uVar13 < uVar29) {
            uVar19 = uVar13;
          }
          iVar11 = (*(code *)PTR_memcmp_0415b110)
                             (uVar15,*(undefined8 *)(lVar14 + 0x1400 + lVar30),uVar19);
          lVar26 = uVar13 - uVar29;
          if (iVar11 != 0) {
            lVar26 = (long)iVar11;
          }
          if ((char)((0 < lVar26) - (lVar26 < 0)) != '\x01') {
            uVar23 = uVar24;
            if (0 < lVar26 == lVar26 < 0) {
              lVar18 = *(long *)(param_1 + 0x500 + param_2 * 0x28);
              lVar30 = *(long *)(param_1 + 0x590);
              bVar8 = 1;
              if (*(char *)(lVar30 + 0xe2) == '\0') {
                bVar8 = *(byte *)(lVar30 + 0xe6);
              }
              lVar26 = *(long *)(param_1 + 0x508 + param_2 * 0x28);
              if (lVar18 != 0) {
                psVar28 = (short *)(lVar14 - lVar25);
                lVar25 = 0;
                uVar12 = 0;
                goto LAB_01e7a411;
              }
              if (lVar26 != 0) {
                psVar28 = (short *)(lVar14 - lVar27);
                lVar25 = 0;
                uVar12 = 0;
                goto LAB_01e7a5fc;
              }
              uVar12 = 0;
              if (bVar8 == 0) {
                uVar12 = 0;
                uVar20 = 0;
                if (*(int *)(lVar14 + lVar21) == 0) {
                  bVar8 = *(byte *)(lVar30 + *(int *)(lVar14 + 4 + lVar21));
                  uVar12 = (uint)bVar8;
                  uVar20 = (uint)bVar8;
                  if (*(int *)(lVar14 + 0xc + lVar21) == 0) goto LAB_01e7a94a;
LAB_01e7a7bc:
                  if (*(int *)(lVar14 + 0x18 + lVar21) != 0) goto LAB_01e7a7c8;
LAB_01e7a965:
                  uVar12 = uVar12 + (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x1c + lVar21)) * 2;
                  if (*(int *)(lVar14 + 0x24 + lVar21) == 0) goto LAB_01e7a981;
LAB_01e7a7d4:
                  if (*(int *)(lVar14 + 0x30 + lVar21) != 0) goto LAB_01e7a7e0;
LAB_01e7a99e:
                  uVar12 = uVar12 + (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x34 + lVar21)) * 4;
                  if (*(int *)(lVar14 + 0x3c + lVar21) == 0) goto LAB_01e7a9ba;
LAB_01e7a7ec:
                  if (*(int *)(lVar14 + 0x48 + lVar21) != 0) goto LAB_01e7a7f8;
LAB_01e7a9d8:
                  uVar12 = uVar12 + (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x4c + lVar21)) * 8;
                  if (*(int *)(lVar14 + 0x54 + lVar21) == 0) goto LAB_01e7a9f4;
LAB_01e7a804:
                  if (*(int *)(lVar14 + 0x60 + lVar21) != 0) goto LAB_01e7a810;
LAB_01e7aa12:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 100 + lVar21)) << 4;
                  if (*(int *)(lVar14 + 0x6c + lVar21) == 0) goto LAB_01e7aa30;
LAB_01e7a81c:
                  if (*(int *)(lVar14 + 0x78 + lVar21) != 0) goto LAB_01e7a828;
LAB_01e7aa4e:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x7c + lVar21)) << 5;
                  if (*(int *)(lVar14 + 0x84 + lVar21) == 0) goto LAB_01e7aa6f;
LAB_01e7a837:
                  if (*(int *)(lVar14 + 0x90 + lVar21) != 0) goto LAB_01e7a846;
LAB_01e7aa93:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x94 + lVar21)) << 6;
                  if (*(int *)(lVar14 + 0x9c + lVar21) == 0) goto LAB_01e7aab7;
LAB_01e7a855:
                  if (*(int *)(lVar14 + 0xa8 + lVar21) != 0) goto LAB_01e7a864;
LAB_01e7aadb:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xac + lVar21)) << 7;
                  if (*(int *)(lVar14 + 0xb4 + lVar21) == 0) goto LAB_01e7aaff;
LAB_01e7a873:
                  if (*(int *)(lVar14 + 0xc0 + lVar21) != 0) goto LAB_01e7a882;
LAB_01e7ab23:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xc4 + lVar21)) << 8 | uVar12;
                  if (*(int *)(lVar14 + 0xcc + lVar21) == 0) goto LAB_01e7ab49;
LAB_01e7a891:
                  if (*(int *)(lVar14 + 0xd8 + lVar21) != 0) goto LAB_01e7a8a0;
LAB_01e7ab6f:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xdc + lVar21)) << 9 | uVar12;
                  if (*(int *)(lVar14 + 0xe4 + lVar21) == 0) goto LAB_01e7ab95;
LAB_01e7a8af:
                  if (*(int *)(lVar14 + 0xf0 + lVar21) != 0) goto LAB_01e7a8be;
LAB_01e7abbb:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xf4 + lVar21)) << 10 | uVar12
                  ;
                  if (*(int *)(lVar14 + 0xfc + lVar21) == 0) goto LAB_01e7abe1;
LAB_01e7a8cd:
                  if (*(int *)(lVar14 + 0x108 + lVar21) != 0) goto LAB_01e7a8dc;
LAB_01e7ac07:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x10c + lVar21)) << 0xb |
                           uVar12;
                  if (*(int *)(lVar14 + 0x114 + lVar21) == 0) goto LAB_01e7ac2d;
LAB_01e7a8eb:
                  if (*(int *)(lVar14 + 0x120 + lVar21) != 0) goto LAB_01e7a8fa;
LAB_01e7ac53:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x124 + lVar21)) << 0xc |
                           uVar12;
                  if (*(int *)(lVar14 + 300 + lVar21) == 0) goto LAB_01e7ac79;
LAB_01e7a909:
                  if (*(int *)(lVar14 + 0x138 + lVar21) != 0) goto LAB_01e7a918;
LAB_01e7ac9f:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x13c + lVar21)) << 0xd |
                           uVar12;
                  iVar11 = *(int *)(lVar14 + 0x144 + lVar21);
                }
                else {
                  if (*(int *)(lVar14 + 0xc + lVar21) != 0) goto LAB_01e7a7bc;
LAB_01e7a94a:
                  uVar12 = uVar20 | *(byte *)(lVar30 + *(int *)(lVar14 + 0x10 + lVar21));
                  if (*(int *)(lVar14 + 0x18 + lVar21) == 0) goto LAB_01e7a965;
LAB_01e7a7c8:
                  if (*(int *)(lVar14 + 0x24 + lVar21) != 0) goto LAB_01e7a7d4;
LAB_01e7a981:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x28 + lVar21)) * 2;
                  if (*(int *)(lVar14 + 0x30 + lVar21) == 0) goto LAB_01e7a99e;
LAB_01e7a7e0:
                  if (*(int *)(lVar14 + 0x3c + lVar21) != 0) goto LAB_01e7a7ec;
LAB_01e7a9ba:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x40 + lVar21)) << 2;
                  if (*(int *)(lVar14 + 0x48 + lVar21) == 0) goto LAB_01e7a9d8;
LAB_01e7a7f8:
                  if (*(int *)(lVar14 + 0x54 + lVar21) != 0) goto LAB_01e7a804;
LAB_01e7a9f4:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x58 + lVar21)) << 3;
                  if (*(int *)(lVar14 + 0x60 + lVar21) == 0) goto LAB_01e7aa12;
LAB_01e7a810:
                  if (*(int *)(lVar14 + 0x6c + lVar21) != 0) goto LAB_01e7a81c;
LAB_01e7aa30:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x70 + lVar21)) << 4;
                  if (*(int *)(lVar14 + 0x78 + lVar21) == 0) goto LAB_01e7aa4e;
LAB_01e7a828:
                  if (*(int *)(lVar14 + 0x84 + lVar21) != 0) goto LAB_01e7a837;
LAB_01e7aa6f:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x88 + lVar21)) << 5;
                  if (*(int *)(lVar14 + 0x90 + lVar21) == 0) goto LAB_01e7aa93;
LAB_01e7a846:
                  if (*(int *)(lVar14 + 0x9c + lVar21) != 0) goto LAB_01e7a855;
LAB_01e7aab7:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xa0 + lVar21)) << 6;
                  if (*(int *)(lVar14 + 0xa8 + lVar21) == 0) goto LAB_01e7aadb;
LAB_01e7a864:
                  if (*(int *)(lVar14 + 0xb4 + lVar21) != 0) goto LAB_01e7a873;
LAB_01e7aaff:
                  uVar12 = uVar12 | (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xb8 + lVar21)) << 7;
                  if (*(int *)(lVar14 + 0xc0 + lVar21) == 0) goto LAB_01e7ab23;
LAB_01e7a882:
                  if (*(int *)(lVar14 + 0xcc + lVar21) != 0) goto LAB_01e7a891;
LAB_01e7ab49:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xd0 + lVar21)) << 8 | uVar12;
                  if (*(int *)(lVar14 + 0xd8 + lVar21) == 0) goto LAB_01e7ab6f;
LAB_01e7a8a0:
                  if (*(int *)(lVar14 + 0xe4 + lVar21) != 0) goto LAB_01e7a8af;
LAB_01e7ab95:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0xe8 + lVar21)) << 9 | uVar12;
                  if (*(int *)(lVar14 + 0xf0 + lVar21) == 0) goto LAB_01e7abbb;
LAB_01e7a8be:
                  if (*(int *)(lVar14 + 0xfc + lVar21) != 0) goto LAB_01e7a8cd;
LAB_01e7abe1:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x100 + lVar21)) << 10 |
                           uVar12;
                  if (*(int *)(lVar14 + 0x108 + lVar21) == 0) goto LAB_01e7ac07;
LAB_01e7a8dc:
                  if (*(int *)(lVar14 + 0x114 + lVar21) != 0) goto LAB_01e7a8eb;
LAB_01e7ac2d:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x118 + lVar21)) << 0xb |
                           uVar12;
                  if (*(int *)(lVar14 + 0x120 + lVar21) == 0) goto LAB_01e7ac53;
LAB_01e7a8fa:
                  if (*(int *)(lVar14 + 300 + lVar21) != 0) goto LAB_01e7a909;
LAB_01e7ac79:
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x130 + lVar21)) << 0xc |
                           uVar12;
                  if (*(int *)(lVar14 + 0x138 + lVar21) == 0) goto LAB_01e7ac9f;
LAB_01e7a918:
                  iVar11 = *(int *)(lVar14 + 0x144 + lVar21);
                }
                if (iVar11 == 0) {
                  uVar12 = (uint)*(byte *)(lVar30 + *(int *)(lVar14 + 0x148 + lVar21)) << 0xd |
                           uVar12;
                }
              }
              goto LAB_01e7acdf;
            }
            break;
          }
          uVar24 = uVar24 + 1;
          lVar25 = lVar25 + -0x1d0;
          lVar27 = lVar27 + -0x1d0;
          lVar30 = lVar30 + 0x18;
          lVar21 = lVar21 + 0x1d0;
        } while ((ulong)((uint)uVar1 * 8) * 3 != lVar30);
      }
      bVar31 = lVar18 == 0;
      lVar18 = lVar18 + -1;
      if (bVar31) goto LAB_01e7a574;
      lVar14 = *(long *)(lVar14 + 0x1508 + uVar23 * 8);
      uVar1 = *(ushort *)(lVar14 + 0x1502);
    } while( true );
  }
LAB_01e7bcd9:
  (*(code *)PTR_DAT_0415a238)();
  pcVar2 = (code *)swi(3);
  uVar13 = (*pcVar2)();
  return uVar13;
}

