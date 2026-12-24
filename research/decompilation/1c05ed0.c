
/* WARNING: Type propagation algorithm not settling */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

long * FUN_01d05ed0(long *param_1,uint **param_2,undefined8 param_3)

{
  ushort *puVar1;
  undefined1 auVar2 [16];
  byte bVar3;
  byte bVar4;
  code *pcVar5;
  uint *puVar6;
  uint *puVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  char cVar10;
  undefined1 uVar12;
  int iVar13;
  undefined1 *puVar14;
  uint **ppuVar15;
  byte bVar11;
  byte *pbVar16;
  uint *puVar17;
  uint ***pppuVar18;
  long lVar19;
  byte *pbVar20;
  undefined8 *puVar21;
  ulong uVar22;
  undefined4 uVar23;
  undefined1 *extraout_RDX;
  undefined1 *extraout_RDX_00;
  undefined1 *puVar24;
  ulong uVar25;
  uint **extraout_RDX_01;
  uint **ppuVar26;
  undefined8 extraout_RDX_02;
  undefined8 extraout_RDX_03;
  undefined8 extraout_RDX_04;
  undefined1 *extraout_RDX_05;
  undefined8 extraout_RDX_06;
  uint **extraout_RDX_07;
  undefined8 extraout_RDX_08;
  undefined8 extraout_RDX_09;
  uint **ppuVar27;
  byte *pbVar28;
  uint **ppuVar29;
  uint **ppuVar30;
  byte *pbVar31;
  undefined1 *puVar32;
  char *pcVar33;
  byte *pbVar34;
  byte *pbVar35;
  char cVar36;
  uint uVar37;
  byte *pbVar38;
  uint uVar39;
  uint **ppuVar40;
  ulong uVar41;
  ulong uVar42;
  uint **ppuVar43;
  uint **ppuVar44;
  uint **ppuVar45;
  uint **ppuVar46;
  undefined8 uVar47;
  uint **ppuVar48;
  uint **ppuVar49;
  uint **ppuVar50;
  long *in_FS_OFFSET;
  bool bVar51;
  undefined1 auVar52 [16];
  undefined1 auVar53 [16];
  undefined1 auVar54 [16];
  undefined1 auVar55 [16];
  char acStack_234 [4];
  uint **ppuStack_230;
  uint **ppuStack_228;
  long *plStack_220;
  uint **ppuStack_218;
  uint uStack_20c;
  uint **ppuStack_208;
  uint **ppuStack_200;
  uint **ppuStack_1f8;
  uint **ppuStack_1f0;
  uint **ppuStack_1e8;
  uint **ppuStack_1e0;
  uint **ppuStack_1d8;
  uint **ppuStack_1d0;
  undefined1 auStack_1c8 [4];
  short sStack_1c4;
  short sStack_1c2;
  uint **ppuStack_1c0;
  uint **ppuStack_1b8;
  long lStack_1b0;
  uint **ppuStack_1a8;
  uint **ppuStack_1a0;
  uint **ppuStack_198;
  uint **ppuStack_190;
  undefined *puStack_188;
  uint **ppuStack_180;
  undefined8 uStack_178;
  long lStack_170;
  long lStack_168;
  long lStack_160;
  undefined1 auStack_158 [16];
  uint **ppuStack_140;
  undefined *puStack_138;
  long lStack_130;
  uint *puStack_128;
  ulong uStack_120;
  undefined1 auStack_118 [16];
  uint ***pppuStack_108;
  uint **ppuStack_100;
  uint **ppuStack_f8;
  uint **ppuStack_f0;
  undefined8 uStack_e8;
  undefined8 uStack_e0;
  byte bStack_d8;
  undefined2 uStack_d0;
  uint ***pppuStack_c8;
  undefined *puStack_c0;
  uint ***pppuStack_b8;
  undefined *puStack_b0;
  long lStack_a8;
  long lStack_a0;
  uint *puStack_90;
  long lStack_88;
  uint **ppuStack_80;
  undefined1 auStack_78 [16];
  long lStack_68;
  uint **ppuStack_60;
  uint *puStack_58;
  ulong uStack_50;
  long lStack_48;
  uint **ppuStack_40;
  byte *pbStack_38;
  
  ppuStack_180 = param_2;
  uStack_178 = param_3;
  (*(code *)PTR_DAT_0415d460)(&lStack_48);
  lStack_130 = lStack_48;
  if (lStack_48 != -1) {
    acStack_234[3] = '\0';
    acStack_234[2] = '\0';
    acStack_234[1] = '\0';
    acStack_234[0] = '\0';
    lStack_170 = 0;
    lStack_168 = 4;
    lStack_160 = 0;
    puVar24 = (undefined1 *)-(long)ppuStack_40;
    pbVar16 = (byte *)0x0;
    do {
      while( true ) {
        pbVar20 = pbStack_38;
        if (pbVar16 == pbStack_38) goto LAB_01d0602a;
        pbVar31 = pbVar16 + (long)ppuStack_40;
        bVar11 = *pbVar31;
        pbVar20 = pbVar16;
        if ((-1 < (char)bVar11) || (bVar11 < 0xe0)) goto LAB_01d0602a;
        uVar37 = pbVar31[2] & 0x3f | (pbVar31[1] & 0x3f) << 6;
        if (0xef < bVar11) break;
        pbVar16 = pbVar31 + 3 + (long)puVar24;
        if ((uVar37 | (bVar11 & 0x1f) << 0xc) != 0xfeff) goto LAB_01d0602a;
      }
      pbVar16 = pbVar31 + 4 + (long)puVar24;
    } while ((pbVar31[3] & 0x3f | uVar37 << 6 | (bVar11 & 7) << 0x12) == 0xfeff);
LAB_01d0602a:
    pppuStack_108 = (uint ***)(pbStack_38 + -(long)pbVar20);
    ppuStack_100 = (uint **)(pbVar20 + (long)ppuStack_40);
    auStack_118 = (undefined1  [16])0x0;
    ppuStack_f0 = (uint **)0x0;
    uStack_e0 = 0xa0000000a;
    bStack_d8 = 1;
    uStack_d0 = 0;
    lStack_68 = *in_FS_OFFSET + -0x90;
    ppuVar49 = (uint **)0xffffffffffffffff;
    puStack_138 = &UNK_03ffc8d8;
    ppuVar44 = (uint **)0x0;
    uStack_20c = 0;
    ppuStack_228 = ppuStack_40;
    ppuVar29 = (uint **)0x0;
    plStack_220 = param_1;
    ppuStack_f8 = (uint **)pppuStack_108;
    uStack_e8 = (uint **)pppuStack_108;
LAB_01d060d2:
    ppuVar27 = uStack_e8;
    ppuStack_218 = (uint **)pppuStack_108;
    ppuStack_1f0 = ppuStack_f8;
    ppuStack_1d0 = (uint **)(ulong)bStack_d8;
    ppuStack_200 = (uint **)CONCAT71(ppuStack_200._1_7_,(undefined1)uStack_d0);
    ppuStack_1c0 = (uint **)((ulong)ppuStack_1c0 & 0xffffffff00000000);
    ppuStack_1f8 = ppuStack_100;
    ppuVar46 = ppuStack_f0;
    ppuStack_230 = ppuVar49;
    do {
      ppuVar26 = ppuStack_1f8;
      ppuVar48 = ppuVar46;
      if ((ppuVar27 <= ppuStack_1f0) && (ppuVar46 <= ppuVar27)) {
        bVar11 = *(byte *)((long)ppuStack_1d0 + (long)&uStack_e8 + 7);
        auStack_158._8_8_ = (ulong)bVar11 * 0x101010101010101;
        auStack_158._0_8_ = (ulong)bVar11 * 0x101010101010101;
        do {
          puVar14 = (undefined1 *)((long)ppuVar27 - (long)ppuVar46);
          pbVar16 = (byte *)((long)ppuVar46 + (long)ppuVar26);
          ppuVar48 = ppuVar27;
          if ((undefined1 *)0xf < puVar14) {
            puVar24 = (undefined1 *)(((ulong)(pbVar16 + 7) & 0xfffffffffffffff8) - (long)pbVar16);
            if (puVar24 == (undefined1 *)0x0) {
              puVar24 = (undefined1 *)0x0;
              goto LAB_01d06235;
            }
            puVar32 = (undefined1 *)0x0;
            do {
              if (pbVar16[(long)puVar32] == bVar11) goto LAB_01d062a0;
              puVar32 = puVar32 + 1;
            } while (puVar24 != puVar32);
            for (; puVar32 = puVar24, puVar24 <= puVar14 + -0x10; puVar24 = puVar24 + 0x10) {
LAB_01d06235:
              auVar52._8_8_ = _DAT_003f2008;
              auVar52._0_8_ = _DAT_003f2008;
              auVar52 = vpsubq_avx(auVar52,auStack_158 ^
                                           *(undefined1 (*) [16])(pbVar16 + (long)puVar24));
              auVar52 = vpor_avx(auVar52,auStack_158 ^
                                         *(undefined1 (*) [16])(pbVar16 + (long)puVar24));
              puVar32 = puVar24;
              if ((auVar52._8_8_ & auVar52._0_8_ & 0x8080808080808080) != 0x8080808080808080) break;
            }
            do {
              if (puVar14 == puVar32) goto LAB_01d06303;
              if (pbVar16[(long)puVar32] == bVar11) goto LAB_01d062a0;
              puVar32 = puVar32 + 1;
            } while( true );
          }
          if (ppuVar27 == ppuVar46) break;
          puVar32 = (undefined1 *)0x0;
          while (pbVar16[(long)puVar32] != bVar11) {
            puVar32 = puVar32 + 1;
            if (puVar14 == puVar32) goto LAB_01d06303;
          }
LAB_01d062a0:
          ppuVar46 = (uint **)((byte *)((long)ppuVar46 + (long)puVar32) + 1);
          ppuVar48 = ppuVar46;
          if ((ppuStack_1d0 <= ppuVar46 && ppuVar46 <= ppuStack_1f0) &&
             (iVar13 = (*(code *)PTR_bcmp_0415a280)
                                 ((byte *)((long)ppuVar26 + ((long)ppuVar46 - (long)ppuStack_1d0)),
                                  &uStack_e0,ppuStack_1d0), puVar24 = extraout_RDX, iVar13 == 0)) {
            bVar51 = false;
            auStack_158._0_8_ = ppuVar46;
            uVar23 = SUB84(ppuStack_1c0,0);
            goto LAB_01d0633f;
          }
        } while (ppuVar46 <= ppuVar27);
      }
LAB_01d06303:
      uStack_d0 = CONCAT11(1,(undefined1)uStack_d0);
      uVar23 = (undefined4)CONCAT71((int7)((ulong)puVar24 >> 8),1);
      ppuVar46 = ppuStack_218;
      if ((char)ppuStack_200 == '\0') {
        auStack_158._0_8_ = ppuVar29;
        bVar51 = true;
        ppuVar30 = ppuStack_228;
        param_1 = plStack_220;
        ppuVar49 = ppuStack_230;
        if (ppuStack_218 == ppuVar29) goto LAB_01d0767c;
      }
      else {
        auStack_158._0_8_ = ppuVar29;
        bVar51 = true;
      }
LAB_01d0633f:
      pbVar20 = (byte *)((long)ppuVar26 + (long)ppuVar29);
      pbVar31 = (byte *)((long)ppuVar46 - (long)ppuVar29);
      pbVar16 = pbVar31;
      if ((pbVar31 != (byte *)0x0) && (((byte *)((long)ppuVar26 + -1))[(long)ppuVar46] == 10)) {
        if (pbVar31 + -1 == (byte *)0x0) {
          pbVar16 = (byte *)0x0;
        }
        else {
          pbVar16 = pbVar31 + -1;
          if (((byte *)((long)ppuStack_1f8 + -2))[(long)ppuVar46] == 0xd) {
            pbVar16 = pbVar31 + -2;
          }
        }
      }
      ppuStack_1c0 = (uint **)CONCAT44(ppuStack_1c0._4_4_,uVar23);
      ppuVar44 = (uint **)((long)ppuVar44 + 1);
      ppuStack_60 = ppuVar44;
      func_0x01ced2b0(pbVar20);
      param_1 = plStack_220;
      ppuVar30 = ppuStack_228;
      ppuVar29 = ppuStack_230;
      puVar24 = extraout_RDX_00;
      ppuVar49 = ppuStack_230;
      if (extraout_RDX_00 != (undefined1 *)0x0) goto LAB_01d063d0;
      ppuVar29 = (uint **)auStack_158._0_8_;
      ppuVar46 = ppuVar48;
      if (bVar51) goto LAB_01d0767c;
    } while( true );
  }
  param_1[1] = (long)ppuStack_40;
  *param_1 = -1;
  switch((uint)ppuStack_40 & 3) {
  case 1:
code_r0x01d0778e:
    uVar12 = *(undefined1 *)((long)ppuStack_40 + 0x1f);
    ppuStack_1e8 = ppuStack_40;
    goto code_r0x01d07792;
  case 2:
code_r0x01d0776e:
    ppuStack_1e8 = ppuStack_40;
    uVar12 = (**(code **)(*(long *)PTR_DAT_0415add0 + 8))((ulong)ppuStack_40 >> 0x20);
    goto code_r0x01d07792;
  case 3:
code_r0x01d07788:
    uVar12 = (undefined1)((ulong)ppuStack_40 >> 0x20);
    ppuStack_1e8 = ppuStack_40;
    goto code_r0x01d07792;
  }
code_r0x01d07768:
  uVar12 = *(undefined1 *)(ppuStack_40 + 2);
  ppuStack_1e8 = ppuStack_40;
code_r0x01d07792:
  ppuStack_1a0 = ppuStack_180;
  ppuStack_198 = (uint **)uStack_178;
  auStack_118._8_8_ = PTR_DAT_0415c4f0;
  auStack_118._0_8_ = &ppuStack_1a0;
  pppuStack_108 = &ppuStack_1e8;
  ppuStack_100 = (uint **)PTR_DAT_0415b558;
  (*(code *)PTR_DAT_0415a4f8)(&pppuStack_c8,&UNK_0037fbe8,auStack_118);
  lVar19 = (*(code *)PTR_DAT_0415d478)(uVar12,&pppuStack_c8);
  if ((1 < ((uint)ppuStack_1e8 & 3) - 2) && (((ulong)ppuStack_1e8 & 3) != 0)) {
    (**(code **)((long)ppuStack_1e8 + 0x17))((long)ppuStack_1e8 - 1);
  }
  param_1[1] = lVar19;
  *param_1 = -1;
  return param_1;
LAB_01d070c3:
  if (acStack_234[3] == '\0') {
    if (((acStack_234[2] != '\0') || (acStack_234[1] != '\0')) || (acStack_234[0] != '\0'))
    goto LAB_01d0739b;
    auVar55 = (*(code *)PTR_DAT_0415a1f8)(0x1d,1);
    uVar47 = _UNK_00452ea4;
    ppuVar29 = auVar55._0_8_;
    if (ppuVar29 == (uint **)0x0) {
      (*(code *)PTR_DAT_0415a1e8)(1,0x1d);
      goto LAB_01d07bbc;
    }
    *(ulong *)((long)ppuVar29 + 0xd) = CONCAT53(_UNK_00452e9f,_DAT_00452e9c);
    *(undefined8 *)((long)ppuVar29 + 0x15) = uVar47;
    puVar17 = (uint *)CONCAT35(_DAT_00452e9c,_UNK_00452e97);
    *ppuVar29 = _DAT_00452e8f;
    ppuVar29[1] = puVar17;
    ppuStack_208 = (uint **)0x1d;
    ppuVar49 = (uint **)0x1d;
joined_r0x01d07390:
    uVar12 = true;
    if (ppuStack_1b8 != (uint **)0x0) {
      uVar12 = true;
      (*(code *)PTR_DAT_0415a198)(lStack_1b0);
      auVar55._8_8_ = extraout_RDX_04;
      auVar55._0_8_ = ppuVar29;
    }
  }
  else {
    puVar17 = (uint *)0x1;
    if (auStack_1c8._0_2_ != 0x101) {
LAB_01d073eb:
      ppuStack_1e8 = &puStack_90;
      ppuStack_1e0 = (uint **)PTR_DAT_0415a7c0;
      puStack_90 = puVar17;
      (*(code *)PTR_DAT_0415a4f8)(&ppuStack_1a0,&UNK_003a35c3,&ppuStack_1e8);
      uVar47 = extraout_RDX_03;
LAB_01d07429:
      auVar55._8_8_ = uVar47;
      auVar55._0_8_ = ppuStack_198;
      ppuVar49 = ppuStack_1a0;
      ppuVar29 = ppuStack_198;
      ppuStack_208 = ppuStack_190;
      goto joined_r0x01d07390;
    }
LAB_01d0739b:
    if (acStack_234[2] != '\0') {
      puVar17 = (uint *)0x2;
      if (auStack_1c8._2_2_ != 0x101) goto LAB_01d073eb;
    }
    if (acStack_234[1] == '\x01') {
      puVar17 = (uint *)0x3;
      if (sStack_1c4 != 0x101) goto LAB_01d073eb;
    }
    if (acStack_234[0] == '\x01') {
      puVar17 = (uint *)0x4;
      if (sStack_1c2 != 0x101) goto LAB_01d073eb;
    }
    uVar12 = false;
    ppuVar49 = ppuStack_1b8;
  }
  puVar24 = auVar55._8_8_;
  ppuVar27 = auVar55._0_8_;
  if ((puStack_c0 != (undefined *)0x0) && ((long)puStack_c0 * 0x11 != -0x21)) {
    (*(code *)PTR_DAT_0415a198)(pppuStack_c8 + (long)puStack_c0 * -2 + -2);
    puVar24 = extraout_RDX_05;
  }
  if (!(bool)uVar12) {
    ppuStack_1c0 = (uint **)CONCAT44(ppuStack_1c0._4_4_,(uint)uStack_d0._1_1_);
    uStack_20c = 0;
    ppuVar29 = (uint **)auStack_158._0_8_;
    ppuStack_140 = ppuVar27;
    if ((uStack_d0 & 0x100) != 0) goto LAB_01d0767c;
    goto LAB_01d060d2;
  }
  ppuStack_1d8 = ppuStack_208;
  ppuVar29 = (uint **)0xffffffffffffffff;
  ppuStack_1e8 = ppuVar49;
LAB_01d078af:
  pppuStack_c8 = &ppuStack_60;
  puStack_c0 = PTR_DAT_0415a7c0;
  pppuStack_b8 = &ppuStack_1e8;
  puStack_b0 = &UNK_01d22410;
  ppuStack_1e0 = ppuVar27;
  (*(code *)PTR_DAT_0415a4f8)(&ppuStack_1a0,&UNK_003aeb11,&pppuStack_c8);
  lVar19 = (*(code *)PTR_DAT_0415d478)(0x15,&ppuStack_1a0);
  if (ppuStack_1e8 != (uint **)0x0) {
    (*(code *)PTR_DAT_0415a198)(ppuStack_1e0);
  }
  param_1[1] = lVar19;
  *param_1 = -1;
  ppuVar49 = ppuVar29;
  goto joined_r0x01d07959;
LAB_01d06745:
  uVar22 = uVar25;
  if (uStack_120 < uVar25) {
LAB_01d0718f:
    ppuStack_1e8 = &puStack_128;
    ppuStack_1e0 = (uint **)&UNK_02154870;
    (*(code *)PTR_DAT_0415a4f8)(&ppuStack_1a0,&UNK_003a86ea,&ppuStack_1e8);
    uVar47 = extraout_RDX_02;
    goto LAB_01d07429;
  }
  goto LAB_01d06751;
LAB_01d06d82:
  ppuVar26 = ppuVar48;
  param_1 = plStack_220;
  ppuVar29 = ppuStack_230;
  if (ppuVar27 < ppuVar48) {
LAB_01d07866:
    uVar47 = 0x2a;
    ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x2a,1);
    uVar9 = _UNK_00452e64;
    if (ppuVar27 == (uint **)0x0) goto LAB_01d07b60;
    uVar47 = CONCAT26(_UNK_00452e5a,_UNK_00452e54);
    uVar8 = CONCAT26(_UNK_00452e62,_UNK_00452e5c);
    *(ulong *)((long)ppuVar27 + 10) = CONCAT26(_UNK_00452e52,_DAT_00452e4c);
    *(undefined8 *)((long)ppuVar27 + 0x12) = uVar47;
    *(undefined8 *)((long)ppuVar27 + 0x1a) = uVar8;
    *(undefined8 *)((long)ppuVar27 + 0x22) = uVar9;
    puVar17 = (uint *)CONCAT62(_DAT_00452e4c,_UNK_00452e4a);
    puVar6 = (uint *)CONCAT62(_UNK_00452e54,_UNK_00452e52);
    puVar7 = (uint *)CONCAT62(_UNK_00452e5c,_UNK_00452e5a);
    *ppuVar27 = _DAT_00452e42;
    ppuVar27[1] = puVar17;
    ppuVar27[2] = puVar6;
    ppuVar27[3] = puVar7;
    ppuStack_1d8 = (uint **)0x2a;
    ppuStack_1e8 = (uint **)0x2a;
    goto LAB_01d078af;
  }
  goto LAB_01d06d98;
