
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_01e80790(long param_1,uint *param_2)

{
  undefined4 uVar1;
  long lVar2;
  code *pcVar3;
  undefined8 uVar4;
  undefined1 auVar5 [32];
  undefined1 auVar6 [32];
  undefined1 auVar7 [16];
  uint uVar8;
  int iVar9;
  int iVar10;
  int iVar11;
  int iVar12;
  int iVar13;
  int iVar14;
  uint uVar15;
  uint uVar16;
  ulong uVar17;
  uint uVar18;
  ulong uVar19;
  uint uVar20;
  uint uVar21;
  int iVar22;
  uint *puVar23;
  undefined4 *puVar24;
  uint uVar25;
  uint uVar26;
  ulong uVar27;
  uint *puVar28;
  int iVar29;
  uint uVar30;
  long lVar31;
  uint uVar32;
  uint uVar33;
  long lVar34;
  ulong uVar35;
  int iVar36;
  undefined1 uVar37;
  uint uVar38;
  int iVar39;
  int iVar40;
  uint uVar41;
  bool bVar42;
  undefined1 auVar43 [32];
  undefined1 auVar44 [32];
  undefined1 auVar45 [32];
  undefined1 auVar46 [32];
  undefined1 auVar47 [32];
  undefined1 in_ZMM5 [64];
  undefined1 auVar48 [32];
  undefined1 auVar49 [16];
  undefined1 auVar50 [32];
  undefined1 auVar51 [32];
  undefined1 auVar52 [32];
  ushort uStack_a0;
  
  uVar38 = *param_2;
  uVar15 = param_2[1];
  uVar20 = uVar38 & 0xff8;
  lVar31 = (ulong)uVar20 + 8;
  uVar18 = uVar38 >> 0xc & 0xff;
  uVar38 = uVar38 >> 0x17;
  uVar19 = (ulong)(param_2[2] & 0xfffff8);
  uVar41 = uVar15 & 0xff8;
  uVar21 = uVar15 & 0x1000;
  iVar39 = uVar38 * 8;
  uVar8 = (uint)lVar31;
  iVar14 = (uVar8 + uVar38 * 8) * (uVar18 + 1) + uVar38 * -8;
  uVar38 = param_2[3];
  if ((char)uVar38 == '\x02') {
    (*(code *)PTR_DAT_0415f520)(uVar19,iVar14,1);
    lVar34 = _DAT_003f1a00;
    iVar13 = _UNK_0032de0c;
    iVar12 = _UNK_0032de08;
    iVar11 = _UNK_0032de04;
    iVar10 = _DAT_0032de00;
    iVar40 = _UNK_00326d54;
    iVar14 = _DAT_00326d50;
    lVar2 = *(long *)(param_1 + 0xa68);
    uVar17 = *(ulong *)(param_1 + 0xa70);
    uVar20 = (uVar20 >> 2) + 1;
    auVar46._8_8_ = uVar17;
    auVar46._0_8_ = uVar17;
    auVar46._16_8_ = uVar17;
    auVar46._24_8_ = uVar17;
    uVar25 = 0;
    auVar43._16_16_ = _DAT_00331690;
    auVar43._0_16_ = _DAT_00331690;
    auVar47._8_8_ = _DAT_003f1ff8;
    auVar47._0_8_ = _DAT_003f1ff8;
    auVar47._16_8_ = _DAT_003f1ff8;
    auVar47._24_8_ = _DAT_003f1ff8;
    auVar44 = vpcmpeqd_avx2(in_ZMM5._0_32_,in_ZMM5._0_32_);
    auVar48._16_16_ = _DAT_0032ea80;
    auVar48._0_16_ = _DAT_0032ea80;
    do {
      uVar32 = (uVar41 & 0xfff) + uVar21;
      uVar26 = 0x1ffd;
      if (0x1ffd < uVar32) {
        uVar26 = uVar32;
      }
      uVar26 = (uVar26 - (uVar41 & 0xfff)) + ((int)(uVar15 << 0x13) >> 0x13 & 0xfffff000U | 3) >> 2;
      if (uVar20 <= uVar26) {
        uVar26 = uVar20;
      }
      uVar30 = 0;
      if (0x1f < uVar26) {
        iVar36 = 0x1ffd - uVar32;
        if (0x1ffd < uVar32) {
          iVar36 = 0;
        }
        uVar32 = iVar36 + 3U >> 2;
        if (uVar20 <= uVar32) {
          uVar32 = uVar20;
        }
        uVar16 = (uint)uVar19;
        if (((ushort)(uVar32 << 2) <= (~(ushort)uVar41 & 0xfff)) && (!CARRY4(uVar32 << 2,uVar16))) {
          uVar32 = uVar26 + 1 & 7;
          if (uVar32 == 0) {
            uVar32 = 8;
          }
          iVar29 = (uVar26 + 1) - uVar32;
          uVar30 = iVar29 * 4;
          uVar33 = uVar41 + iVar29 * 4;
          iVar36 = ~uVar26 + uVar32;
          do {
            iVar9 = (int)uVar19;
            iVar22 = iVar9 + 0x14;
            auVar49._4_4_ = iVar9;
            auVar49._0_4_ = iVar9;
            auVar49._8_4_ = iVar9;
            auVar49._12_4_ = iVar9;
            auVar45 = vpermd_avx2(auVar43,ZEXT1632(auVar49));
            auVar7._0_4_ = auVar45._0_4_ + iVar10;
            auVar7._4_4_ = auVar45._4_4_ + iVar11;
            auVar7._8_4_ = auVar45._8_4_ + iVar12;
            auVar7._12_4_ = auVar45._12_4_ + iVar13;
            auVar51._16_4_ = auVar45._16_4_ + iVar10;
            auVar51._0_16_ = auVar7;
            auVar51._20_4_ = auVar45._20_4_ + iVar11;
            auVar51._24_4_ = auVar45._24_4_ + iVar12;
            auVar51._28_4_ = auVar45._28_4_ + iVar13;
            auVar7 = vpblendd_avx2(auVar7,auVar49,1);
            auVar52._4_4_ = iVar22;
            auVar52._0_4_ = iVar22;
            auVar52._8_4_ = iVar22;
            auVar52._12_4_ = iVar22;
            auVar52._16_4_ = iVar22;
            auVar52._20_4_ = iVar22;
            auVar52._24_4_ = iVar22;
            auVar52._28_4_ = iVar22;
            auVar45 = vpunpckldq_avx2(auVar51,auVar52);
            uVar4 = CONCAT44(iVar9 + iVar40,iVar9 + iVar14);
            auVar50._8_8_ = uVar4;
            auVar50._0_8_ = uVar4;
            auVar50._16_8_ = uVar4;
            auVar50._24_8_ = uVar4;
            auVar45 = vpunpcklqdq_avx2(auVar45,auVar50);
            auVar51 = vpmovzxdq_avx2(auVar45._16_16_);
            auVar45 = vpmovzxdq_avx2(auVar7);
            auVar5._0_8_ = auVar45._0_8_ + lVar34;
            auVar5._8_8_ = auVar45._8_8_ + lVar34;
            auVar5._16_8_ = auVar45._16_8_ + lVar34;
            auVar5._24_8_ = auVar45._24_8_ + lVar34;
            auVar45 = vpcmpgtq_avx2(auVar5,auVar46 ^ auVar47);
            auVar6._0_8_ = auVar51._0_8_ + lVar34;
            auVar6._8_8_ = auVar51._8_8_ + lVar34;
            auVar6._16_8_ = auVar51._16_8_ + lVar34;
            auVar6._24_8_ = auVar51._24_8_ + lVar34;
            auVar51 = vpcmpgtq_avx2(auVar6,auVar46 ^ auVar47);
            auVar45 = vpackssdw_avx2(auVar45,auVar51);
            auVar7 = vpackssdw_avx(SUB3216(auVar45 ^ auVar44,0),SUB3216(auVar45 ^ auVar44,0x10));
            auVar7 = vpshufd_avx(auVar7,0xd8);
            auVar45 = vpmovzxwd_avx2(auVar7);
            auVar51 = vpslld_avx2(auVar45,0x1f);
            auVar45 = vpmaskmovd_avx2(auVar51,*(undefined1 (*) [32])
                                               (param_1 + 0x1020 + (ulong)(uVar41 & 0xfff | uVar21))
                                     );
            auVar45 = vpshufb_avx2(auVar45,auVar48);
            auVar45 = vpmaskmovd_avx2(auVar51,auVar45);
            *(undefined1 (*) [32])(lVar2 + uVar19) = auVar45;
            uVar19 = (ulong)(iVar9 + 0x20);
            uVar41 = uVar41 + 0x20;
            iVar36 = iVar36 + 8;
          } while (iVar36 != 0);
          uVar19 = (ulong)(uVar16 + iVar29 * 4);
          uVar41 = uVar33;
        }
      }
      do {
        uVar26 = uVar41 & 0xfff | uVar21;
        uVar27 = (ulong)uVar26;
        if (0x1ffc < uVar26) {
          (*(code *)PTR_DAT_0415a1e0)(uVar27,uVar27 + 4,0x2000,&UNK_040041a0);
LAB_01e81044:
          (*(code *)PTR_DAT_0415a1e0)();
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        if (uVar19 + 4 <= uVar17) {
          uVar1 = *(undefined4 *)(param_1 + 0x1020 + uVar27);
          *(uint *)(lVar2 + uVar19) =
               CONCAT13((char)uVar1,
                        CONCAT12((char)((uint)uVar1 >> 8),
                                 CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))))
          ;
        }
        uVar41 = uVar41 + 4;
        uVar33 = (int)uVar19 + 4;
        uVar19 = (ulong)uVar33;
        uVar30 = uVar30 + 4;
      } while (uVar30 < uVar8);
      uVar19 = (ulong)(uVar33 + iVar39);
      bVar42 = uVar25 != uVar18;
      uVar25 = uVar25 + 1;
    } while (bVar42);
    uVar33 = iVar39 + uVar33;
  }
  else {
    (*(code *)PTR_DAT_0415f520)(uVar19,iVar14,0);
    if (uVar21 == 0) {
      lVar2 = *(long *)(param_1 + 0xa68);
      uVar17 = *(ulong *)(param_1 + 0xa70);
      uVar26 = (uVar20 >> 2) + 2;
      uStack_a0 = (ushort)uVar20 | 4;
      uVar30 = uVar26 & 0xfffffff8;
      uVar32 = uVar30 * 4;
      uVar25 = 0;
      auVar44._16_16_ = _DAT_0032ea80;
      auVar44._0_16_ = _DAT_0032ea80;
      uVar15 = uVar41;
      do {
        if ((uVar20 < 0x38) || ((((ushort)uVar15 ^ 0xfff) & 0xfff) < uStack_a0)) {
          uVar16 = 0;
LAB_01e80ff0:
          do {
            puVar24 = (undefined4 *)(lVar2 + uVar19);
            if (uVar17 < uVar19 + 4) {
              puVar24 = (undefined4 *)&UNK_003332b0;
            }
            uVar1 = *puVar24;
            *(uint *)(param_1 + 0x1020 + (ulong)(uVar15 & 0xfff)) =
                 CONCAT13((char)uVar1,
                          CONCAT12((char)((uint)uVar1 >> 8),
                                   CONCAT11((char)((uint)uVar1 >> 0x10),(char)((uint)uVar1 >> 0x18))
                                  ));
            uVar41 = uVar15 + 4;
            uVar33 = (int)uVar19 + 4;
            uVar19 = (ulong)uVar33;
            uVar16 = uVar16 + 4;
            uVar15 = uVar41;
          } while (uVar16 < uVar8);
        }
        else {
          uVar41 = uVar15 + uVar32;
          iVar14 = (int)uVar19;
          uVar33 = iVar14 + uVar32;
          uVar19 = (ulong)uVar33;
          iVar40 = 0;
          uVar16 = uVar30;
          do {
            uVar27 = (ulong)(iVar14 + iVar40 + 0x10);
            puVar28 = (uint *)(lVar2 + (ulong)(uint)(iVar14 + iVar40));
            puVar23 = (uint *)(uVar27 + lVar2);
            if (uVar17 < (ulong)(uint)(iVar14 + iVar40) + 4) {
              puVar28 = (uint *)&UNK_003332b0;
            }
            if (uVar17 < uVar27 + 4) {
              puVar23 = (uint *)&UNK_003332b0;
            }
            auVar45._16_16_ = ZEXT116(1) * ZEXT416(*puVar23);
            auVar45._0_16_ = ZEXT116(0) * ZEXT416(*puVar23) | ZEXT116(1) * ZEXT416(*puVar28);
            auVar45 = vpshufb_avx2(auVar45,auVar44);
            *(undefined1 (*) [32])(param_1 + 0x1020 + (ulong)(uVar15 + iVar40 & 0xfff)) = auVar45;
            iVar40 = iVar40 + 0x20;
            uVar16 = uVar16 - 8;
          } while (uVar16 != 0);
          uVar15 = uVar41;
          uVar16 = uVar32;
          if (uVar26 != uVar30) goto LAB_01e80ff0;
        }
        uVar33 = uVar33 + iVar39;
        uVar19 = (ulong)uVar33;
        bVar42 = uVar25 != uVar18;
        uVar25 = uVar25 + 1;
        uVar15 = uVar41;
      } while (bVar42);
    }
    else {
      uVar15 = 0;
      lVar2 = *(long *)(param_1 + 0xa68);
      uVar17 = *(ulong *)(param_1 + 0xa70);
      do {
        uVar20 = uVar41;
        uVar33 = 0;
        do {
          uVar27 = (ulong)((int)uVar19 + uVar33);
          puVar28 = (uint *)(lVar2 + uVar27);
          if (uVar17 < uVar27 + 4) {
            puVar28 = (uint *)&UNK_003332b0;
          }
          uVar41 = *puVar28;
          if ((uVar41 & 0xfe000000) == 0x4a000000) {
            uVar27 = (ulong)(uVar41 & 0x3f);
            uVar37 = 1;
            lVar34 = 0x3e60;
          }
          else {
            uVar27 = (ulong)(uVar41 >> 0x1a);
            lVar34 = 0x3c60;
            uVar37 = 0;
            switch(uVar27) {
            case 0:
              uVar27 = (ulong)(uVar41 & 0x3f);
              lVar34 = 0x3a60;
              break;
            case 1:
              uVar27 = (ulong)(uVar41 >> 0x10 & 0x1f);
              lVar34 = 0x4160;
              break;
            default:
              goto LAB_01e80bf3;
            case 0x10:
              uVar27 = (ulong)(uVar41 >> 0x15 & 0x1f);
              lVar34 = 0x4260;
              break;
            case 0x12:
              uVar27 = (ulong)(uVar41 >> 0x15 & 0xf);
              lVar34 = 0x45e0;
              break;
            case 0x32:
              uVar27 = (ulong)(uVar41 >> 0xb & 0x1f);
              lVar34 = 0x4360;
              break;
            case 0x3a:
              uVar27 = (ulong)(uVar41 >> 0xb & 0x1f);
              lVar34 = 0x4460;
            }
            uVar37 = 0;
          }
LAB_01e80bf3:
          uVar35 = (ulong)(uVar20 + uVar33 & 0xffc);
          *(undefined8 *)(param_1 + 0x46f0 + uVar35 * 4) =
               *(undefined8 *)(lVar34 + param_1 + uVar27 * 8);
          *(uint *)(param_1 + 0x46f8 + uVar35 * 4) = uVar41;
          *(undefined1 *)(param_1 + 0x46fc + uVar35 * 4) = uVar37;
          uVar27 = (ulong)(uVar20 + uVar33 & 0xfff) | 0x1000;
          if (0x1ffc < (uint)uVar27) goto LAB_01e81044;
          *(uint *)(param_1 + 0x1020 + uVar27) =
               CONCAT13((char)uVar41,
                        CONCAT12((char)(uVar41 >> 8),
                                 CONCAT11((char)(uVar41 >> 0x10),(char)(uVar41 >> 0x18))));
          uVar33 = uVar33 + 4;
        } while (uVar33 < uVar8);
        iVar14 = (int)uVar19 + iVar39;
        uVar19 = (ulong)(iVar14 + uVar33);
        bVar42 = uVar15 != uVar18;
        uVar15 = uVar15 + 1;
        uVar41 = uVar20 + uVar33;
      } while (bVar42);
      uVar41 = uVar20 + uVar33;
      uVar33 = iVar14 + uVar33;
    }
  }
  *(uint *)(param_1 + 0x3020) = uVar41 & 0xfff | uVar21;
  *(uint *)(param_1 + 0x3024) = uVar33;
  *(undefined8 *)(param_1 + 0x3028) = 0xff800000ff8;
  if ((char)uVar38 == '\x02') {
    uVar17 = lVar31 * 0x378d5078;
    uVar19 = 0xf;
  }
  else {
    uVar17 = lVar31 * 0x3ae147af;
    uVar19 = 0x16;
  }
  uVar17 = uVar17 >> 0x20;
  if (uVar19 < uVar17) {
    uVar19 = uVar17;
  }
  lVar31 = 0x25;
  if (*(char *)(param_1 + 0x86f8) != '\0') {
    lVar31 = ((ulong)(*(long *)(param_1 + 0x46e0) * 3) >> 1) + 0x25;
  }
  *(ulong *)(param_1 + 0x49a58) = lVar31 + uVar17 + *(long *)(param_1 + 0x4a920) + uVar19 * uVar18;
  *(undefined1 *)(param_1 + 0x49a60) = 1;
  *(undefined8 *)(param_1 + 0x48db8) = 0xffffffffffffffff;
  uVar19 = 0xffffffffffffffff;
  if ((*(char *)(param_1 + 0x499e0) != '\0') &&
     (uVar17 = *(ulong *)(param_1 + 0x499d8), uVar17 != 0xffffffffffffffff)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 0;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x499f0) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x499e8), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 1;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a00) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x499f8), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 2;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a10) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a08), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 3;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a20) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a18), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 4;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a30) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a28), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 5;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a40) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a38), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 6;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a50) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a48), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 7;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a60) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a58), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 8;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a70) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a68), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 9;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a80) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a78), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 10;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49a90) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a88), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xb;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49aa0) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49a98), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xc;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49ab0) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49aa8), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xd;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49ac0) == '\x01') &&
     (uVar17 = *(ulong *)(param_1 + 0x49ab8), uVar17 < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = uVar17;
    *(undefined8 *)(param_1 + 0x48dc0) = 0xe;
    uVar19 = uVar17;
  }
  if ((*(char *)(param_1 + 0x49ad0) == '\x01') && (*(ulong *)(param_1 + 0x49ac8) < uVar19)) {
    *(ulong *)(param_1 + 0x48db8) = *(ulong *)(param_1 + 0x49ac8);
    *(undefined8 *)(param_1 + 0x48dc0) = 0xf;
  }
  return;
}

