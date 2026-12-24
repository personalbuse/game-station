
/* WARNING: Possible PIC construction at 0x022e862a: Changing call to branch */
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_022e7b10(long param_1,long param_2,ulong param_3,char *param_4,long *param_5,long *param_6)

{
  undefined1 auVar1 [16];
  undefined1 auVar2 [16];
  undefined1 auVar3 [16];
  undefined1 auVar4 [16];
  code *pcVar5;
  undefined1 auVar6 [32];
  undefined1 auVar7 [32];
  undefined1 auVar8 [32];
  uint uVar9;
  uint uVar10;
  undefined8 uVar11;
  undefined4 uVar12;
  short sVar13;
  short sVar14;
  byte bVar15;
  char cVar16;
  long lVar17;
  undefined8 uVar18;
  long lVar19;
  undefined *puVar20;
  ushort uVar21;
  uint uVar22;
  char *unaff_RBX;
  long unaff_RBP;
  long *plVar23;
  ulong uVar24;
  ulong uVar25;
  undefined *puVar26;
  ulong uVar27;
  long lVar28;
  ulong uVar29;
  undefined1 (*pauVar30) [16];
  long unaff_R12;
  undefined1 (*pauVar31) [16];
  undefined8 unaff_R13;
  long *unaff_R14;
  long *unaff_R15;
  long *plVar32;
  undefined1 auVar33 [32];
  undefined1 auVar34 [32];
  undefined1 auVar35 [32];
  undefined1 auVar36 [32];
  undefined1 auVar37 [32];
  undefined1 auVar38 [32];
  undefined1 auVar39 [32];
  undefined1 auVar40 [32];
  undefined1 auVar41 [32];
  undefined1 auVar42 [32];
  undefined1 auVar43 [16];
  undefined8 auStack_390 [2];
  undefined1 uStack_379;
  long *plStack_378;
  long *plStack_370;
  undefined8 uStack_368;
  long lStack_360;
  long lStack_358;
  undefined4 uStack_350;
  undefined4 uStack_34c;
  undefined8 uStack_348;
  undefined1 auStack_340 [12];
  ulong uStack_330;
  undefined8 uStack_328;
  long lStack_320;
  undefined8 uStack_318;
  undefined8 uStack_310;
  long lStack_308;
  
  *(char *)(param_1 + 0x4af2a) = param_4[0x38];
  if (param_4[0x39] != '\0') {
    *(undefined4 *)(param_1 + 0xb18) = 0x400000;
  }
  if (param_4[0x10] != '\0') {
    *(undefined4 *)(param_1 + 0x4b408) = *(undefined4 *)(param_4 + 0x14);
    *(undefined1 *)(param_1 + 0x4b479) = 1;
  }
  auStack_390[0] = 0x22e7b7f;
  plStack_378 = param_5;
  plStack_370 = param_6;
  lStack_360 = param_2;
  FUN_01f54360(param_1,param_2,param_3);
  uVar22 = *(uint *)(param_1 + 0xb18);
  uVar24 = (ulong)uVar22;
  auStack_390[0] = 0x22e7b95;
  lVar17 = (*(code *)PTR_DAT_0415a208)(uVar24,0x10000);
  if (*(long *)(param_1 + 0xa60) != 0) {
    auStack_390[0] = 0x22e7bb1;
    (*(code *)PTR_DAT_0415a198)(*(undefined8 *)(param_1 + 0xa68));
  }
  *(ulong *)(param_1 + 0xa60) = uVar24;
  *(long *)(param_1 + 0xa68) = lVar17;
  *(ulong *)(param_1 + 0xa70) = uVar24;
  auStack_390[0] = 0x22e7bd5;
  (*(code *)PTR_DAT_0415de68)(lVar17,uVar24);
  if ((0x31b < uVar22) && (*(uint *)(lVar17 + 0x318) = uVar22, 0x3f3 < uVar22)) {
    *(uint *)(lVar17 + 0x3f0) = uVar22;
  }
  *(undefined8 *)(param_1 + 0x4b608) = 0x400000000e;
  lVar17 = *plStack_370;
  auStack_390[0] = 0x22e7c21;
  func_0x0219d200(param_1,lVar17 != -1);
  auStack_390[0] = 0x22e7c29;
  func_0x01d1a530(param_1);
  auStack_390[0] = 0x22e7c3b;
  func_0x01e7bcf0(param_1,lVar17 != -1);
  if (lVar17 != -1) {
    if (param_3 < 0x3f) {
      auStack_390[0] = 0x22e86a5;
      (*(code *)PTR_DAT_0415a238)(0x3e,param_3,&UNK_0400d248);
      goto LAB_022e86b9;
    }
    bVar15 = *(char *)(lStack_360 + 0x3e) + 0xbc;
    auStack_390[0] = 0x22e7c7c;
    func_0x01f493c0(&uStack_328,param_1,plStack_370,
                    (byte)(0x329025 >> (bVar15 & 0x1f)) & bVar15 < 0x16);
    plVar32 = (long *)(param_1 + 0xd30);
    auStack_390[0] = 0x22e7c8c;
    func_0x022c0c60(plVar32);
    auStack_390[0] = 0x22e7c9f;
    (*(code *)PTR_memcpy_0415a260)(plVar32,&uStack_328,0x2f0);
    if (*plVar32 == -1) {
      auStack_390[0] = 0x22e7d41;
      func_0x01e7c130(param_1 + 0x4afc0);
      if (*(long *)(param_1 + 0x4b260) != 0) {
        auStack_390[0] = 0x22e7d54;
        (*(code *)PTR_DAT_0415d5b0)();
        *(undefined8 *)(param_1 + 0x4b260) = 0;
      }
      auStack_390[0] = 0x22e7d66;
      (*(code *)PTR_DAT_041601a0)();
      auStack_390[0] = 0x22e7d74;
      (*(code *)PTR_DAT_041601a8)(*(undefined8 *)(param_1 + 0x4b480));
      plVar32 = plStack_370;
      if (lVar17 != 0) {
        auStack_390[0] = 0x22e7d88;
        (*(code *)PTR_DAT_0415a198)(plStack_370[1]);
      }
      plVar23 = plStack_378;
      if (plVar32[3] != 0) {
        auStack_390[0] = 0x22e7d9e;
        (*(code *)PTR_DAT_0415a198)(plVar32[4]);
      }
      if (*plVar23 != 0) {
        auStack_390[0] = 0x22e7dae;
        (*(code *)PTR_DAT_0415a198)(plVar23[1]);
      }
      if (plVar23[3] != 0) {
        auStack_390[0] = 0x22e7dbf;
        (*(code *)PTR_DAT_0415a198)(plVar23[4]);
      }
      goto code_r0x01f5b860;
    }
  }
  if (*param_4 == '\0') {
    auStack_390[0] = 0x22e7cda;
    func_0x0210da60(&uStack_328,&uStack_379);
    if ((int)uStack_328 != 1) {
      lVar19 = ((ulong)(lStack_308 + lStack_320) >> 0x29 | (lStack_308 + lStack_320) * 0x800000) +
               lStack_320;
      lVar28 = *(long *)(param_1 + 0xd30);
      goto joined_r0x022e7d0f;
    }
    lStack_358 = CONCAT44(lStack_358._4_4_,uStack_328._4_4_);
    puVar26 = &UNK_0402b640;
    puVar20 = &UNK_0402b038;
    plVar32 = &lStack_358;
  }
  else {
    lVar19 = *(long *)(param_4 + 8);
    lVar28 = *(long *)(param_1 + 0xd30);
joined_r0x022e7d0f:
    if (lVar28 != -1) {
      if (*(long *)(param_1 + 0xff8) == 0) {
        auStack_390[0] = 0x22e7de7;
        func_0x01f4c5d0(param_1 + 0xd30,lVar19);
      }
      else {
        auStack_390[0] = 0x22e7d2c;
        lVar19 = func_0x01f48380(param_1 + 0xd30);
      }
    }
    plVar23 = (long *)(param_1 + 0xd30);
    auVar37._0_8_ = lVar19 + _DAT_00340240;
    auVar37._8_8_ = lVar19 + _UNK_00340248;
    auVar37._16_8_ = lVar19 + _UNK_00340250;
    auVar37._24_8_ = lVar19 + _UNK_00340258;
    auVar33 = vpsrlq_avx2(auVar37,0x1e);
    auVar33 = auVar33 ^ auVar37;
    auVar34._8_8_ = _DAT_003f3280;
    auVar34._0_8_ = _DAT_003f3280;
    auVar34._16_8_ = _DAT_003f3280;
    auVar34._24_8_ = _DAT_003f3280;
    auVar37 = vpmuludq_avx2(auVar33,auVar34);
    auVar38 = vpsrlq_avx2(auVar33,0x20);
    auVar41._8_8_ = _DAT_003f1350;
    auVar41._0_8_ = _DAT_003f1350;
    auVar41._16_8_ = _DAT_003f1350;
    auVar41._24_8_ = _DAT_003f1350;
    auVar8 = vpmuludq_avx2(auVar38,auVar41);
    auVar38._0_8_ = auVar37._0_8_ + auVar8._0_8_;
    auVar38._8_8_ = auVar37._8_8_ + auVar8._8_8_;
    auVar38._16_8_ = auVar37._16_8_ + auVar8._16_8_;
    auVar38._24_8_ = auVar37._24_8_ + auVar8._24_8_;
    auVar38 = vpsllq_avx2(auVar38,0x20);
    auVar37 = vpmuludq_avx2(auVar33,auVar41);
    auVar8._0_8_ = auVar37._0_8_ + auVar38._0_8_;
    auVar8._8_8_ = auVar37._8_8_ + auVar38._8_8_;
    auVar8._16_8_ = auVar37._16_8_ + auVar38._16_8_;
    auVar8._24_8_ = auVar37._24_8_ + auVar38._24_8_;
    auVar35 = vpsrlq_avx2(auVar8,0x1b);
    auVar35 = auVar35 ^ auVar8;
    auVar36._8_8_ = _DAT_003f2840;
    auVar36._0_8_ = _DAT_003f2840;
    auVar36._16_8_ = _DAT_003f2840;
    auVar36._24_8_ = _DAT_003f2840;
    auVar37 = vpmuludq_avx2(auVar35,auVar36);
    auVar38 = vpsrlq_avx2(auVar35,0x20);
    auVar42._8_8_ = _DAT_003f3148;
    auVar42._0_8_ = _DAT_003f3148;
    auVar42._16_8_ = _DAT_003f3148;
    auVar42._24_8_ = _DAT_003f3148;
    auVar38 = vpmuludq_avx2(auVar38,auVar42);
    auVar33._0_8_ = auVar37._0_8_ + auVar38._0_8_;
    auVar33._8_8_ = auVar37._8_8_ + auVar38._8_8_;
    auVar33._16_8_ = auVar37._16_8_ + auVar38._16_8_;
    auVar33._24_8_ = auVar37._24_8_ + auVar38._24_8_;
    auVar38 = vpsllq_avx2(auVar33,0x20);
    auVar37 = vpmuludq_avx2(auVar35,auVar42);
    auVar35._0_8_ = auVar37._0_8_ + auVar38._0_8_;
    auVar35._8_8_ = auVar37._8_8_ + auVar38._8_8_;
    auVar35._16_8_ = auVar37._16_8_ + auVar38._16_8_;
    auVar35._24_8_ = auVar37._24_8_ + auVar38._24_8_;
    auVar37 = vpsrlq_avx2(auVar35,0x1f);
    *(undefined1 (*) [32])(param_1 + 0x4afa0) = auVar37 ^ auVar35;
    auStack_390[0] = 0x22e7e88;
    auStack_340 = func_0x031a9670(0);
    lStack_358 = 0;
    uStack_350 = 0;
    plVar32 = &uStack_328;
    auStack_390[0] = 0x22e7eb9;
    func_0x031a95b0(plVar32,auStack_340,&lStack_358);
    if ((int)uStack_328 != 1) {
      *(long *)(param_1 + 0xa20) = lStack_320;
      if (*(long *)(param_1 + 0xd30) != -1) {
        if (*(long *)(param_1 + 0xff8) == 0) {
          auStack_390[0] = 0x22e7f01;
          func_0x01f4c6a0(plVar23);
        }
        else {
          auStack_390[0] = 0x22e7eef;
          uVar18 = func_0x01f48440(plVar23);
          *(undefined8 *)(param_1 + 0xa20) = uVar18;
        }
      }
      if ((char)plStack_378[6] == '\x01') {
        auVar43 = ZEXT816(0);
        if (*plVar23 == -1) {
          auStack_390[0] = 0x22e7f34;
          auVar43 = func_0x01dcb4f0(lStack_360,param_3,param_3,
                                    *(undefined1 *)((long)plStack_378 + 0x34));
        }
      }
      else {
        auVar43 = ZEXT816(0);
      }
      uStack_368 = auVar43._8_8_;
      *(undefined4 *)(param_1 + 0x4af34) = 0x2020102;
      auStack_390[0] = 0x22e7f62;
      auStack_340._0_8_ = auVar43._0_8_;
      uStack_330 = param_3;
      func_0x0212f360(param_1);
      if (((*(char *)(param_1 + 0x4b1a8) == '\x01') && (*(long *)(param_1 + 0xd30) == -1)) &&
         (*(long *)(param_1 + 0x4b568) == -1)) {
        *(undefined1 *)(param_1 + 0xb89) = 0;
        if (*(ulong *)(param_1 + 0x948) < 0x3f) {
          auStack_390[0] = 0x22e86b9;
          (*(code *)PTR_DAT_0415a238)(0x3e,*(ulong *)(param_1 + 0x948),&UNK_040185f0);
          goto LAB_022e86b9;
        }
        cVar16 = *(char *)(*(long *)(param_1 + 0x940) + 0x3e);
        *(bool *)(param_1 + 0xb8a) = cVar16 != '\0' && cVar16 != 'J';
        *(undefined2 *)(param_1 + 0xb8b) = 0x100;
        *(undefined8 *)(param_1 + 0xb38) = 0;
        *(undefined8 *)(param_1 + 0xb40) = 0;
        *(undefined8 *)(param_1 + 0xb48) = 0;
        *(undefined8 *)(param_1 + 0xb50) = 0;
        *(undefined8 *)(param_1 + 0xb58) = 0;
        *(undefined8 *)(param_1 + 0xb60) = 0;
        *(undefined8 *)(param_1 + 0xb68) = 0;
        *(undefined8 *)(param_1 + 0xb70) = 0;
        *(undefined8 *)(param_1 + 0xb68) = 0;
        *(undefined8 *)(param_1 + 0xb70) = 0;
        *(undefined8 *)(param_1 + 0xb78) = 0;
        *(undefined8 *)(param_1 + 0xb80) = 0;
      }
      auStack_390[0] = 0x22e7ff6;
      func_0x01e83300(param_1);
      sVar14 = _UNK_00339042;
      sVar13 = _DAT_00339040;
      lVar19 = 0xbd9c;
      auVar39._4_4_ = _DAT_0033a438;
      auVar39._0_4_ = _DAT_0033a438;
      auVar39._8_4_ = _DAT_0033a438;
      auVar39._12_4_ = _DAT_0033a438;
      auVar39._16_4_ = _DAT_0033a438;
      auVar39._20_4_ = _DAT_0033a438;
      auVar39._24_4_ = _DAT_0033a438;
      auVar39._28_4_ = _DAT_0033a438;
      auVar37 = _DAT_003407c0;
      do {
        auVar38 = vpsllw_avx2(auVar37,5);
        auVar38 = vpand_avx2(auVar38,auVar39);
        *(short *)(param_1 + -0x618 + lVar19) = auVar38._0_2_;
        *(short *)(param_1 + -0x5b0 + lVar19) = auVar38._2_2_;
        *(short *)(param_1 + -0x548 + lVar19) = auVar38._4_2_;
        *(short *)(param_1 + -0x4e0 + lVar19) = auVar38._6_2_;
        *(short *)(param_1 + -0x478 + lVar19) = auVar38._8_2_;
        *(short *)(param_1 + -0x410 + lVar19) = auVar38._10_2_;
        *(short *)(param_1 + -0x3a8 + lVar19) = auVar38._12_2_;
        *(short *)(param_1 + -0x340 + lVar19) = auVar38._14_2_;
        *(short *)(param_1 + -0x2d8 + lVar19) = auVar38._16_2_;
        *(short *)(param_1 + -0x270 + lVar19) = auVar38._18_2_;
        *(short *)(param_1 + -0x208 + lVar19) = auVar38._20_2_;
        *(short *)(param_1 + -0x1a0 + lVar19) = auVar38._22_2_;
        *(short *)(param_1 + -0x138 + lVar19) = auVar38._24_2_;
        *(short *)(param_1 + -0xd0 + lVar19) = auVar38._26_2_;
        *(short *)(param_1 + -0x68 + lVar19) = auVar38._28_2_;
        *(short *)(param_1 + lVar19) = auVar38._30_2_;
        auVar6._0_2_ = auVar37._0_2_ + sVar13;
        auVar6._2_2_ = auVar37._2_2_ + sVar14;
        auVar6._4_2_ = auVar37._4_2_ + sVar13;
        auVar6._6_2_ = auVar37._6_2_ + sVar14;
        auVar6._8_2_ = auVar37._8_2_ + sVar13;
        auVar6._10_2_ = auVar37._10_2_ + sVar14;
        auVar6._12_2_ = auVar37._12_2_ + sVar13;
        auVar6._14_2_ = auVar37._14_2_ + sVar14;
        auVar6._16_2_ = auVar37._16_2_ + sVar13;
        auVar6._18_2_ = auVar37._18_2_ + sVar14;
        auVar6._20_2_ = auVar37._20_2_ + sVar13;
        auVar6._22_2_ = auVar37._22_2_ + sVar14;
        auVar6._24_2_ = auVar37._24_2_ + sVar13;
        auVar6._26_2_ = auVar37._26_2_ + sVar14;
        auVar6._28_2_ = auVar37._28_2_ + sVar13;
        auVar6._30_2_ = auVar37._30_2_ + sVar14;
        lVar19 = lVar19 + 0x680;
        auVar37 = auVar6;
      } while (lVar19 != 0x18d9c);
      lVar19 = 0x8734;
      auVar40._4_4_ = _DAT_00338c10;
      auVar40._0_4_ = _DAT_00338c10;
      auVar40._8_4_ = _DAT_00338c10;
      auVar40._12_4_ = _DAT_00338c10;
      auVar40._16_4_ = _DAT_00338c10;
      auVar40._20_4_ = _DAT_00338c10;
      auVar40._24_4_ = _DAT_00338c10;
      auVar40._28_4_ = _DAT_00338c10;
      auVar37 = _DAT_003407c0;
      do {
        auVar38 = vpsllw_avx2(auVar37,4);
        auVar38 = vpand_avx2(auVar38,auVar40);
        *(short *)(param_1 + lVar19) = auVar38._0_2_;
        *(short *)(param_1 + 0x18 + lVar19) = auVar38._2_2_;
        *(short *)(param_1 + 0x30 + lVar19) = auVar38._4_2_;
        *(short *)(param_1 + 0x48 + lVar19) = auVar38._6_2_;
        *(short *)(param_1 + 0x60 + lVar19) = auVar38._8_2_;
        *(short *)(param_1 + 0x78 + lVar19) = auVar38._10_2_;
        *(short *)(param_1 + 0x90 + lVar19) = auVar38._12_2_;
        *(short *)(param_1 + 0xa8 + lVar19) = auVar38._14_2_;
        *(short *)(param_1 + 0xc0 + lVar19) = auVar38._16_2_;
        *(short *)(param_1 + 0xd8 + lVar19) = auVar38._18_2_;
        *(short *)(param_1 + 0xf0 + lVar19) = auVar38._20_2_;
        *(short *)(param_1 + 0x108 + lVar19) = auVar38._22_2_;
        *(short *)(param_1 + 0x120 + lVar19) = auVar38._24_2_;
        *(short *)(param_1 + 0x138 + lVar19) = auVar38._26_2_;
        *(short *)(param_1 + 0x150 + lVar19) = auVar38._28_2_;
        *(short *)(param_1 + 0x168 + lVar19) = auVar38._30_2_;
        auVar7._0_2_ = auVar37._0_2_ + sVar13;
        auVar7._2_2_ = auVar37._2_2_ + sVar14;
        auVar7._4_2_ = auVar37._4_2_ + sVar13;
        auVar7._6_2_ = auVar37._6_2_ + sVar14;
        auVar7._8_2_ = auVar37._8_2_ + sVar13;
        auVar7._10_2_ = auVar37._10_2_ + sVar14;
        auVar7._12_2_ = auVar37._12_2_ + sVar13;
        auVar7._14_2_ = auVar37._14_2_ + sVar14;
        auVar7._16_2_ = auVar37._16_2_ + sVar13;
        auVar7._18_2_ = auVar37._18_2_ + sVar14;
        auVar7._20_2_ = auVar37._20_2_ + sVar13;
        auVar7._22_2_ = auVar37._22_2_ + sVar14;
        auVar7._24_2_ = auVar37._24_2_ + sVar13;
        auVar7._26_2_ = auVar37._26_2_ + sVar14;
        auVar7._28_2_ = auVar37._28_2_ + sVar13;
        auVar7._30_2_ = auVar37._30_2_ + sVar14;
        lVar19 = lVar19 + 0x180;
        auVar37 = auVar7;
      } while (lVar19 != 0xb734);
      *(undefined4 *)(param_1 + 0x3030) = 1;
      *(undefined2 *)(param_1 + 0x3060) = 0xffff;
      lVar19 = 0;
      while( true ) {
        auVar1._8_8_ = 0;
        auVar1._0_8_ = lVar19 + 0x201;
        *(short *)(param_1 + 0x3062 + lVar19 * 2) =
             (short)((uint)(SUB164((ZEXT816(0) << 0x40 | ZEXT816(0x400000000)) / auVar1,0) + 1) >> 8
                    );
        auVar2._8_8_ = 0;
        auVar2._0_8_ = lVar19 + 0x202;
        *(short *)(param_1 + 0x3064 + lVar19 * 2) =
             (short)((uint)(SUB164((ZEXT816(0) << 0x40 | ZEXT816(0x400000000)) / auVar2,0) + 1) >> 8
                    );
        auVar3._8_8_ = 0;
        auVar3._0_8_ = lVar19 + 0x203;
        *(short *)(param_1 + 0x3066 + lVar19 * 2) =
             (short)((uint)(SUB164((ZEXT816(0) << 0x40 | ZEXT816(0x400000000)) / auVar3,0) + 1) >> 8
                    );
        if (lVar19 == 0x1fc) break;
        auVar4._8_8_ = 0;
        auVar4._0_8_ = lVar19 + 0x204;
        *(short *)(param_1 + 0x3068 + lVar19 * 2) =
             (short)((uint)(SUB164((ZEXT816(0) << 0x40 | ZEXT816(0x400000000)) / auVar4,0) + 1) >> 8
                    );
        lVar19 = lVar19 + 4;
      }
      puVar20 = &UNK_04000200;
      lVar19 = 0x200;
      uVar24 = 0;
      do {
        uVar25 = 0x1ffff;
        puVar26 = puVar20;
        do {
          uVar27 = (uVar25 + 2) * (long)puVar26;
          uVar25 = uVar25 + 1;
          puVar26 = puVar26 + lVar19;
        } while (uVar27 < 0x100000000000);
        *(short *)(param_1 + 0x3460 + uVar24 * 2) = (short)(uVar25 >> 1);
        uVar25 = uVar24 >> 1 | 0x100;
        lVar28 = uVar25 * 0x20001;
        uVar27 = 0x1ffff;
        do {
          uVar29 = (uVar27 + 2) * lVar28;
          uVar27 = uVar27 + 1;
          lVar28 = lVar28 + uVar25;
        } while (uVar29 < 0x100000000000);
        *(short *)(param_1 + 0x3462 + uVar24 * 2) = (short)(uVar27 >> 1);
        uVar11 = _UNK_00331d08;
        uVar18 = _DAT_00331d00;
        uVar24 = uVar24 + 2;
        puVar20 = puVar20 + 0x40002;
        lVar19 = lVar19 + 2;
      } while (uVar24 != 0x200);
      *(undefined8 *)(param_1 + 0x4060) = _DAT_00331d00;
      *(undefined8 *)(param_1 + 0x4068) = uVar11;
      *(undefined8 *)(param_1 + 0x4070) = uVar18;
      *(undefined8 *)(param_1 + 0x4078) = uVar11;
      uVar18 = _UNK_0032c688;
      *(undefined8 *)(param_1 + 0x4080) = _DAT_0032c680;
      *(undefined8 *)(param_1 + 0x4088) = uVar18;
      uVar18 = _UNK_003260f8;
      *(undefined8 *)(param_1 + 0x4090) = _DAT_003260f0;
      *(undefined8 *)(param_1 + 0x4098) = uVar18;
      uVar18 = _UNK_003293c8;
      *(undefined8 *)(param_1 + 0x40a0) = _DAT_003293c0;
      *(undefined8 *)(param_1 + 0x40a8) = uVar18;
      uVar18 = _UNK_0032f6b8;
      *(undefined8 *)(param_1 + 0x40b0) = _DAT_0032f6b0;
      *(undefined8 *)(param_1 + 0x40b8) = uVar18;
      uVar18 = _UNK_0032d7d8;
      *(undefined8 *)(param_1 + 0x40c0) = _DAT_0032d7d0;
      *(undefined8 *)(param_1 + 0x40c8) = uVar18;
      uVar18 = _UNK_0032d158;
      *(undefined8 *)(param_1 + 0x40d0) = _DAT_0032d150;
      *(undefined8 *)(param_1 + 0x40d8) = uVar18;
      uVar12 = _DAT_00335780;
      *(undefined4 *)(param_1 + 0x40e0) = _DAT_00335780;
      *(undefined4 *)(param_1 + 0x40e4) = uVar12;
      *(undefined4 *)(param_1 + 0x40e8) = uVar12;
      *(undefined4 *)(param_1 + 0x40ec) = uVar12;
      uVar12 = _DAT_00337bf0;
      *(undefined4 *)(param_1 + 0x40f0) = _DAT_00337bf0;
      *(undefined4 *)(param_1 + 0x40f4) = uVar12;
      *(undefined4 *)(param_1 + 0x40f8) = uVar12;
      *(undefined4 *)(param_1 + 0x40fc) = uVar12;
      uVar12 = _DAT_00336c70;
      *(undefined4 *)(param_1 + 0x4100) = _DAT_00336c70;
      *(undefined4 *)(param_1 + 0x4104) = uVar12;
      *(undefined4 *)(param_1 + 0x4108) = uVar12;
      *(undefined4 *)(param_1 + 0x410c) = uVar12;
      uVar12 = _DAT_00336828;
      *(undefined4 *)(param_1 + 0x4110) = _DAT_00336828;
      *(undefined4 *)(param_1 + 0x4114) = uVar12;
      *(undefined4 *)(param_1 + 0x4118) = uVar12;
      *(undefined4 *)(param_1 + 0x411c) = uVar12;
      uVar12 = _DAT_00337048;
      *(undefined4 *)(param_1 + 0x4120) = _DAT_00337048;
      *(undefined4 *)(param_1 + 0x4124) = uVar12;
      *(undefined4 *)(param_1 + 0x4128) = uVar12;
      *(undefined4 *)(param_1 + 0x412c) = uVar12;
      uVar12 = _DAT_00333308;
      *(undefined4 *)(param_1 + 0x4130) = _DAT_00333308;
      *(undefined4 *)(param_1 + 0x4134) = uVar12;
      *(undefined4 *)(param_1 + 0x4138) = uVar12;
      *(undefined4 *)(param_1 + 0x413c) = uVar12;
      uVar12 = _DAT_00338068;
      *(undefined4 *)(param_1 + 0x4140) = _DAT_00338068;
      *(undefined4 *)(param_1 + 0x4144) = uVar12;
      *(undefined4 *)(param_1 + 0x4148) = uVar12;
      *(undefined4 *)(param_1 + 0x414c) = uVar12;
      uVar12 = _DAT_00336020;
      *(undefined4 *)(param_1 + 0x4150) = _DAT_00336020;
      *(undefined4 *)(param_1 + 0x4154) = uVar12;
      *(undefined4 *)(param_1 + 0x4158) = uVar12;
      *(undefined4 *)(param_1 + 0x415c) = uVar12;
      auStack_390[0] = 0x22e8455;
      func_0x02061590(param_1);
      *(byte *)(param_1 + 0x4b59c) = *(byte *)(param_1 + 0x4b59c) | 0xa8;
      *(undefined4 *)(param_1 + 0x4b5a8) = 0xffffff;
      auStack_390[0] = 0x22e8472;
      func_0x01ebd5c0(param_1);
      puVar20 = &UNK_02e6d354;
      if (*(char *)(param_1 + 0xa2e) != '\0') {
        puVar20 = &UNK_02f5b2d2;
      }
      *(undefined **)(param_1 + 0x4af78) = puVar20;
      *(undefined4 *)(param_1 + 0x4af4c) = 0x3ff;
      *(undefined4 *)(param_1 + 0x4af5c) = 0x7ff;
      auStack_390[0] = 0x22e84b9;
      FUN_01f53930(param_1,*(undefined8 *)(param_1 + 0x4a920));
      unaff_RBP = param_1 + 0x4afc0;
      auStack_390[0] = 0x22e84d9;
      func_0x01e7f2a0(unaff_RBP,*(undefined8 *)(param_1 + 0x940),*(undefined8 *)(param_1 + 0x948));
      auStack_390[0] = 0x22e84f2;
      func_0x01e7c220(unaff_RBP,param_1 + 0xd30,*(undefined1 *)(param_1 + 0xa2f));
      auStack_390[0] = 0x22e84fa;
      func_0x01e7d960(param_1);
      unaff_R13 = CONCAT71((int7)(param_3 >> 8),1);
      auStack_390[0] = 0x22e8503;
      cVar16 = (*(code *)PTR_DAT_0415dde0)();
      if (cVar16 == '\0') {
        auStack_390[0] = 0x22e851e;
        func_0x01e7dbe0(&lStack_358,lStack_360,uStack_330);
        uVar18 = CONCAT44(uStack_34c,uStack_350);
        uStack_328 = *(long *)(param_4 + 0x18);
        lStack_320 = *(long *)(param_4 + 0x20);
        uStack_318 = *(undefined8 *)(param_4 + 0x28);
        uStack_310 = *(undefined8 *)(param_4 + 0x30);
        auStack_390[0] = 0x22e8546;
        func_0x01e70f20(param_1,uVar18,uStack_348,&uStack_328);
        if (lStack_358 != 0) {
          auStack_390[0] = 0x22e8557;
          (*(code *)PTR_DAT_0415a198)(uVar18);
        }
        unaff_R13 = 0;
      }
      auStack_390[0] = 0x22e8562;
      FUN_01ebd210(param_1);
      auStack_390[0] = 0x22e856f;
      func_0x01dcaf80(auVar43._0_8_,uStack_368);
      auStack_390[0] = 0x22e8577;
      func_0x01e7d670(param_1);
      if (*(long *)(param_1 + 0xd30) != -1) {
        auStack_390[0] = 0x22e8592;
        func_0x01f4c3b0(param_1 + 0xd30);
      }
      auStack_390[0] = 0x22e859a;
      func_0x01e7c130(unaff_RBP);
      if (*(long *)(param_1 + 0x4b260) != 0) {
        auStack_390[0] = 0x22e85ad;
        (*(code *)PTR_DAT_0415d5b0)();
        *(undefined8 *)(param_1 + 0x4b260) = 0;
      }
      auStack_390[0] = 0x22e85bf;
      (*(code *)PTR_DAT_041601a0)();
      auStack_390[0] = 0x22e85cd;
      (*(code *)PTR_DAT_041601a8)(*(undefined8 *)(param_1 + 0x4b480));
      unaff_R15 = plStack_370;
      if (lVar17 != -1) {
        if (lVar17 != 0) {
          auStack_390[0] = 0x22e85e7;
          (*(code *)PTR_DAT_0415a198)(plStack_370[1]);
        }
        if (unaff_R15[3] != 0) {
          auStack_390[0] = 0x22e85f8;
          (*(code *)PTR_DAT_0415a198)(unaff_R15[4]);
        }
      }
      unaff_R14 = plStack_378;
      if (*plStack_378 != 0) {
        auStack_390[0] = 0x22e860d;
        (*(code *)PTR_DAT_0415a198)(plStack_378[1]);
      }
      if (unaff_R14[3] != 0) {
        auStack_390[0] = 0x22e861e;
        (*(code *)PTR_DAT_0415a198)(unaff_R14[4]);
      }
      if ((char)unaff_R13 == '\0') {
        return;
      }
      unaff_RBX = param_4 + 0x18;
      register0x00000020 = (BADSPACEBASE *)auStack_390;
      auStack_390[0] = 0x22e862f;
      unaff_R12 = param_1;
code_r0x01f5b860:
      puVar20 = PTR_DAT_0415a198;
      *(long *)((long)register0x00000020 + -8) = unaff_RBP;
      *(long **)((long)register0x00000020 + -0x10) = unaff_R15;
      *(long **)((long)register0x00000020 + -0x18) = unaff_R14;
      *(undefined8 *)((long)register0x00000020 + -0x20) = unaff_R13;
      *(long *)((long)register0x00000020 + -0x28) = unaff_R12;
      *(char **)((long)register0x00000020 + -0x30) = unaff_RBX;
      if (*(long *)(param_4 + 0x20) != 0) {
        *(long *)((long)register0x00000020 + -0x38) = *(long *)(param_4 + 0x20);
        *(char **)((long)register0x00000020 + -0x40) = param_4 + 0x18;
        lVar17 = *(long *)(param_4 + 0x30);
        if (lVar17 != 0) {
          pauVar30 = (undefined1 (*) [16])**(undefined8 **)((long)register0x00000020 + -0x40);
          auVar43 = *pauVar30;
          pauVar31 = pauVar30 + 1;
          uVar22 = ~(uint)(ushort)((ushort)(SUB161(auVar43 >> 7,0) & 1) |
                                   (ushort)(SUB161(auVar43 >> 0xf,0) & 1) << 1 |
                                   (ushort)(SUB161(auVar43 >> 0x17,0) & 1) << 2 |
                                   (ushort)(SUB161(auVar43 >> 0x1f,0) & 1) << 3 |
                                   (ushort)(SUB161(auVar43 >> 0x27,0) & 1) << 4 |
                                   (ushort)(SUB161(auVar43 >> 0x2f,0) & 1) << 5 |
                                   (ushort)(SUB161(auVar43 >> 0x37,0) & 1) << 6 |
                                   (ushort)(SUB161(auVar43 >> 0x3f,0) & 1) << 7 |
                                   (ushort)(SUB161(auVar43 >> 0x47,0) & 1) << 8 |
                                   (ushort)(SUB161(auVar43 >> 0x4f,0) & 1) << 9 |
                                   (ushort)(SUB161(auVar43 >> 0x57,0) & 1) << 10 |
                                   (ushort)(SUB161(auVar43 >> 0x5f,0) & 1) << 0xb |
                                   (ushort)(SUB161(auVar43 >> 0x67,0) & 1) << 0xc |
                                   (ushort)(SUB161(auVar43 >> 0x6f,0) & 1) << 0xd |
                                   (ushort)(SUB161(auVar43 >> 0x77,0) & 1) << 0xe |
                                  (ushort)(byte)(auVar43[0xf] >> 7) << 0xf);
          do {
            uVar21 = (ushort)uVar22;
            while (uVar21 == 0) {
              auVar43 = *pauVar31;
              pauVar30 = pauVar30 + -0x30;
              pauVar31 = pauVar31 + 1;
              uVar21 = ((ushort)(SUB161(auVar43 >> 7,0) & 1) |
                        (ushort)(SUB161(auVar43 >> 0xf,0) & 1) << 1 |
                        (ushort)(SUB161(auVar43 >> 0x17,0) & 1) << 2 |
                        (ushort)(SUB161(auVar43 >> 0x1f,0) & 1) << 3 |
                        (ushort)(SUB161(auVar43 >> 0x27,0) & 1) << 4 |
                        (ushort)(SUB161(auVar43 >> 0x2f,0) & 1) << 5 |
                        (ushort)(SUB161(auVar43 >> 0x37,0) & 1) << 6 |
                        (ushort)(SUB161(auVar43 >> 0x3f,0) & 1) << 7 |
                        (ushort)(SUB161(auVar43 >> 0x47,0) & 1) << 8 |
                        (ushort)(SUB161(auVar43 >> 0x4f,0) & 1) << 9 |
                        (ushort)(SUB161(auVar43 >> 0x57,0) & 1) << 10 |
                        (ushort)(SUB161(auVar43 >> 0x5f,0) & 1) << 0xb |
                        (ushort)(SUB161(auVar43 >> 0x67,0) & 1) << 0xc |
                        (ushort)(SUB161(auVar43 >> 0x6f,0) & 1) << 0xd |
                        (ushort)(SUB161(auVar43 >> 0x77,0) & 1) << 0xe |
                       (ushort)(byte)(auVar43[0xf] >> 7) << 0xf) ^ 0xffff;
              uVar22 = (uint)uVar21;
            }
            uVar9 = 0;
            for (uVar10 = uVar22; (uVar10 & 1) == 0; uVar10 = uVar10 >> 1 | 0x80000000) {
              uVar9 = uVar9 + 1;
            }
            uVar24 = (ulong)uVar9;
            if (*(long *)pauVar30[uVar24 * -3 + -3] != 0) {
              uVar18 = *(undefined8 *)(pauVar30[uVar24 * -3 + -3] + 8);
              *(undefined **)((long)register0x00000020 + -0x50) = &UNK_01f5b90e;
              (*(code *)puVar20)(uVar18);
            }
            if ((*(long *)(pauVar30[uVar24 * -3 + -2] + 8) != -1) &&
               (*(long *)(pauVar30[uVar24 * -3 + -2] + 8) != 0)) {
              uVar18 = *(undefined8 *)pauVar30[uVar24 * -3 + -1];
              *(undefined **)((long)register0x00000020 + -0x50) = &UNK_01f5b923;
              (*(code *)puVar20)(uVar18);
            }
            uVar22 = uVar22 - 1 & uVar22;
            lVar17 = lVar17 + -1;
          } while (lVar17 != 0);
        }
        if (*(long *)((long)register0x00000020 + -0x38) * 0x31 != -0x41) {
          (*(code *)PTR_DAT_0415a198)
                    (**(long **)((long)register0x00000020 + -0x40) +
                     *(long *)((long)register0x00000020 + -0x38) * -0x30 + -0x30);
          return;
        }
      }
      return;
    }
    uStack_328 = lStack_320;
    lStack_320 = CONCAT44(lStack_320._4_4_,(undefined4)uStack_318);
    puVar26 = &UNK_0402b520;
    puVar20 = &UNK_0402b018;
  }
  auStack_390[0] = 0x22e868e;
  (*(code *)PTR_DAT_0415a318)(&UNK_00cbe206,0x2b,plVar32,puVar20,puVar26);
LAB_022e86b9:
                    /* WARNING: Does not return */
  pcVar5 = (code *)invalidInstructionException();
  (*pcVar5)();
}