LAB_01d0767c:
  if (lStack_160 == 0) {
    lVar19 = (*(code *)PTR_DAT_0415ab10)(0x15,&UNK_0045288d,0xf);
    param_1[1] = lVar19;
    *param_1 = -1;
joined_r0x01d07959:
    if (lStack_170 != 0) {
      (*(code *)PTR_DAT_0415a198)(lStack_168);
    }
  }
  else {
    param_1[2] = lStack_160;
    *param_1 = lStack_170;
    param_1[1] = lStack_168;
    param_1[3] = 0;
    *(char *)(param_1 + 4) = acStack_234[3];
    *(char *)((long)param_1 + 0x21) = acStack_234[2];
    *(char *)((long)param_1 + 0x22) = acStack_234[1];
    *(char *)((long)param_1 + 0x23) = acStack_234[0];
  }
  if ((ppuVar49 != (uint **)0xffffffffffffffff) && (ppuVar49 != (uint **)0x0)) {
    (*(code *)PTR_DAT_0415a198)(ppuStack_140);
  }
  if (lStack_130 != 0) {
    (*(code *)PTR_DAT_0415a198)(ppuVar30);
  }
  if (*param_1 != -1) {
    return param_1;
  }
  ppuStack_40 = (uint **)param_1[1];
  switch((uint)ppuStack_40 & 3) {
  case 1:
    goto code_r0x01d0778e;
  case 2:
    goto code_r0x01d0776e;
  case 3:
    goto code_r0x01d07788;
  }
  goto code_r0x01d07768;
