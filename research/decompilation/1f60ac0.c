
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

undefined1  [16]
FUN_02060ac0(undefined *param_1,undefined8 param_2,char *param_3,undefined *param_4,long param_5,
            ulong param_6)

{
  double dVar1;
  code *pcVar2;
  undefined1 auVar3 [16];
  undefined1 auVar4 [32];
  unkbyte10 Var5;
  undefined1 uVar6;
  undefined8 in_RAX;
  undefined8 uVar7;
  long lVar8;
  bool bVar9;
  ushort uVar10;
  int iVar11;
  int iVar12;
  long lVar13;
  undefined2 uVar14;
  ushort uVar15;
  ulong uVar16;
  char cVar17;
  short sVar18;
  uint uVar19;
  uint uVar20;
  undefined **ppuVar21;
  long lVar22;
  ulong uVar23;
  char cVar24;
  ushort uVar25;
  uint uVar26;
  uint uVar27;
  uint uVar28;
  byte bVar29;
  ulong unaff_R12;
  int iVar30;
  int iVar31;
  uint uVar32;
  int unaff_R15D;
  uint uVar33;
  undefined1 auVar34 [16];
  undefined1 auVar35 [16];
  unkbyte10 Var36;
  undefined1 uStack_99;
  long lStack_98;
  ulong uStack_90;
  uint uStack_84;
  ulong uStack_80;
  undefined *puStack_78;
  undefined8 uStack_70;
  undefined1 uStack_68;
  long lStack_50;
  ulong uStack_40;
  long lStack_38;
  
  if (param_4 == (undefined *)0x0) {
    (*(code *)PTR_DAT_0415a238)(0,0,&UNK_04018410);
    goto code_r0x0206156c;
  }
  uVar7 = CONCAT71((int7)((ulong)in_RAX >> 8),1);
  lVar8 = CONCAT71((int7)((ulong)param_3 >> 8),0x40);
  switch(*param_3) {
  case '\0':
    goto code_r0x02060b42;
  case '\x01':
  case '\x02':
  case '\x03':
    goto LAB_020610d5;
  case '\x04':
    if (param_4 == (undefined *)0x1) goto LAB_020610d5;
    uVar23 = (ulong)(byte)param_3[1] * 8;
    auVar35._8_8_ = *(ulong *)(param_1 + 0x4b348);
    auVar35._0_8_ = uVar23 + 8;
    if (*(ulong *)(param_1 + 0x4b348) < uVar23 + 8) {
code_r0x02061403:
      (*(code *)PTR_DAT_0415a1e0)(uVar23,auVar35._0_8_,auVar35._8_8_,&UNK_04018428);
code_r0x02061416:
      puStack_78 = &UNK_00c7b4b2;
      uStack_70 = 9;
      uStack_68 = 0;
      param_4 = &UNK_04018338;
      (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&puStack_78,&UNK_04018338,&UNK_04018458);
code_r0x02061455:
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7b4e6,0x33,&UNK_040183b0);
code_r0x0206146e:
      uVar10 = (ushort)param_4;
      cVar17 = '5';
      Var36 = (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7b555,0x35,&UNK_040183f8);
code_r0x02061487:
      uVar10 = uVar10 + 0x3c;
      sVar18 = -1;
      Var5 = Var36;
code_r0x02060f6a:
      uVar15 = (short)((unkuint10)Var5 >> 0x40) + (short)uStack_80 + sVar18;
      if ((short)uVar15 < 0) {
        uVar15 = uVar15 + 0x3c;
        cVar24 = -1;
      }
      else if (uVar15 < 0x3c) {
        cVar24 = '\0';
      }
      else {
        uVar15 = uVar15 - 0x3c;
        cVar24 = '\x01';
      }
      bVar29 = (char)unaff_R12 + cVar17 + cVar24;
      if ((char)bVar29 < '\0') {
        if (bVar29 < 0xe8) {
          bVar29 = bVar29 + 0x30;
          sVar18 = -2;
        }
        else {
          bVar29 = bVar29 + 0x18;
          sVar18 = -1;
        }
      }
      else if (bVar29 < 0x18) {
        sVar18 = 0;
      }
      else if (bVar29 < 0x30) {
        bVar29 = bVar29 - 0x18;
        sVar18 = 1;
      }
      else {
        bVar29 = bVar29 - 0x30;
        sVar18 = 2;
      }
      uVar20 = sVar18 + (int)uStack_40;
      iVar12 = -unaff_R15D;
      if (-unaff_R15D < 0) {
        iVar12 = unaff_R15D;
      }
      uVar25 = ((iVar12 * 0x20003d7 & 0x6007c0fU) < 0x7c01) + 0x16d;
      sVar18 = (short)uVar20;
      if ((short)uVar25 < sVar18) {
        uVar20 = (int)sVar18 - (uint)uVar25;
        iVar12 = unaff_R15D + 1;
      }
      else {
        iVar12 = unaff_R15D;
        if (sVar18 < 1) {
          iVar12 = unaff_R15D + -1;
          lVar8 = -(long)iVar12;
          if (0 < unaff_R15D) {
            lVar8 = (long)iVar12;
          }
          uVar20 = (ushort)(sVar18 + (ushort)((lVar8 * 0x4000000028f5c28f & 0xc000000f8000000fU) <
                                             0xf80000001)) + 0x16d;
        }
      }
      if (iVar12 - 10000U < 0xffffb1e1) {
code_r0x0206156c:
        (*(code *)PTR_DAT_0415a990)(&UNK_00c7b598,0x21,&UNK_04018488);
        pcVar2 = (code *)swi(3);
        auVar35 = (*pcVar2)();
        return auVar35;
      }
      uVar19 = (uint)(((ulong)uVar10 << 0x20) + ((ulong)bVar29 << 0x30) + ((ulong)uVar15 << 0x28) >>
                     0x20);
      iVar30 = -iVar12;
      if (-iVar12 < 0) {
        iVar30 = iVar12;
      }
      uVar20 = uVar20 & 0xffff |
               (uint)((iVar30 * 0x20003d7 & 0x6007c0fU) < 0x7c01) << 9 | iVar12 << 10;
      unaff_R15D = (int)uVar20 >> 10;
      iVar12 = unaff_R15D + 999999;
      iVar30 = (int)((ulong)((long)iVar12 * -0x51eb851f) >> 0x20);
      iVar30 = (iVar30 >> 5) - (iVar30 >> 0x1f);
      uVar16 = (long)iVar12 * 0x5b5;
      uVar23 = uVar16 + 3;
      if (-1 < (long)uVar16) {
        uVar23 = uVar16;
      }
      iVar31 = (int)(uVar23 >> 2);
      iVar12 = iVar12 / 400;
code_r0x02061173:
      iVar31 = iVar12 + iVar30 + iVar31;
      uVar26 = uVar20 & 0x1ff;
      iVar30 = iVar31 + uVar26;
      iVar12 = (int)((ulong)((long)(int)(iVar31 + uVar26 + -0x15aae433) * -0x6db6db6d) >> 0x20) +
               iVar30 + -0x15aae433;
      uVar28 = ((uVar20 >> 9 & 1) != 0) + 0x3b;
      uVar20 = uVar28;
      if (uVar26 <= uVar28) {
        uVar20 = 0;
      }
      uVar32 = (uVar26 - uVar20) * 0x10c + 0x1f5c >> 0xd;
      uVar20 = (uVar26 - uVar20) - (uVar32 * 0xf4d + 0x70e6 >> 7);
      uVar33 = unaff_R15D - 0x76c;
      iVar31 = uVar33 / 100 + (uVar33 / 10000) * -100;
      uVar27 = (uint)(byte)((char)uVar20 + (char)((uVar20 & 0xff) * 0x29 >> 0xc) * -100);
      uVar20 = uVar32 + (uint)(uVar28 < uVar26) * 2 & 0xff;
      auVar35 = vpsrld_avx(ZEXT416(uVar20 * 0xcd),0xb);
      auVar35 = vpinsrb_avx(auVar35,uVar27 * 0x67 >> 10,2);
      auVar35 = vpinsrb_avx(auVar35,(byte)(((byte)((uVar19 >> 0x10) * 0xcd >> 10) & 0x3e) * '\x03' +
                                          (char)(uVar19 >> 0x10)) | 0x80,4);
      auVar35 = vpinsrb_avx(auVar35,(uVar19 >> 8 & 0xff) / 10,6);
      auVar35 = vpmullw_avx(auVar35,_UNK_0032de30);
      auVar34 = vpshufb_avx(auVar35,_UNK_0032a1a0);
      auVar35 = vpinsrb_avx(ZEXT416(uVar20),uVar27,1);
      auVar35 = vpinsrb_avx(auVar35,uVar19 >> 8,3);
      auVar3[0] = auVar34[0] + auVar35[0];
      auVar3[1] = auVar34[1] + auVar35[1];
      auVar3[2] = auVar34[2] + auVar35[2];
      auVar3[3] = auVar34[3] + auVar35[3];
      auVar3[4] = auVar34[4] + auVar35[4];
      auVar3[5] = auVar34[5] + auVar35[5];
      auVar3[6] = auVar34[6] + auVar35[6];
      auVar3[7] = auVar34[7] + auVar35[7];
      auVar3[8] = auVar34[8] + auVar35[8];
      auVar3[9] = auVar34[9] + auVar35[9];
      auVar3[10] = auVar34[10] + auVar35[10];
      auVar3[0xb] = auVar34[0xb] + auVar35[0xb];
      auVar3[0xc] = auVar34[0xc] + auVar35[0xc];
      auVar3[0xd] = auVar34[0xd] + auVar35[0xd];
      auVar3[0xe] = auVar34[0xe] + auVar35[0xe];
      auVar3[0xf] = auVar34[0xf] + auVar35[0xf];
      auVar4 = vpmovzxbq_avx2(auVar3);
      auVar4 = vpsllvq_avx2(auVar4,_UNK_0033b560);
      auVar35 = vpor_avx(auVar4._0_16_,auVar4._16_16_);
      auVar3 = vpshufd_avx(auVar35,0xee);
      auVar35 = vpor_avx(auVar35,auVar3);
      puStack_78 = (undefined *)
                   (auVar35._0_8_ |
                    (ulong)(byte)(((byte)((uVar19 & 0xff) / 5) & 0xfe) * '\x03' + (char)uVar19) |
                    (ulong)(((uVar33 % 100) / 5 & 0x3e) * 3 + uVar33 % 100) << 0x30 |
                    (ulong)(((uint)(iVar31 * 0x67) >> 9 & 0x7e) * 3 + iVar31) << 0x38 |
                   *(ulong *)(&UNK_00c7f9f0 +
                             (long)(((iVar12 >> 2) - (iVar12 >> 0x1f)) * -7 + iVar30 + -0x15aae433)
                             * 8));
      goto code_r0x02061386;
    }
    ppuVar21 = (undefined **)(uVar23 + *(long *)(param_1 + 0x4b340));
    uVar23 = 8;
    if (param_6 < 8) {
      uVar23 = param_6;
    }
    goto code_r0x020610c8;
  case '\x05':
    if (param_4 < (undefined *)0xa) goto LAB_020610d5;
    lVar8 = (ulong)(byte)param_3[1] * 8;
    uVar23 = lVar8 + 8;
    if (*(ulong *)(param_1 + 0x4b348) < uVar23) {
code_r0x020613f3:
      auVar35 = (*(code *)PTR_DAT_0415a1e0)(lVar8);
      goto code_r0x02061403;
    }
    *(undefined8 *)(*(long *)(param_1 + 0x4b340) + lVar8) = *(undefined8 *)(param_3 + 2);
    (*(code *)PTR_memset_0415a700)(param_5,0,param_6 != 0);
    param_1[0x4b350] = 1;
    *(long *)(param_1 + 0x49a98) = *(long *)(param_1 + 0x4a920) + *(long *)(param_1 + 0x48db0);
    param_1[0x49aa0] = 1;
    func_0x01ec0150(param_1);
    break;
  case '\x06':
code_r0x02060c6a:
    puStack_78 = (undefined *)CONCAT62(puStack_78._2_6_,0x1000);
code_r0x020610b1:
    puStack_78._0_3_ = (uint3)(ushort)puStack_78;
    uVar23 = 3;
    if (param_6 < 3) {
      uVar23 = param_6;
    }
    ppuVar21 = &puStack_78;
code_r0x020610c8:
    (*(code *)PTR_memcpy_0415a260)(param_5,ppuVar21,uVar23);
    break;
  case '\a':
    if (param_4 == (undefined *)0x1) goto LAB_020610d5;
    bVar29 = param_3[1];
    uVar20 = (uint)bVar29;
    lStack_98 = param_5;
    uStack_90 = param_6;
    if (bVar29 != 0) {
      if (bVar29 != 2) {
code_r0x020613d5:
        if (uVar20 == 1) {
          uVar23 = 0x57;
          lVar8 = (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7b4bb,0x57,&UNK_04018398);
          goto code_r0x020613f3;
        }
        goto code_r0x02061455;
      }
      dVar1 = *(double *)(param_1 + 0x4af98);
      lVar8 = 0x7fffffffffffffff;
      if (dVar1 <= _UNK_003f1048) {
        lVar8 = (long)dVar1;
      }
      lVar13 = 0;
      if (!NAN(dVar1)) {
        lVar13 = lVar8;
      }
      lVar13 = lVar13 + *(long *)(param_1 + 0xa20);
      if (lVar13 - 0x3afff44180U < 0xffffff6d0f110a00) goto code_r0x02061416;
      uVar23 = lVar13 % 0x15180;
      iVar12 = (int)(lVar13 >> 0x3f);
      if (uVar23 == 0) {
        iVar12 = 0;
      }
      iVar30 = (int)(lVar13 / 0x15180);
      uVar16 = (ulong)((int)uVar23 + 0x15180);
      if (-1 < (long)uVar23) {
        uVar16 = uVar23;
      }
      uVar23 = (ulong)(uint)(iVar12 + 0x33d8ddd5 + iVar30) * 0xe5ac1af3;
      uVar20 = (uint)(uVar23 >> 0x20);
      bVar9 = (uVar23 >> 0x2f & 3) == 0 || 0x28ee953 < (uint)(uVar23 >> 0xf);
      uVar23 = (ulong)(((uVar20 >> 0xf) + 0x33d8ddd5 + iVar12 + iVar30) - (uVar20 >> 0x11)) *
               0xb36d8398;
      uVar19 = (uint)((uVar23 >> 8 & 0xffffffff) * 0x5b5 >> 0x22) + (uint)bVar9;
      uStack_40 = (ulong)uVar19;
      uStack_84 = (uint)(uVar23 >> 0x28) * 0x400 +
                  (uint)(bVar9 && (uVar23 >> 0x28 & 3) == 0) * 0x200 + 0x6ec2c000 | uVar19;
      uVar23 = uVar16 & 0xffffffff;
      unaff_R12 = uVar23 / 0xe10;
      uStack_80 = (ulong)((uint)(((int)uVar16 + (int)(uVar23 / 0xe10) * -0xe10) * 0x889) >> 0x11);
      uVar20 = (int)uVar16 + (int)(uVar23 / 0x3c) * -0x3c;
      unaff_R15D = (int)uStack_84 >> 10;
      iVar12 = unaff_R15D + 999999;
      iVar30 = (int)((ulong)((long)iVar12 * -0x51eb851f) >> 0x20);
      iVar30 = (iVar30 >> 5) - (iVar30 >> 0x1f);
      uVar16 = (long)iVar12 * 0x5b5;
      uVar23 = uVar16 + 3;
      if (-1 < (long)uVar16) {
        uVar23 = uVar16;
      }
      iVar12 = iVar12 / 400;
      iVar31 = (int)(uVar23 >> 2);
      lStack_38 = unaff_R12 * 0xe10 + (ulong)uVar20 + uStack_80 * 0x3c + -0x1cc1e47d4e80 +
                  (long)(int)(uVar19 + iVar30 + iVar12 + iVar31) * 0x15180;
      lVar8 = (*(code *)PTR_localtime_r_0415fd68)(&lStack_38,&puStack_78);
      if (((lVar8 == 0) || (iVar11 = (int)lStack_50, iVar11 != lStack_50)) ||
         (iVar11 - 0x16da0U < 0xfffd24c1)) {
        param_4 = &UNK_04018318;
        uVar20 = (*(code *)PTR_DAT_0415a318)
                           (&UNK_00c7b56f,0x29,&uStack_99,&UNK_04018318,&UNK_04018470);
        goto code_r0x020613d5;
      }
      cVar17 = (char)(iVar11 / 0xe10);
      uVar19 = ((uint)((iVar11 % 0xe10) * -0x7777) >> 0x10) + iVar11 % 0xe10;
      uVar19 = ((int)(short)uVar19 >> 5) + ((uVar19 & 0xffff) >> 0xf);
      uVar14 = (undefined2)uVar19;
      Var5 = CONCAT28(uVar14,uStack_90);
      Var36 = CONCAT28(uVar14,uStack_90);
      if (((iVar11 % 0x3c & 0xffU) != 0 || (iVar11 / 0xe10 & 0xffU) != 0) || (uVar19 & 0xff) != 0) {
        uVar10 = (short)(iVar11 % 0x3c) + (short)uVar20;
        if ((short)uVar10 < 0) goto code_r0x02061487;
        if (uVar10 < 0x3c) {
          sVar18 = 0;
          Var5 = CONCAT28(uVar14,uStack_90);
        }
        else {
          uVar10 = uVar10 - 0x3c;
          sVar18 = 1;
        }
        goto code_r0x02060f6a;
      }
      uVar19 = (uint)((unaff_R12 << 0x30) >> 0x20) | (uint)((uStack_80 << 0x28) >> 0x20) | uVar20;
      uVar20 = uStack_84;
      goto code_r0x02061173;
    }
    puStack_78 = (undefined *)CONCAT62(puStack_78._2_6_,*(undefined2 *)(param_1 + 0xa2c));
code_r0x02061386:
    (*(code *)PTR_memcpy_0415a260)();
    lVar8 = 0;
    uVar7 = 0;
    if (uStack_90 < 9) goto LAB_020610d5;
    *(undefined1 *)(lStack_98 + 8) = 0;
    break;
  case '\b':
    if (param_4 < (undefined *)0xa) goto LAB_020610d5;
    cVar17 = param_3[1];
    if (cVar17 != '\0') {
      if (cVar17 != '\x01') {
        if (cVar17 == '\x02') {
          lVar8 = 0;
          uVar7 = 0;
          if ((param_1[0xa2c] & 2) != 0) goto LAB_020610d5;
          (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7b52a,0x57,&UNK_040183e0);
          goto code_r0x02060c6a;
        }
        goto code_r0x0206146e;
      }
      lVar8 = 0;
      uVar7 = 0;
      if ((param_1[0xa2c] & 1) != 0) goto LAB_020610d5;
      param_1 = &UNK_00c7b4ff;
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7b4ff,0x57,&UNK_040183c8);
    }
    *(undefined2 *)(param_1 + 0xa2c) = *(undefined2 *)(param_3 + 2);
    (*(code *)PTR_memset_0415a700)(param_5,0,param_6 != 0);
    break;
  default:
    if (*param_3 != -1) goto LAB_020610d5;
    goto code_r0x02060b42;
  }
  lVar8 = 0;
  uVar7 = 0;
LAB_020610d5:
  auVar34._8_8_ = lVar8;
  auVar34._0_8_ = uVar7;
  return auVar34;
code_r0x02060b42:
  lVar13 = *(long *)(param_1 + 0x4b288);
  if (lVar13 != 0) {
    lVar8 = *(long *)(param_1 + 0x4b280);
    lVar22 = 0;
    do {
      if (*(char *)(lVar8 + lVar22) == '\x01') {
        uVar6 = 0xc0;
        goto LAB_020610a8;
      }
      lVar22 = lVar22 + 1;
    } while (lVar13 != lVar22);
    lVar22 = 0;
    do {
      if (*(char *)(lVar8 + lVar22) == '\0') {
        uVar6 = 0x80;
LAB_020610a8:
        puStack_78 = (undefined *)((ulong)CONCAT61(puStack_78._2_6_,uVar6) << 8);
        goto code_r0x020610b1;
      }
      lVar22 = lVar22 + 1;
    } while (lVar13 != lVar22);
  }
  lVar8 = CONCAT71((int7)((ulong)lVar8 >> 8),0x80);
  goto LAB_020610d5;
}

