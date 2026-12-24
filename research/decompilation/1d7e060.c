
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

ulong * FUN_01e7e060(ulong *param_1,long param_2,ulong param_3)

{
  bool bVar1;
  code *pcVar2;
  long lVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  undefined8 uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  ulong uVar11;
  ulong uVar12;
  long in_FS_OFFSET;
  bool bVar13;
  undefined1 auVar14 [16];
  ulong uStack_230;
  long lStack_228;
  long lStack_220;
  ulong *puStack_218;
  long lStack_210;
  ulong uStack_208;
  ulong uStack_200;
  ulong uStack_1f8;
  undefined8 uStack_1f0;
  ulong uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  long lStack_1d0;
  ulong uStack_1c8;
  undefined8 uStack_1c0;
  ulong uStack_1b8;
  undefined8 uStack_1b0;
  ulong *puStack_1a8;
  long lStack_1a0;
  ulong uStack_198;
  undefined8 uStack_190;
  long lStack_188;
  ulong uStack_180;
  ulong uStack_178;
  ulong uStack_170;
  ulong uStack_168;
  ulong uStack_160;
  ulong uStack_150;
  ulong uStack_148;
  ulong uStack_140;
  ulong uStack_138;
  undefined1 uStack_130;
  undefined4 uStack_12f;
  undefined2 uStack_12b;
  undefined1 uStack_129;
  ulong uStack_128;
  undefined8 uStack_120;
  undefined4 uStack_118;
  undefined4 uStack_114;
  long lStack_110;
  ulong uStack_108;
  undefined8 uStack_100;
  ulong uStack_f8;
  undefined1 uStack_f0;
  undefined7 uStack_ef;
  ulong *puStack_e8;
  long lStack_e0;
  ulong uStack_d8;
  undefined1 auStack_d0 [16];
  ulong uStack_c0;
  ulong uStack_b8;
  ulong uStack_b0;
  ulong uStack_a8;
  ulong uStack_a0;
  int aiStack_90 [2];
  long lStack_88;
  ulong uStack_80;
  ulong uStack_78;
  ulong uStack_70;
  ulong uStack_68;
  ulong uStack_60;
  ulong uStack_58;
  ulong uStack_50;
  ulong uStack_48;
  ulong uStack_40;
  ulong uStack_38;
  
  puStack_218 = param_1;
  if (param_3 < 0x34) {
    (*(code *)PTR_DAT_0415a1e0)(0x20,0x34,param_3,&UNK_04004080);
  }
  else {
    (*(code *)PTR_DAT_0415aa20)(aiStack_90,param_2 + 0x20,0x14);
    if (aiStack_90[0] == 1) {
      *puStack_218 = 0;
      puStack_218[1] = 1;
      puStack_218[2] = 0;
      return puStack_218;
    }
    (*(code *)PTR_DAT_0415f3a0)(&uStack_208,&UNK_0067d66a,0xf);
    if (uStack_208 != 0) {
      uStack_78 = uStack_208;
      uStack_70 = uStack_200;
      uStack_68 = uStack_1f8;
      uStack_60 = uStack_1f0;
      (**(code **)PTR_DAT_0415b1e0)(0x24,1,1);
      if (*(char *)(in_FS_OFFSET + -0xd0) == '\x01') {
        uVar5 = *(ulong *)(in_FS_OFFSET + -0xd8);
        if (uVar5 != *(ulong *)(uStack_70 + 0x28)) goto LAB_01e7e863;
LAB_01e7e152:
        *(undefined8 *)(uStack_70 + 0x28) = 1;
        uStack_1f8 = uStack_70;
        uStack_208 = 1;
        uStack_1f0 = uStack_1f0 & 0xffffffffffffff00;
        uStack_200 = uVar5;
      }
      else {
        LOCK();
        uVar5 = *(ulong *)PTR_DAT_0415e058;
        *(long *)PTR_DAT_0415e058 = *(long *)PTR_DAT_0415e058 + 1;
        UNLOCK();
        if (uVar5 == 0) {
          (*(code *)PTR_DAT_0415a6f0)(&UNK_00cc12e4,0x57,&UNK_0402dd88);
          goto LAB_01e7e8ec;
        }
        *(ulong *)(in_FS_OFFSET + -0xd8) = uVar5;
        *(undefined1 *)(in_FS_OFFSET + -0xd0) = 1;
        if (uVar5 == *(ulong *)(uStack_70 + 0x28)) goto LAB_01e7e152;
LAB_01e7e863:
        func_0x02237390(&uStack_208);
      }
      uStack_148 = uStack_208;
      uStack_140 = uStack_200;
      uStack_138 = uStack_1f8;
      uStack_130 = (undefined1)uStack_1f0;
      uStack_12f = uStack_1f0._1_4_;
      uStack_12b = uStack_1f0._5_2_;
      uStack_129 = uStack_1f0._7_1_;
      uStack_118 = 0;
      lStack_110 = lStack_88;
      uStack_108 = uStack_80;
      uStack_100 = 0;
      uStack_f8 = uStack_80;
      uStack_f0 = 0;
      uStack_128 = 0;
      puStack_e8 = &uStack_78;
      lStack_e0 = lStack_88;
      uStack_d8 = uStack_80;
      auStack_d0 = (undefined1  [16])0x0;
      func_0x01e91570(&uStack_208,&uStack_148);
      auStack_d0._8_8_ = 1;
      uStack_c0 = uStack_208;
      uStack_b8 = uStack_200;
      uStack_b0 = uStack_1f8;
      uStack_a8 = uStack_1f0;
      uStack_a0 = uStack_1e8;
      if (uStack_200 == 0) {
        func_0x01de97f0(&uStack_148);
        bVar13 = false;
LAB_01e7e533:
        lStack_210 = lStack_88;
        auVar14 = func_0x01ced2b0(lStack_88,uStack_80);
        uVar8 = auVar14._8_8_;
        lVar3 = auVar14._0_8_;
        uStack_208 = 0;
        uStack_200 = 1;
        uStack_1f8 = 0;
        uVar5 = 0;
LAB_01e7e577:
        uVar9 = uVar5;
        do {
          uVar4 = uVar8 - uVar9;
          lVar6 = lVar3 + uVar9;
          uVar11 = uVar5;
          if (0xf < uVar4) {
            uVar10 = (lVar6 + 7U & 0xfffffffffffffff8) - lVar6;
            if (uVar10 == 0) {
              uVar10 = 0;
              goto LAB_01e7e615;
            }
            uVar12 = 0;
            do {
              if (*(char *)(lVar6 + uVar12) == '\0') goto LAB_01e7e680;
              uVar12 = uVar12 + 1;
            } while (uVar10 != uVar12);
            for (; uVar12 = uVar10, uVar10 <= uVar4 - 0x10; uVar10 = uVar10 + 0x10) {
LAB_01e7e615:
              auVar14._8_8_ = _DAT_003f2008;
              auVar14._0_8_ = _DAT_003f2008;
              auVar14 = vpsubq_avx(auVar14,*(undefined1 (*) [16])(lVar6 + uVar10));
              auVar14 = vpor_avx(auVar14,*(undefined1 (*) [16])(lVar6 + uVar10));
              uVar12 = uVar10;
              if ((auVar14._8_8_ & auVar14._0_8_ & 0x8080808080808080) != 0x8080808080808080) break;
            }
            do {
              if (uVar4 == uVar12) goto LAB_01e7e72a;
              if (*(char *)(lVar6 + uVar12) == '\0') goto LAB_01e7e680;
              uVar12 = uVar12 + 1;
            } while( true );
          }
          if (uVar8 == uVar9) goto LAB_01e7e72a;
          uVar12 = 0;
          while (*(char *)(lVar6 + uVar12) != '\0') {
            uVar12 = uVar12 + 1;
            if (uVar4 == uVar12) goto LAB_01e7e72a;
          }
LAB_01e7e680:
          uVar11 = uVar12 + uVar9 + 1;
          uVar12 = uVar12 + uVar9;
          if ((uVar12 < uVar8) && (*(char *)(lVar3 + uVar12) == '\0')) goto code_r0x01e7e6a3;
          bVar1 = uVar8 < uVar11;
          uVar9 = uVar11;
          uVar11 = uVar5;
          if (bVar1) goto LAB_01e7e72a;
        } while( true );
      }
      if ((long)uStack_80 < 0) {
        uVar7 = 0;
      }
      else {
        if (uStack_80 == 0) {
          lVar3 = 1;
LAB_01e7e2e4:
          uStack_230 = uStack_80;
          uStack_168 = uStack_a8;
          uStack_160 = uStack_a0;
          lStack_188 = auStack_d0._8_8_;
          uStack_180 = uStack_c0;
          uStack_178 = uStack_b8;
          uStack_170 = uStack_b0;
          uStack_1f0 = CONCAT17(uStack_129,CONCAT25(uStack_12b,CONCAT41(uStack_12f,uStack_130)));
          uStack_1d8 = CONCAT44(uStack_114,uStack_118);
          uStack_1b0 = CONCAT71(uStack_ef,uStack_f0);
          puStack_1a8 = puStack_e8;
          lStack_1a0 = lStack_e0;
          uStack_198 = uStack_d8;
          uStack_190 = auStack_d0._0_8_;
          uStack_1c8 = uStack_108;
          uStack_1c0 = uStack_100;
          uStack_1b8 = uStack_f8;
          uStack_1e8 = uStack_128;
          uStack_1e0 = uStack_120;
          lStack_1d0 = lStack_110;
          uStack_208 = uStack_148;
          uStack_200 = uStack_140;
          uStack_1f8 = uStack_138;
          lStack_220 = 0;
          uVar5 = 0;
          lStack_228 = lVar3;
          do {
            lVar6 = lStack_188;
            lVar3 = lStack_220;
            lStack_188 = 0;
            if (lVar6 == 1) {
              uStack_38 = uStack_160;
              uStack_58 = uStack_180;
              uStack_50 = uStack_178;
              uStack_48 = uStack_170;
              uStack_40 = uStack_168;
            }
            else {
              func_0x01e91570(&uStack_58,&uStack_208);
            }
            uVar9 = uStack_38;
            uVar8 = uStack_40;
            if (uStack_50 == 0) {
              func_0x01de97f0(&uStack_208);
              if (uVar5 != 0) {
                if (uVar5 < uStack_80) {
                  if (*(char *)(lStack_88 + uVar5) < -0x40) {
LAB_01e7e4bd:
                    (*(code *)PTR_DAT_0415a718)(lStack_88,uStack_80,uVar5,uStack_80,&UNK_04002438);
                    goto LAB_01e7e8ec;
                  }
                }
                else if (uStack_80 != uVar5) goto LAB_01e7e4bd;
              }
              uVar8 = uStack_80 - uVar5;
              lVar6 = lStack_228;
              if (uStack_230 - lVar3 < uVar8) {
                func_0x02004500(&uStack_230,lVar3,uVar8,1,1);
                lVar6 = lStack_228;
                lVar3 = lStack_220;
              }
              lStack_228 = lVar6;
              if (uStack_80 != uVar5) {
                (*(code *)PTR_memcpy_0415a260)(lVar6 + lVar3,lStack_88 + uVar5,uVar8);
              }
              uStack_80 = lVar3 + uVar8;
              bVar13 = uStack_230 - 1 < 0xfffffffffffffffe;
              lStack_88 = lVar6;
              goto LAB_01e7e533;
            }
            uVar11 = uStack_40 - uVar5;
            if (((uStack_40 < uVar5) || (uStack_80 < uStack_40)) ||
               ((uStack_80 != uVar5 &&
                (((uVar5 != 0 && (*(char *)(lStack_88 + uVar5) < -0x40)) ||
                 ((uStack_40 != uStack_80 && (*(char *)(lStack_88 + uStack_40) < -0x40))))))))
            goto LAB_01e7e7b0;
            if (uStack_230 - lVar3 < uVar11) {
              func_0x02004500(&uStack_230,lVar3,uVar11,1,1);
              lVar3 = lStack_220;
            }
            if (uVar8 != uVar5) {
              (*(code *)PTR_memcpy_0415a260)(lStack_228 + lVar3,uVar5 + lStack_88,uVar11);
            }
            lStack_220 = lVar3 + uVar11;
            uVar5 = uVar9;
          } while( true );
        }
        uVar7 = 1;
        lVar3 = (*(code *)PTR_DAT_0415a1f8)(uStack_80,1);
        if (lVar3 != 0) goto LAB_01e7e2e4;
      }
      (*(code *)PTR_DAT_0415a1e8)(uVar7,uStack_80);
      goto LAB_01e7e8ec;
    }
  }
  uStack_138 = uStack_1f0;
  uStack_148 = uStack_200;
  uStack_140 = uStack_1f8;
  (*(code *)PTR_DAT_0415a318)(&UNK_00458be1,0x2b,&uStack_148,&UNK_04003618,&UNK_04004098);
LAB_01e7e8ec:
                    /* WARNING: Does not return */
  pcVar2 = (code *)invalidInstructionException();
  (*pcVar2)();
code_r0x01e7e6a3:
  uVar4 = uVar12 - uVar5;
  uVar9 = uStack_1f8;
  if (uStack_208 - uStack_1f8 < uVar4) {
    uStack_150 = uVar4;
    func_0x02004500(&uStack_208,uStack_1f8,uVar4,1,1);
    uVar9 = uStack_1f8;
    uVar4 = uStack_150;
  }
  if (uVar12 != uVar5) {
    uStack_1f8 = uVar9;
    (*(code *)PTR_memcpy_0415a260)(uStack_200 + uVar9,uVar5 + lVar3);
  }
  uStack_1f8 = uVar9 + uVar4;
  uVar5 = uVar11;
  if (uVar8 < uVar11) {
LAB_01e7e72a:
    uVar9 = uVar8 - uVar11;
    uVar5 = uStack_1f8;
    if (uStack_208 - uStack_1f8 < uVar9) {
      func_0x02004500(&uStack_208,uStack_1f8,uVar9,1,1);
      uVar5 = uStack_1f8;
    }
    if (uVar8 != uVar11) {
      uStack_1f8 = uVar5;
      (*(code *)PTR_memcpy_0415a260)(uStack_200 + uVar5,uVar11 + lVar3,uVar9);
    }
    uStack_1f8 = uVar5 + uVar9;
    puStack_218[2] = uStack_1f8;
    *puStack_218 = uStack_208;
    puStack_218[1] = uStack_200;
    if (bVar13) {
      (*(code *)PTR_DAT_0415a198)(lStack_210);
    }
    func_0x01def2f0(&uStack_78);
    return puStack_218;
  }
  goto LAB_01e7e577;
LAB_01e7e7b0:
  (*(code *)PTR_DAT_0415a718)(lStack_88,uStack_80,uVar5,uStack_40,&UNK_04002420);
  goto LAB_01e7e8ec;
}