LAB_01d063d0:
  auStack_118._8_8_ = auStack_158._0_8_;
  auStack_118._0_8_ = ppuVar44;
  ppuStack_f0 = ppuVar48;
  if ((uStack_20c & 1) == 0) {
    if (pbVar16 == (byte *)0x7) {
      puVar24 = (undefined1 *)0x5d747570;
      if ((*(int *)(pbVar20 + 3) == 0x5d747570 && *(int *)pbVar20 == 0x706e495b) &&
         (ppuStack_230 == (uint **)0xffffffffffffffff)) {
        uStack_20c = 0;
        ppuVar49 = (uint **)0xffffffffffffffff;
        goto joined_r0x01d06494;
      }
LAB_01d064ba:
      if ((*(int *)(pbVar20 + 3) == 0x3a79654b && *(int *)pbVar20 == 0x4b676f4c) &&
         (ppuStack_230 == (uint **)0xffffffffffffffff)) {
        ppuVar49 = (uint **)0x0;
        if ((char)in_FS_OFFSET[-0x10] == '\0') {
          ppuStack_230 = (uint **)0xffffffffffffffff;
          func_0x02302fb0(lStack_68,0);
          ppuVar49 = extraout_RDX_07;
        }
        ppuVar29 = (uint **)(pbVar20 + 7);
        pppuStack_c8 = _DAT_03ffc920;
        puStack_c0 = _UNK_03ffc928;
        pppuStack_b8 = _UNK_03ffc930;
        puStack_b0 = _UNK_03ffc938;
        lStack_a8 = in_FS_OFFSET[-0x12];
        in_FS_OFFSET[-0x12] = in_FS_OFFSET[-0x12] + 1;
        lStack_a0 = in_FS_OFFSET[-0x11];
        ppuStack_1b8 = (uint **)0x0;
        lStack_1b0 = 8;
        ppuStack_1a8 = (uint **)0x0;
        _auStack_1c8 = 0;
        ppuStack_1d0 = (uint **)(pbVar16 + -7);
        ppuStack_1f0 = (uint **)0x0;
        ppuStack_1f8 = (uint **)0x0;
        ppuVar50 = (uint **)0x0;
        ppuVar27 = ppuVar50;
        ppuVar46 = ppuStack_1f0;
        ppuVar26 = ppuVar29;
        ppuVar48 = ppuStack_1f8;
        ppuVar45 = (uint **)(pbVar20 + (long)pbVar16);
        ppuVar43 = ppuVar29;
LAB_01d065af:
        do {
          ppuVar40 = ppuVar48;
          auVar55._8_8_ = ppuVar49;
          auVar55._0_8_ = lStack_1b0;
          ppuStack_208 = ppuStack_1a8;
          if (((ulong)ppuVar46 & 1) != 0) goto LAB_01d070c3;
          ppuVar46 = (uint **)0x1;
          ppuVar15 = ppuStack_1d0;
          ppuVar48 = ppuVar40;
          if (ppuVar26 == ppuVar45) {
            ppuStack_1f0 = (uint **)CONCAT71((int7)((ulong)ppuVar49 >> 8),1);
          }
          else {
            do {
              bVar11 = *(byte *)ppuVar26;
              uVar37 = (uint)bVar11;
              if ((char)bVar11 < '\0') {
                uVar39 = bVar11 & 0x1f;
                uVar37 = *(byte *)((long)ppuVar26 + 1) & 0x3f;
                if (bVar11 < 0xe0) {
                  ppuVar29 = (uint **)((long)ppuVar26 + 2);
                  uVar37 = uVar39 << 6 | uVar37;
                }
                else {
                  uVar37 = *(byte *)((long)ppuVar26 + 2) & 0x3f | uVar37 << 6;
                  if (bVar11 < 0xf0) {
                    ppuVar29 = (uint **)((long)ppuVar26 + 3);
                    uVar37 = uVar37 | uVar39 << 0xc;
                  }
                  else {
                    ppuVar29 = (uint **)((long)ppuVar26 + 4);
                    uVar37 = *(byte *)((long)ppuVar26 + 3) & 0x3f | uVar37 << 6 |
                             (bVar11 & 7) << 0x12;
                  }
                }
              }
              else {
                ppuVar29 = (uint **)((long)ppuVar26 + 1);
              }
              ppuVar50 = (uint **)((long)ppuVar27 + ((long)ppuVar29 - (long)ppuVar26));
              ppuVar26 = ppuVar29;
              if ((uVar37 == 0x7c) || (uVar37 == 0x23)) {
                ppuVar46 = (uint **)0x0;
                ppuVar15 = ppuVar27;
                ppuVar48 = ppuVar50;
                ppuVar27 = ppuVar50;
                ppuStack_1f8 = ppuVar50;
                goto LAB_01d065a0;
              }
              ppuVar27 = ppuVar50;
            } while (ppuVar29 != ppuVar45);
            ppuStack_1f0 = (uint **)CONCAT71((int7)((ulong)ppuVar50 >> 8),1);
          }
LAB_01d065a0:
          ppuVar49 = (uint **)0x0;
          if ((long)ppuVar15 - (long)ppuVar40 != 0) {
            puStack_128 = (uint *)((long)ppuVar40 + (long)ppuVar43);
            ppuStack_218 = ppuVar44;
            ppuStack_200 = ppuVar43;
            ppuStack_1c0 = ppuVar45;
            uStack_120 = (long)ppuVar15 - (long)ppuVar40;
            cVar10 = func_0x02197270(&pppuStack_c8);
            ppuVar27 = ppuStack_1a8;
            ppuVar44 = ppuStack_218;
            param_1 = plStack_220;
            if (cVar10 != '\0') {
              ppuStack_1e8 = &puStack_128;
              ppuStack_1e0 = (uint **)&UNK_02154870;
              (*(code *)PTR_DAT_0415a4f8)(&ppuStack_1a0,&UNK_00365138,&ppuStack_1e8);
              uVar47 = extraout_RDX_06;
              ppuVar44 = ppuStack_218;
              param_1 = plStack_220;
              goto LAB_01d07429;
            }
            if ((uStack_120 == 5) &&
               ((uVar37 = *puStack_128 ^ 0x65736552, (byte)puStack_128[1] == 0x74 && uVar37 == 0 ||
                (uVar37 = *puStack_128 ^ 0x65776f50, (byte)puStack_128[1] == 0x72 && uVar37 == 0))))
            {
              ppuVar49 = (uint **)(ulong)uVar37;
              if (ppuStack_1a8 == ppuStack_1b8) {
                (*(code *)PTR_DAT_0415d468)(&ppuStack_1b8);
                ppuVar49 = extraout_RDX_01;
              }
              *(undefined8 *)(lStack_1b0 + (long)ppuVar27 * 0x18) = 0;
              goto code_r0x01d0688f;
            }
            uVar22 = 0;
LAB_01d06751:
            uVar25 = uStack_120 - uVar22;
            pbVar16 = (byte *)((long)puStack_128 + uVar22);
            if (0xf < uVar25) {
              uVar42 = ((ulong)(pbVar16 + 7) & 0xfffffffffffffff8) - (long)pbVar16;
              if (uVar42 == 0) {
                uVar42 = 0;
                goto LAB_01d067e5;
              }
              uVar41 = 0;
              do {
                if (pbVar16[uVar41] == 0x20) goto LAB_01d067b8;
                uVar41 = uVar41 + 1;
              } while (uVar42 != uVar41);
              for (; uVar41 = uVar42, uVar42 <= uVar25 - 0x10; uVar42 = uVar42 + 0x10) {
LAB_01d067e5:
                auVar52 = vpaddq_avx(*(undefined1 (*) [16])(pbVar16 + uVar42) ^ _DAT_0032c5f0,
                                     _DAT_003281c0);
                auVar52 = vpor_avx(auVar52,*(undefined1 (*) [16])(pbVar16 + uVar42) ^ _DAT_0032cb00)
                ;
                uVar41 = uVar42;
                if ((auVar52._8_8_ & auVar52._0_8_ & 0x8080808080808080) != 0x8080808080808080)
                break;
              }
              do {
                if (uVar25 == uVar41) goto LAB_01d0718f;
                if (pbVar16[uVar41] == 0x20) goto LAB_01d067b8;
                uVar41 = uVar41 + 1;
              } while( true );
            }
            if (uStack_120 == uVar22) goto LAB_01d0718f;
            uVar41 = 0;
            while (pbVar16[uVar41] != 0x20) {
              uVar41 = uVar41 + 1;
              if (uVar25 == uVar41) goto LAB_01d0718f;
            }
LAB_01d067b8:
            uVar25 = uVar41 + uVar22 + 1;
            uVar41 = uVar41 + uVar22;
            if ((uStack_120 <= uVar41) || (*(byte *)((long)puStack_128 + uVar41) != 0x20))
            goto LAB_01d06745;
            puStack_90 = (uint *)(uVar25 + (long)puStack_128);
            puStack_58 = puStack_128;
            uStack_50 = uVar41;
            lStack_88 = uStack_120 - uVar25;
            if (uVar41 != 2) {
LAB_01d075a5:
              ppuStack_1e8 = &puStack_58;
              ppuStack_1e0 = (uint **)&UNK_02154870;
              (*(code *)PTR_DAT_0415a4f8)(&ppuStack_1a0,&UNK_003a35e9,&ppuStack_1e8);
              pppuVar18 = &ppuStack_1a0;
              uVar47 = extraout_RDX_08;
              goto LAB_01d07638;
            }
            if ((short)*puStack_128 == 0x3150) {
              puVar21 = (undefined8 *)auStack_1c8;
              pcVar33 = acStack_234 + 3;
              ppuStack_230 = (uint **)0x0;
            }
            else if ((short)*puStack_128 == 0x3250) {
              ppuStack_230 = (uint **)0x1;
              puVar21 = (undefined8 *)((long)auStack_1c8 + 2);
              pcVar33 = acStack_234 + 2;
            }
            else if ((short)*puStack_128 == 0x3350) {
              ppuStack_230 = (uint **)0x2;
              puVar21 = (undefined8 *)((long)auStack_1c8 + 4);
              pcVar33 = acStack_234 + 1;
            }
            else {
              ppuStack_230 = (uint **)0x3;
              puVar21 = (undefined8 *)((long)auStack_1c8 + 6);
              pcVar33 = acStack_234;
              if ((short)*puStack_128 != 0x3450) goto LAB_01d075a5;
            }
            *pcVar33 = '\x01';
            switch(uStack_120 - uVar25) {
            case 1:
              bVar11 = (byte)*puStack_90 + 0xbf;
              if ((0x19 < bVar11) || ((0x2020803U >> (bVar11 & 0x1f) & 1) == 0)) break;
              uVar22 = (ulong)(byte)(&UNK_00453040)[bVar11];
code_r0x01d06af7:
              uVar47 = 1;
              goto code_r0x01d06afd;
            case 4:
              if (*puStack_90 == 0x70552043) {
                uVar22 = 0xb;
                goto code_r0x01d06af7;
              }
              break;
            case 5:
              if ((byte)puStack_90[1] == 0x74 && *puStack_90 == 0x72617453) {
                uVar22 = 4;
                goto code_r0x01d06af7;
              }
              break;
            case 6:
              if (((short)puStack_90[1] == 0x7369 && *puStack_90 == 0x78412058) ||
                 ((short)puStack_90[1] == 0x7369 && *puStack_90 == 0x78412059)) {
                uVar22 = (ulong)((short)puStack_90[1] == 0x7369 && *puStack_90 == 0x78412059);
                *(undefined1 *)((long)puVar21 + uVar22) = 1;
                uVar47 = 2;
              }
              else {
                ppuVar30 = ppuStack_228;
                if ((short)puStack_90[1] == 0x5220 && *puStack_90 == 0x64615044) {
                  uVar47 = 1;
                  uVar22 = 0;
                }
                else {
                  uVar47 = 1;
                  if ((short)puStack_90[1] == 0x4c20 && *puStack_90 == 0x64615044) {
                    uVar22 = 1;
                  }
                  else if ((short)puStack_90[1] == 0x4420 && *puStack_90 == 0x64615044) {
                    uVar22 = 2;
                  }
                  else if ((short)puStack_90[1] == 0x5520 && *puStack_90 == 0x64615044) {
                    uVar22 = 3;
                  }
                  else if ((short)puStack_90[1] == 0x7466 && *puStack_90 == 0x654c2043) {
                    uVar22 = 9;
                  }
                  else {
                    uVar22 = 10;
                    if ((short)puStack_90[1] != 0x6e77 || *puStack_90 != 0x6f442043) break;
                  }
                }
              }
code_r0x01d06afd:
              if (ppuStack_1a8 == ppuStack_1b8) {
                (*(code *)PTR_DAT_0415d468)(&ppuStack_1b8);
              }
              *(undefined8 *)(lStack_1b0 + (long)ppuVar27 * 0x18) = uVar47;
              *(uint ***)(lStack_1b0 + (long)ppuVar27 * 0x18 + 8) = ppuStack_230;
              *(ulong *)(lStack_1b0 + (long)ppuVar27 * 0x18 + 0x10) = uVar22;
              ppuVar49 = ppuStack_230;
code_r0x01d0688f:
              ppuStack_1a8 = (uint **)((long)ppuVar27 + 1);
              ppuVar27 = ppuVar50;
              ppuVar46 = ppuStack_1f0;
              ppuVar26 = ppuVar29;
              ppuVar48 = ppuStack_1f8;
              param_1 = plStack_220;
              ppuVar44 = ppuStack_218;
              ppuVar45 = ppuStack_1c0;
              ppuVar43 = ppuStack_200;
              goto LAB_01d065af;
            case 7:
              if (*(int *)((long)puStack_90 + 3) == 0x74686769 && *puStack_90 == 0x69522043) {
                uVar22 = 8;
                goto code_r0x01d06af7;
              }
            }
            ppuStack_1a0 = &puStack_58;
            ppuStack_198 = (uint **)&UNK_02154870;
            ppuStack_190 = &puStack_90;
            puStack_188 = &UNK_02154870;
            (*(code *)PTR_DAT_0415a4f8)(&ppuStack_1e8,&UNK_0037a806,&ppuStack_1a0);
            pppuVar18 = &ppuStack_1e8;
            uVar47 = extraout_RDX_09;
LAB_01d07638:
            auVar55._8_8_ = uVar47;
            auVar55._0_8_ = pppuVar18[1];
            ppuStack_208 = pppuVar18[2];
            ppuVar30 = ppuStack_228;
            ppuVar49 = *pppuVar18;
            ppuVar29 = pppuVar18[1];
            param_1 = plStack_220;
            ppuVar44 = ppuStack_218;
            goto joined_r0x01d07390;
          }
        } while( true );
      }
LAB_01d06bbd:
      if (*pbVar20 == 0x7c) {
        if (ppuStack_230 == (uint **)0xffffffffffffffff) {
          uVar47 = 0x28;
          ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x28,1);
          puVar7 = _UNK_004528e3;
          puVar6 = _UNK_004528db;
          puVar17 = _UNK_004528d3;
          if (ppuVar27 != (uint **)0x0) {
            *ppuVar27 = _DAT_004528cb;
            ppuVar27[1] = puVar17;
            ppuVar27[2] = puVar6;
            ppuVar27[3] = puVar7;
            ppuVar27[4] = (uint *)0x656d617266207473;
            ppuStack_1d8 = (uint **)0x28;
            ppuStack_1e8 = (uint **)0x28;
            goto LAB_01d078af;
          }
        }
        else {
          ppuStack_1b8 = (uint **)0x0;
          ppuStack_1e8 = (uint **)0x0;
          if (ppuStack_208 != (uint **)0x0) {
            ppuStack_1d0 = ppuStack_140 + (long)ppuStack_208 * 3;
            ppuVar49 = ppuStack_140;
LAB_01d06c0c:
            do {
              ppuStack_1f0 = ppuVar49 + 3;
              pbVar31 = (byte *)0x0;
              do {
                pbVar34 = pbVar16;
                if (pbVar31 == pbVar16) break;
                pbVar34 = pbVar31 + (long)pbVar20;
                bVar11 = *pbVar34;
                uVar37 = (uint)bVar11;
                if ((char)bVar11 < '\0') {
                  if (bVar11 < 0xe0) {
                    pbVar35 = pbVar34 + 2;
                    uVar37 = (uVar37 & 0x1f) << 6 | pbVar34[1] & 0x3f;
                  }
                  else {
                    uVar39 = pbVar34[2] & 0x3f | (pbVar34[1] & 0x3f) << 6;
                    if (bVar11 < 0xf0) {
                      pbVar35 = pbVar34 + 3;
                      uVar37 = uVar39 | (uVar37 & 0x1f) << 0xc;
                    }
                    else {
                      pbVar35 = pbVar34 + 4;
                      uVar37 = pbVar34[3] & 0x3f | uVar39 << 6 | (uVar37 & 7) << 0x12;
                    }
                  }
                }
                else {
                  pbVar35 = pbVar34 + 1;
                }
                pbVar34 = pbVar31;
                pbVar31 = pbVar35 + -(long)pbVar20;
              } while (uVar37 == 0x7c);
              ppuVar27 = (uint **)(pbVar16 + -(long)pbVar34);
              ppuVar46 = (uint **)(pbVar20 + (long)pbVar34);
              if (*ppuVar49 == (uint *)0x0) {
                if ((pbVar16 == pbVar34) || (*(byte *)ppuVar46 != 0x2e)) {
                  uVar47 = 0x31;
                  ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x31,1);
                  uVar8 = _UNK_00452e26;
                  uVar9 = _UNK_00452e1e;
                  if (ppuVar27 == (uint **)0x0) goto LAB_01d07b60;
                  uVar47 = CONCAT17(UNK_00452e1d,_UNK_00452e16);
                  *(ulong *)((long)ppuVar27 + 0x11) = CONCAT17(UNK_00452e15,_DAT_00452e0e);
                  *(undefined8 *)((long)ppuVar27 + 0x19) = uVar47;
                  *(undefined8 *)((long)ppuVar27 + 0x21) = uVar9;
                  *(undefined8 *)((long)ppuVar27 + 0x29) = uVar8;
                  puVar7 = _UNK_00452e05;
                  puVar17 = (uint *)CONCAT71(_DAT_00452e0e,UNK_00452e0d);
                  puVar6 = (uint *)CONCAT71(_UNK_00452e16,UNK_00452e15);
                  *ppuVar27 = _DAT_00452dfd;
                  ppuVar27[1] = puVar7;
                  ppuVar27[2] = puVar17;
                  ppuVar27[3] = puVar6;
                  ppuStack_1d8 = (uint **)0x31;
                  ppuStack_1e8 = (uint **)0x31;
                  goto LAB_01d078af;
                }
                pbVar16 = (byte *)((long)ppuVar27 + -1);
                pbVar20 = (byte *)((long)ppuVar46 + 1);
                ppuVar49 = ppuStack_1f0;
                if (ppuStack_1f0 == ppuStack_1d0) break;
                goto LAB_01d06c0c;
              }
              if ((int)*ppuVar49 != 1) {
                ppuStack_1f8 = (uint **)ppuVar49[2];
                ppuVar26 = (uint **)0x0;
LAB_01d06d98:
                uVar22 = (long)ppuVar27 - (long)ppuVar26;
                pbVar16 = (byte *)((long)ppuVar46 + (long)ppuVar26);
                ppuStack_218 = ppuVar44;
                if (0xf < uVar22) {
                  uVar25 = ((ulong)(pbVar16 + 7) & 0xfffffffffffffff8) - (long)pbVar16;
                  if (uVar25 == 0) {
                    uVar25 = 0;
                    goto LAB_01d06e15;
                  }
                  uVar42 = 0;
                  do {
                    if (pbVar16[uVar42] == 0x2c) goto LAB_01d06e84;
                    uVar42 = uVar42 + 1;
                  } while (uVar25 != uVar42);
                  for (; uVar42 = uVar25, uVar25 <= uVar22 - 0x10; uVar25 = uVar25 + 0x10) {
LAB_01d06e15:
                    auVar52 = vpaddq_avx(*(undefined1 (*) [16])(pbVar16 + uVar25) ^ _DAT_00326660,
                                         _DAT_003281c0);
                    auVar52 = vpor_avx(auVar52,*(undefined1 (*) [16])(pbVar16 + uVar25) ^
                                               _DAT_00331d30);
                    uVar42 = uVar25;
                    if ((auVar52._8_8_ & auVar52._0_8_ & 0x8080808080808080) != 0x8080808080808080)
                    break;
                  }
                  do {
                    if (uVar22 == uVar42) goto LAB_01d07866;
                    if (pbVar16[uVar42] == 0x2c) goto LAB_01d06e84;
                    uVar42 = uVar42 + 1;
                  } while( true );
                }
                if (ppuVar27 == ppuVar26) goto LAB_01d07866;
                uVar42 = 0;
                while (pbVar16[uVar42] != 0x2c) {
                  uVar42 = uVar42 + 1;
                  if (uVar22 == uVar42) goto LAB_01d07866;
                }
LAB_01d06e84:
                ppuVar48 = (uint **)((long)ppuVar26 + uVar42 + 1);
                ppuVar26 = (uint **)((long)ppuVar26 + uVar42);
                if ((ppuVar27 <= ppuVar26) || (*(byte *)((long)ppuVar46 + (long)ppuVar26) != 0x2c))
                goto LAB_01d06d82;
                ppuStack_200 = (uint **)ppuVar49[1];
                ppuStack_1a0 = ppuVar46;
                ppuStack_198 = ppuVar26;
                auVar54 = func_0x01ced2b0(ppuVar46);
                uVar22 = auVar54._8_8_;
                pcVar33 = auVar54._0_8_;
                if (uVar22 == 1) {
                  cVar10 = *pcVar33;
                  if ((cVar10 != '+') && (cVar10 != '-')) goto LAB_01d06f8e;
                }
                else if (uVar22 != 0) {
                  cVar10 = *pcVar33;
LAB_01d06f8e:
                  if (cVar10 == '-') {
                    if (2 < uVar22) {
                      uVar25 = 1;
                      bVar11 = 0;
                      do {
                        cVar10 = (char)((char)bVar11 * 10);
                        if ((((short)cVar10 != (short)((char)bVar11 * 10)) ||
                            (9 < (byte)pcVar33[uVar25] - 0x30)) ||
                           (cVar36 = (char)((byte)pcVar33[uVar25] - 0x30), bVar11 = cVar10 - cVar36,
                           SBORROW1(cVar10,cVar36))) goto LAB_01d0752b;
                        uVar25 = uVar25 + 1;
                      } while (uVar22 != uVar25);
                      goto LAB_01d07056;
                    }
                    bVar51 = true;
                    if (uVar22 == 1) goto LAB_01d0705e;
                    if ((byte)pcVar33[1] - 0x30 < 10) {
                      bVar11 = -(char)((byte)pcVar33[1] - 0x30);
                      goto LAB_01d07060;
                    }
                  }
                  else {
                    if (cVar10 == '+') {
                      auVar54._8_8_ = uVar22 - 1;
                      auVar54._0_8_ = pcVar33 + 1;
                    }
                    uVar22 = auVar54._8_8_;
                    if (uVar22 < 2) {
                      if (uVar22 == 0) {
LAB_01d0705e:
                        bVar51 = true;
                        bVar11 = 0;
                      }
                      else {
                        uVar37 = *auVar54._0_8_ - 0x30;
                        bVar51 = uVar37 < 10;
                        if (!bVar51) {
                          uVar37 = 1;
                        }
                        bVar11 = (byte)uVar37;
                      }
                    }
                    else {
                      uVar25 = 0;
                      bVar11 = 0;
                      do {
                        cVar10 = (char)((char)bVar11 * 10);
                        if ((((short)cVar10 != (short)((char)bVar11 * 10)) ||
                            (uVar37 = auVar54._0_8_[uVar25] - 0x30, 9 < uVar37)) ||
                           (cVar36 = (char)uVar37, bVar11 = cVar10 + cVar36, SCARRY1(cVar10,cVar36))
                           ) goto LAB_01d0752b;
                        uVar25 = uVar25 + 1;
                      } while (uVar22 != uVar25);
LAB_01d07056:
                      bVar51 = true;
                    }
LAB_01d07060:
                    if ((ppuVar26 == (uint **)0x5) && (bVar51)) {
                      if (ppuStack_200 < (uint **)0x4) {
                        if (ppuStack_1f8 < (uint **)0x2) {
                          pbVar16 = (byte *)((long)ppuVar27 - (long)ppuVar48);
                          pbVar20 = (byte *)((long)ppuVar46 + (long)ppuVar48);
                          *(byte *)((long)ppuStack_1f8 +
                                   (long)&ppuStack_1e8 + (long)ppuStack_200 * 2) = bVar11;
                          ppuVar49 = ppuStack_1f0;
                          ppuVar44 = ppuStack_218;
                          param_1 = plStack_220;
                          ppuVar29 = ppuStack_230;
                          if (ppuStack_1f0 == ppuStack_1d0) break;
                          goto LAB_01d06c0c;
                        }
                        uVar47 = 2;
                        ppuStack_200 = ppuStack_1f8;
                      }
                      else {
                        uVar47 = 4;
                      }
                      puStack_138 = &UNK_03ffc908;
                      goto LAB_01d07b92;
                    }
                  }
                }
LAB_01d0752b:
                pppuStack_c8 = &ppuStack_1a0;
                puStack_c0 = &UNK_02154870;
                (*(code *)PTR_DAT_0415a4f8)(&ppuStack_80,&UNK_00350300,&pppuStack_c8);
                ppuVar44 = ppuStack_218;
                param_1 = plStack_220;
                if (ppuStack_80 == (uint **)0xffffffffffffffff) goto LAB_01d072b6;
                ppuStack_1d8 = (uint **)auStack_78._8_8_;
                ppuVar29 = ppuStack_230;
                ppuVar27 = (uint **)auStack_78._0_8_;
                ppuStack_1e8 = ppuStack_80;
                goto LAB_01d078af;
              }
              if (pbVar16 == pbVar34) {
                uVar47 = 0x14;
                ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x14,1);
                puVar17 = _UNK_00452e36;
                if (ppuVar27 == (uint **)0x0) goto LAB_01d07b60;
                *ppuVar27 = _DAT_00452e2e;
                ppuVar27[1] = puVar17;
                *(undefined4 *)(ppuVar27 + 2) = 0x65756c61;
                ppuStack_1d8 = (uint **)0x14;
                ppuStack_1e8 = (uint **)0x14;
                goto LAB_01d078af;
              }
              bVar11 = *(byte *)ppuVar46;
              uVar37 = (uint)bVar11;
              if ((char)bVar11 < '\0') {
                uVar39 = bVar11 & 0x1f;
                uVar37 = *(byte *)((long)ppuVar46 + 1) & 0x3f;
                if (bVar11 < 0xe0) {
                  uVar37 = uVar39 << 6 | uVar37;
                }
                else {
                  uVar37 = *(byte *)((long)ppuVar46 + 2) & 0x3f | uVar37 << 6;
                  if (bVar11 < 0xf0) {
                    uVar37 = uVar37 | uVar39 << 0xc;
                  }
                  else {
                    uVar37 = *(byte *)((long)ppuVar46 + 3) & 0x3f | uVar37 << 6 |
                             (bVar11 & 7) << 0x12;
                  }
                }
              }
              ppuVar26 = (uint **)0x1;
              if (uVar37 != 0x2e) {
                ppuVar48 = (uint **)ppuVar49[1];
                if ((uint **)0x3 < ppuVar48) {
                  uVar47 = 4;
                  ppuStack_200 = ppuVar48;
LAB_01d07b92:
                  (*(code *)PTR_DAT_0415a238)(ppuStack_200,uVar47,puStack_138);
                  goto LAB_01d07bbc;
                }
                puVar1 = (ushort *)((long)&ppuStack_1b8 + (long)ppuVar48 * 2);
                *puVar1 = *puVar1 | (ushort)(1 << ((byte)ppuVar49[2] & 0xf));
                if ((0x7f < uVar37) && (ppuVar26 = (uint **)0x2, 0x7ff < uVar37)) {
                  ppuVar26 = (uint **)(4 - (ulong)(uVar37 < 0x10000));
                }
              }
              pbVar16 = (byte *)((long)ppuVar27 - (long)ppuVar26);
              if (ppuVar27 < ppuVar26 || pbVar16 == (byte *)0x0) {
                if (pbVar16 != (byte *)0x0) goto LAB_01d07b70;
              }
              else if ((char)*(byte *)((long)ppuVar46 + (long)ppuVar26) < -0x40) {
LAB_01d07b70:
                (*(code *)PTR_DAT_0415a718)(ppuVar46,ppuVar27,ppuVar26,ppuVar27,&UNK_03ffc8f0);
                goto LAB_01d07bbc;
              }
              pbVar20 = (byte *)((long)ppuVar46 + (long)ppuVar26);
              ppuVar49 = ppuStack_1f0;
            } while (ppuStack_1f0 != ppuStack_1d0);
          }
          pbVar31 = (byte *)0x0;
          do {
            pbVar34 = pbVar31;
            if (pbVar34 == pbVar16) {
              pbVar31 = (byte *)0x0;
              pbVar34 = (byte *)0x0;
              pbVar35 = pbVar16;
              break;
            }
            pbVar35 = pbVar34 + (long)pbVar20;
            bVar11 = *pbVar35;
            uVar37 = (uint)bVar11;
            if ((char)bVar11 < '\0') {
              if (bVar11 < 0xe0) {
                pbVar31 = pbVar35 + 2;
                uVar37 = (uVar37 & 0x1f) << 6 | pbVar35[1] & 0x3f;
              }
              else {
                uVar39 = pbVar35[2] & 0x3f | (pbVar35[1] & 0x3f) << 6;
                if (bVar11 < 0xf0) {
                  pbVar31 = pbVar35 + 3;
                  uVar37 = uVar39 | (uVar37 & 0x1f) << 0xc;
                }
                else {
                  pbVar31 = pbVar35 + 4;
                  uVar37 = pbVar35[3] & 0x3f | uVar39 << 6 | (uVar37 & 7) << 0x12;
                }
              }
            }
            else {
              pbVar31 = pbVar35 + 1;
            }
            pbVar31 = pbVar31 + -(long)pbVar20;
            pbVar35 = pbVar31;
          } while (uVar37 == 0x7c);
          do {
            while( true ) {
              pbVar38 = pbVar31;
              if (pbVar35 == pbVar16) goto LAB_01d07267;
              pbVar28 = pbVar16 + (long)pbVar20;
              bVar11 = pbVar28[-1];
              pbVar38 = pbVar16;
              if (-1 < (char)bVar11) break;
              bVar3 = pbVar28[-2];
              if ((char)bVar3 < -0x40) {
                bVar4 = pbVar28[-3];
                if ((char)bVar4 < -0x40) {
                  pbVar16 = pbVar28 + -4;
                  uVar37 = bVar4 & 0x3f | (pbVar28[-4] & 7) << 6;
                }
                else {
                  pbVar16 = pbVar28 + -3;
                  uVar37 = bVar4 & 0xf;
                }
                uVar37 = bVar3 & 0x3f | uVar37 << 6;
              }
              else {
                pbVar16 = pbVar28 + -2;
                uVar37 = bVar3 & 0x1f;
              }
              pbVar16 = pbVar16 + -(long)pbVar20;
              if ((bVar11 & 0x3f | uVar37 << 6) != 0x7c) goto LAB_01d07267;
            }
            pbVar16 = pbVar28 + -(long)pbVar20 + -1;
          } while (bVar11 == 0x7c);
LAB_01d07267:
          if (pbVar38 == pbVar34) {
            auVar2._8_8_ = 0;
            auVar2._0_8_ = ppuStack_1e8;
            auVar52 = vpmovzxwd_avx(auVar2);
            auVar55 = vpslld_avx(auVar52,0x10);
            auVar53._8_8_ = 0;
            auVar53._0_8_ = ppuStack_1b8;
            auVar52 = vpshufb_avx(auVar53,_DAT_0032d060);
            auVar52 = vpblendw_avx(auVar52,auVar55,0xaa);
            auVar55 = vpshufb_avx(auVar53,_DAT_003273d0);
            auStack_78 = vpor_avx(auVar52,auVar55);
            ppuStack_80 = (uint **)0xffffffffffffffff;
LAB_01d072b6:
            lVar19 = lStack_160;
            if (lStack_160 == lStack_170) {
              (*(code *)PTR_DAT_0415d470)(&lStack_170);
            }
            puVar24 = auStack_78;
            puVar21 = (undefined8 *)(lStack_168 + lVar19 * 0x10);
            *puVar21 = auStack_78._0_8_;
            puVar21[1] = auStack_78._8_8_;
            lStack_160 = lVar19 + 1;
            uStack_20c = 0;
            ppuVar49 = ppuStack_230;
joined_r0x01d06494:
            ppuVar29 = (uint **)auStack_158._0_8_;
            if (((ulong)ppuStack_1c0 & 1) != 0) goto LAB_01d0767c;
            goto LAB_01d060d2;
          }
          uVar47 = 0x23;
          ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x23,1);
          puVar7 = _UNK_00452e84;
          puVar6 = _UNK_00452e7c;
          puVar17 = _UNK_00452e74;
          if (ppuVar27 != (uint **)0x0) {
            *ppuVar27 = _DAT_00452e6c;
            ppuVar27[1] = puVar17;
            ppuVar27[2] = puVar6;
            ppuVar27[3] = puVar7;
            pbVar16 = (byte *)((long)ppuVar27 + 0x1f);
            pbVar16[0] = 0x74;
            pbVar16[1] = 0x72;
            pbVar16[2] = 0x6f;
            pbVar16[3] = 0x6c;
            ppuStack_1d8 = (uint **)0x23;
            ppuVar29 = ppuStack_230;
            ppuStack_1e8 = (uint **)0x23;
            goto LAB_01d078af;
          }
        }
        goto LAB_01d07b60;
      }
    }
    else {
      if (pbVar16 == (byte *)0x8) {
        if ((*(long *)pbVar20 == 0x5d7475706e492f5b) &&
           (uStack_20c = 0x6e492f01, ppuStack_230 != (uint **)0xffffffffffffffff))
        goto joined_r0x01d06494;
        goto LAB_01d064ba;
      }
      if ((byte *)0x6 < pbVar16) goto LAB_01d064ba;
      if (pbVar16 != (byte *)0x0) goto LAB_01d06bbd;
    }
    uVar47 = 0x2f;
    ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x2f,1);
    uVar9 = _UNK_004528c3;
    if (ppuVar27 != (uint **)0x0) {
      uVar47 = CONCAT71(_UNK_004528b4,UNK_004528b3);
      uVar8 = CONCAT71(_UNK_004528bc,UNK_004528bb);
      *(ulong *)((long)ppuVar27 + 0xf) = CONCAT71(_UNK_004528ac,DAT_004528ab);
      *(undefined8 *)((long)ppuVar27 + 0x17) = uVar47;
      *(undefined8 *)((long)ppuVar27 + 0x1f) = uVar8;
      *(undefined8 *)((long)ppuVar27 + 0x27) = uVar9;
      puVar17 = (uint *)CONCAT17(DAT_004528ab,_UNK_004528a4);
      puVar6 = (uint *)CONCAT17(UNK_004528b3,_UNK_004528ac);
      puVar7 = (uint *)CONCAT17(UNK_004528bb,_UNK_004528b4);
      *ppuVar27 = _DAT_0045289c;
      ppuVar27[1] = puVar17;
      ppuVar27[2] = puVar6;
      ppuVar27[3] = puVar7;
      ppuStack_1d8 = (uint **)0x2f;
      ppuStack_1e8 = (uint **)0x2f;
      goto LAB_01d078af;
    }
  }
  else {
    uVar47 = 0x21;
    ppuVar27 = (uint **)(*(code *)PTR_DAT_0415a1f8)(0x21,1);
    puVar7 = _UNK_0045290b;
    puVar6 = _UNK_00452903;
    puVar17 = _UNK_004528fb;
    if (ppuVar27 != (uint **)0x0) {
      *ppuVar27 = _DAT_004528f3;
      ppuVar27[1] = puVar17;
      ppuVar27[2] = puVar6;
      ppuVar27[3] = puVar7;
      *(byte *)(ppuVar27 + 4) = 0x5d;
      ppuStack_1d8 = (uint **)0x21;
      ppuStack_1e8 = (uint **)0x21;
      ppuVar29 = ppuStack_230;
      ppuVar30 = ppuStack_228;
      param_1 = plStack_220;
      goto LAB_01d078af;
    }
  }
LAB_01d07b60:
  (*(code *)PTR_DAT_0415a1e8)(1,uVar47);
LAB_01d07bbc:
                    /* WARNING: Does not return */
  pcVar5 = (code *)invalidInstructionException();
  (*pcVar5)();
}

