
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long FUN_03f0bc90(ulong param_1)

{
  undefined4 uVar1;
  int iVar2;
  undefined1 auVar3 [16];
  uint uVar4;
  int iVar5;
  long lVar6;
  ulong uVar7;
  long lVar8;
  long lVar9;
  ulong uVar10;
  uint *puVar11;
  uint uVar12;
  uint uVar13;
  uint *puVar14;
  uint uVar15;
  uint uVar16;
  uint uVar17;
  long lVar18;
  uint uVar19;
  ulong uVar20;
  uint uVar21;
  int iVar22;
  long lVar23;
  bool bVar24;
  undefined1 auVar25 [16];
  undefined1 auVar26 [16];
  undefined1 auVar27 [16];
  undefined1 auVar28 [16];
  undefined1 in_ZMM3 [64];
  undefined4 uStack_7c;
  long lStack_78;
  ulong uStack_70;
  undefined1 auStack_68 [16];
  undefined4 uStack_58;
  undefined4 uStack_54;
  undefined4 uStack_50;
  undefined4 uStack_4c;
  undefined4 uStack_48;
  undefined4 uStack_44;
  undefined4 uStack_40;
  undefined4 uStack_3c;
  
  puVar14 = _DAT_04192498;
  puVar11 = _DAT_04192488;
  lVar8 = _DAT_04192478;
  lVar23 = _DAT_04192470;
  if (_DAT_041d2500 < param_1) {
    _DAT_041d2500 = param_1;
  }
  uVar15 = *_DAT_04192488 & 0xfffff8;
  uVar16 = (*_DAT_04192498 & 0xfffff8) - uVar15;
  if (uVar16 != 0 && uVar15 <= (*_DAT_04192498 & 0xfffff8)) {
    uVar16 = uVar16 >> 3;
    if (_DAT_041d24d4 + uVar16 < 0x8000) {
      if ((*_DAT_041924a0 & 1) == 0) {
        uVar21 = _DAT_04192480 - 1;
        uVar16 = uVar16 + 1;
        iVar5 = _DAT_041d24d4;
        do {
          uVar15 = uVar15 & uVar21 & 0xfffffff8;
          *(undefined4 *)((long)(iVar5 * 2) * 4 + 0x41924d0) =
               *(undefined4 *)(lVar23 + (ulong)uVar15);
          *(undefined4 *)((long)(iVar5 * 2) * 4 + 0x41924d4) =
               *(undefined4 *)(lVar23 + 4 + (ulong)uVar15);
          uVar15 = uVar15 + 8;
          iVar5 = _DAT_041d24d4 + 1;
          _DAT_041d24d0 = CONCAT44(iVar5,_DAT_041d24d0);
          uVar16 = uVar16 - 1;
        } while (1 < uVar16);
      }
      else {
        uVar16 = uVar16 + 1;
        iVar5 = _DAT_041d24d4;
        do {
          uVar15 = uVar15 & 0xff8;
          uVar1 = *(undefined4 *)(lVar8 + (ulong)uVar15);
          *(uint *)((long)(iVar5 * 2) * 4 + 0x41924d0) =
               CONCAT13((char)uVar1,
                        CONCAT12((char)((uint)uVar1 >> 8),
                                 CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))))
          ;
          uVar1 = *(undefined4 *)(lVar8 + 4 + (ulong)uVar15);
          *(uint *)((long)(iVar5 * 2) * 4 + 0x41924d4) =
               CONCAT13((char)uVar1,
                        CONCAT12((char)((uint)uVar1 >> 8),
                                 CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))))
          ;
          uVar15 = uVar15 + 8;
          iVar5 = _DAT_041d24d4 + 1;
          _DAT_041d24d0 = CONCAT44(iVar5,_DAT_041d24d0);
          uVar16 = uVar16 - 1;
        } while (1 < uVar16);
      }
      if (_DAT_041d24d0 < iVar5) {
        uStack_48 = _DAT_00339120;
        uStack_44 = _DAT_00339120;
        uStack_40 = _DAT_00339120;
        uStack_3c = _DAT_00339120;
        uStack_58 = _DAT_00337320;
        uStack_54 = _DAT_00337320;
        uStack_50 = _DAT_00337320;
        uStack_4c = _DAT_00337320;
        auStack_68._4_4_ = _DAT_0033abd8;
        auStack_68._0_4_ = _DAT_0033abd8;
        auStack_68._8_4_ = _DAT_0033abd8;
        auStack_68._12_4_ = _DAT_0033abd8;
        lVar23 = 0;
        iVar22 = _DAT_041d24d0;
        uStack_70 = param_1;
        do {
          lVar8 = (long)(iVar22 * 2);
          uVar15 = *(uint *)(lVar8 * 4 + 0x41924d0);
          uVar16 = uVar15 >> 0x18 & 0x3f;
          iVar2 = *(int *)(&UNK_01290970 + (ulong)uVar16 * 4);
          if (iVar5 - (iVar22 + iVar2) < 0) {
            uVar15 = *_DAT_04192498;
            *_DAT_04192488 = uVar15;
            puVar11 = _DAT_04192490;
            goto LAB_03f0c5a9;
          }
          uVar21 = *(uint *)(lVar8 * 4 + 0x41924d4);
          if ((uVar16 < 8) ||
             (func_0x03f94bf0(_DAT_041924c8,iVar2 * 2,lVar8 * 4 + 0x41924d0), 3 < uVar16 - 0x26)) {
            if ((uVar15 & 0x38000000) == 0x8000000) {
              lVar8 = (long)_DAT_041d24d0;
              iVar5 = *(int *)(lVar8 * 8 + 0x41924d4);
              iVar22 = iVar5 << 0x12;
              uVar19 = iVar22 >> 0x14;
              if ((int)uVar19 <= (int)_DAT_041d24dc) {
                uVar19 = _DAT_041d24dc;
              }
              uVar17 = (*(int *)(lVar8 * 8 + 0x41924d0) << 0x12) >> 0x14;
              if ((int)_DAT_041d24e4 < (int)uVar17) {
                uVar17 = _DAT_041d24e4;
              }
              if (uVar17 - uVar19 == 0 || (int)uVar17 < (int)uVar19) {
                lVar18 = 0;
              }
              else if (_DAT_041d24f0 == 0) {
                lVar18 = (long)(int)(uVar17 - uVar19);
              }
              else {
                lVar18 = (long)(((int)((uVar17 - _DAT_041d24f4) + 1) >> 1) -
                               ((int)((uVar19 - _DAT_041d24f4) + 1) >> 1));
              }
              uVar7 = (ulong)(~((int)(_DAT_041d24e0 - _DAT_041d24d8) >> 0x1f) &
                             _DAT_041d24e0 - _DAT_041d24d8);
              lVar6 = (long)(((iVar5 << 2) >> 0x12) - (iVar22 >> 0x12)) *
                      (long)*(int *)(lVar8 * 8 + 0x41924e4);
              lVar9 = lVar6 + 3;
              if (-1 < lVar6) {
                lVar9 = lVar6;
              }
              uVar20 = ((long)*(int *)(lVar8 * 8 + 0x41924e0) -
                       (long)*(int *)(lVar8 * 8 + 0x41924d8)) + (lVar9 >> 2);
              uVar10 = -uVar20;
              if ((long)uVar10 < 0) {
                uVar10 = uVar20;
              }
              uVar20 = uVar10 >> 0x10;
              if (uVar7 <= uVar10 >> 0x10) {
                uVar20 = uVar7;
              }
              uVar7 = uVar20 * lVar18 >> 1;
              if (_DAT_041d24f8 != 0) {
                if (_DAT_041d24f8 == 1) {
                  uVar7 = uVar20 * lVar18 & 0xfffffffffffffffe;
                }
                else {
                  uVar7 = uVar7 * (uint)(4 << (_DAT_041d2510 & 0x1f)) + 0x3c >> 6;
                }
              }
              uVar7 = uVar7 * 3 + 0x30;
LAB_03f0c2fa:
              _DAT_041d2500 = (uVar7 >> 1) + _DAT_041d2500;
              goto LAB_03f0c30b;
            }
            if ((uVar15 & 0x3e000000) == 0x24000000) {
              uVar12 = uVar15 >> 0xc & 0xfff;
              uVar17 = uVar12 + 4;
              uVar19 = (uVar15 & 0xfff) + 4;
              if (_DAT_041d24f8 < 2) {
                uVar17 = uVar12;
                uVar19 = uVar15 & 0xfff;
              }
              uVar12 = uVar21 >> 0xe & 0x3ff;
              if ((int)uVar12 <= (int)_DAT_041d24d8) {
                uVar12 = _DAT_041d24d8;
              }
              uVar13 = uVar21 >> 2 & 0x3ff;
              if ((int)uVar13 <= (int)_DAT_041d24dc) {
                uVar13 = _DAT_041d24dc;
              }
              uVar4 = uVar17 >> 2;
              if ((int)_DAT_041d24e0 < (int)(uVar17 >> 2)) {
                uVar4 = _DAT_041d24e0;
              }
              uVar17 = uVar19 >> 2;
              if ((int)_DAT_041d24e4 < (int)(uVar19 >> 2)) {
                uVar17 = _DAT_041d24e4;
              }
              if (uVar4 - uVar12 == 0 || (int)uVar4 < (int)uVar12) {
                uVar7 = 0;
              }
              else {
                if (uVar17 - uVar13 == 0 || (int)uVar17 < (int)uVar13) {
                  lVar8 = 0;
                }
                else if (_DAT_041d24f0 == 0) {
                  lVar8 = (long)(int)(uVar17 - uVar13);
                }
                else {
                  lVar8 = (long)(((int)((uVar17 - _DAT_041d24f4) + 1) >> 1) -
                                ((int)((uVar13 - _DAT_041d24f4) + 1) >> 1));
                }
                uVar7 = (ulong)(uVar4 - uVar12) * lVar8;
              }
              if (_DAT_041d24f8 != 0) {
                if (_DAT_041d24f8 == 1) {
                  uVar7 = uVar7 * 2;
                }
                else {
                  uVar7 = uVar7 * (uint)(4 << (_DAT_041d2510 & 0x1f)) + 0x3c >> 6;
                }
              }
              if (uVar17 - uVar13 == 0 || (int)uVar17 < (int)uVar13) {
                lVar8 = 0;
              }
              else if (_DAT_041d24f0 == 0) {
                lVar8 = (long)(int)(uVar17 - uVar13);
              }
              else {
                lVar8 = (long)(((int)((uVar17 - _DAT_041d24f4) + 1) >> 1) -
                              ((int)((uVar13 - _DAT_041d24f4) + 1) >> 1));
              }
              uVar7 = (lVar8 * 0x10 + uVar7 + 0x10) * 3;
              goto LAB_03f0c2fa;
            }
            if (uVar16 != 0x30) {
              if (uVar16 != 0x36) {
                if (uVar16 - 0x33 < 2) {
                  uVar19 = uVar15 >> 0xc & 0xfff;
                  uVar17 = uVar21 >> 0xc & 0xfff;
                  if (uVar16 == 0x33) {
                    uVar7 = (ulong)((uVar17 - uVar19) + 1);
                    if (uVar17 < uVar19) {
                      uVar7 = 0;
                    }
                    uVar10 = 0x20;
                  }
                  else {
                    uVar12 = uVar15 & 0xfff;
                    uVar13 = uVar21 & 0xfff;
                    if (uVar13 < uVar12) {
                      uVar19 = 0;
                    }
                    else {
                      iVar5 = (uVar17 - uVar19 >> 2) + 1;
                      if (uVar17 < uVar19) {
                        iVar5 = 0;
                      }
                      uVar19 = ((uVar13 - uVar12 >> 2) + 1) * iVar5;
                    }
                    uVar7 = (ulong)uVar19;
                    uVar10 = (ulong)((uVar13 - uVar12 & 0xfffffffc) * 4 + 0x20);
                    if (uVar13 < uVar12) {
                      uVar10 = 0x10;
                    }
                  }
                  uVar10 = ((uint)(4 << (_DAT_041d2518 & 0x1f)) * uVar7 + 0x3c >> 6) + uVar10;
                  _DAT_041d2500 = uVar10 + _DAT_041d2500 + (uVar10 >> 1);
                }
                goto LAB_03f0c30b;
              }
              uVar17 = uVar15 >> 0xc & 0xfff;
              uVar19 = uVar17 + 4;
              uVar16 = (uVar15 & 0xfff) + 4;
              if (_DAT_041d24f8 < 2) {
                uVar19 = uVar17;
                uVar16 = uVar15 & 0xfff;
              }
              uVar17 = uVar21 >> 0xe & 0x3ff;
              if ((int)uVar17 <= (int)_DAT_041d24d8) {
                uVar17 = _DAT_041d24d8;
              }
              uVar12 = uVar21 >> 2 & 0x3ff;
              if ((int)uVar12 <= (int)_DAT_041d24dc) {
                uVar12 = _DAT_041d24dc;
              }
              uVar13 = uVar19 >> 2;
              if ((int)_DAT_041d24e0 < (int)(uVar19 >> 2)) {
                uVar13 = _DAT_041d24e0;
              }
              uVar19 = uVar16 >> 2;
              if ((int)_DAT_041d24e4 < (int)(uVar16 >> 2)) {
                uVar19 = _DAT_041d24e4;
              }
              if (uVar13 - uVar17 == 0 || (int)uVar13 < (int)uVar17) {
                uVar7 = 0;
              }
              else {
                if (uVar19 - uVar12 == 0 || (int)uVar19 < (int)uVar12) {
                  lVar8 = 0;
                }
                else if (_DAT_041d24f0 == 0) {
                  lVar8 = (long)(int)(uVar19 - uVar12);
                }
                else {
                  lVar8 = (long)(((int)((uVar19 - _DAT_041d24f4) + 1) >> 1) -
                                ((int)((uVar12 - _DAT_041d24f4) + 1) >> 1));
                }
                uVar7 = (ulong)(uVar13 - uVar17) * lVar8;
              }
              if (_DAT_041d24f8 != 0) {
                if (_DAT_041d24f8 == 1) {
                  uVar7 = uVar7 * 2;
                }
                else {
                  uVar7 = uVar7 * (uint)(4 << (_DAT_041d2510 & 0x1f)) + 0x3c >> 6;
                }
              }
              _DAT_041d2500 = _DAT_041d2500 + (uVar7 * 3 + 0x30 >> 1);
              goto code_r0x03f0be1c;
            }
            uVar15 = uVar15 >> 0xe & 0x3ff;
            uVar16 = uVar21 >> 0xe & 0x3ff;
            uVar7 = (ulong)((uVar16 - uVar15) + 1);
            if (uVar16 < uVar15) {
              uVar7 = 0;
            }
            _DAT_041d2500 = (uVar7 * 3 >> 1) + _DAT_041d2500 + 0x30;
            goto LAB_03f0be6d;
          }
          _DAT_041d2500 = _DAT_041d2500 + 0x4b;
LAB_03f0c30b:
          lVar8 = _DAT_041924c8;
          switch(uVar16) {
          case 8:
          case 9:
          case 10:
          case 0xb:
          case 0xc:
          case 0xd:
          case 0xe:
          case 0xf:
            uVar15 = (int)(uVar15 << 0x12) >> 0x12;
            uVar21 = (int)(uVar21 << 0x12) >> 0x14;
            uVar17 = 0;
            uVar16 = 0x7fffffff;
            goto code_r0x03f0be68;
          case 0x24:
          case 0x25:
          case 0x36:
code_r0x03f0be1c:
            uVar19 = uVar15 >> 0xc & 0xfff;
            uVar15 = uVar15 & 0xfff;
            uVar17 = uVar21 >> 0xe & 0x3ff;
            uVar16 = (int)(uVar19 - 1) >> 2;
            if (1 < _DAT_041d24f8) {
              uVar16 = uVar19 >> 2;
              uVar15 = uVar15 | 3;
            }
            uVar21 = uVar21 >> 2 & 0x3ff;
code_r0x03f0be68:
            func_0x03f0c5c0(uVar17,uVar16,uVar21,(int)(uVar15 - 1) >> 2);
            break;
          case 0x29:
            lStack_78 = *(long *)(_DAT_041924c8 + 0x580c0) + 1;
            *(long *)(_DAT_041924c8 + 0x580c0) = lStack_78;
            uStack_7c = 0x1000000;
            if (*(char *)(lVar8 + 0x581f1) == '\x01') {
              func_0x03f94a80();
            }
            else {
              func_0x03fa7200(lVar8 + 0x57fd8,3,&uStack_7c);
            }
            lVar23 = _DAT_041d2500 - uStack_70;
            break;
          case 0x2d:
            auVar25._4_4_ = uVar15;
            auVar25._0_4_ = uVar15;
            auVar25._8_4_ = uVar15;
            auVar25._12_4_ = uVar15;
            auVar27 = vpsrlvd_avx2(auVar25,_UNK_0032bea0);
            auVar28._4_4_ = uStack_44;
            auVar28._0_4_ = uStack_48;
            auVar28._8_4_ = uStack_40;
            auVar28._12_4_ = uStack_3c;
            auVar27 = vpand_avx(auVar27,auVar28);
            _DAT_041d24d8 = auVar27._0_8_;
            auVar26._4_4_ = uVar21;
            auVar26._0_4_ = uVar21;
            auVar26._8_4_ = uVar21;
            auVar26._12_4_ = uVar21;
            auVar27 = vpsrld_avx(auVar26,0xc);
            auVar28 = vpand_avx(auVar27,auStack_68);
            auVar3 = vpcmpeqd_avx(in_ZMM3._0_16_,in_ZMM3._0_16_);
            in_ZMM3 = ZEXT1664(auVar3);
            auVar27._0_4_ = auVar28._0_4_ + auVar3._0_4_;
            auVar27._4_4_ = auVar28._4_4_ + auVar3._4_4_;
            auVar27._8_4_ = auVar28._0_4_ + auVar3._8_4_;
            auVar27._12_4_ = auVar28._4_4_ + auVar3._12_4_;
            auVar28 = vpsrld_avx(auVar28,2);
            auVar28 = vpblendd_avx2(auVar28,auVar27,0xc);
            auVar27 = vpsrlvd_avx2(auVar26,_UNK_00326cd0);
            auVar3._4_4_ = uStack_54;
            auVar3._0_4_ = uStack_58;
            auVar3._8_4_ = uStack_50;
            auVar3._12_4_ = uStack_4c;
            auVar27 = vpand_avx(auVar27,auVar3);
            _DAT_041d24e0 = vpsravd_avx2(auVar28,_UNK_00327320);
            _DAT_041d24f0 = auVar27._0_8_;
            break;
          case 0x2f:
            _DAT_041d24f8 = uVar15 >> 0x14 & 3;
            bVar24 = (uVar15 & 0x200000) == 0;
            bRam00000000041d251c = (byte)((uVar21 & 0x10) >> 4) & bVar24;
            bRam00000000041d251d = (byte)((uVar21 & 0x20) >> 5) & bVar24;
            break;
          case 0x3d:
            _DAT_041d2518 = uVar15 >> 0x13 & 3;
            break;
          case 0x3e:
            uRam00000000041d2508 = uVar21 & 0xffffff;
            break;
          case 0x3f:
            uRam00000000041d250c = uVar21 & 0xffffff;
            _DAT_041d2510 = uVar15 >> 0x13 & 3;
            iRam00000000041d2514 = (uVar15 & 0x3ff) + 1;
          }
LAB_03f0be6d:
          iVar22 = iVar2 + _DAT_041d24d0;
          _DAT_041d24d0 = CONCAT44(_DAT_041d24d4,iVar22);
          puVar11 = _DAT_04192488;
          puVar14 = _DAT_04192498;
          iVar5 = _DAT_041d24d4;
        } while (iVar22 < _DAT_041d24d4);
      }
      else {
        lVar23 = 0;
      }
      _DAT_041d24d0 = 0;
      uVar15 = *puVar14;
LAB_03f0c5a9:
      *puVar11 = uVar15;
      return lVar23;
    }
  }
  return 0;
}

