
void FUN_02097b10(ulong *param_1,ulong param_2,ulong param_3,long param_4,ulong param_5)

{
  uint uVar1;
  uint uVar2;
  uint uVar3;
  code *pcVar4;
  char cVar5;
  byte bVar6;
  uint uVar7;
  ulong uVar8;
  ulong uVar9;
  ulong uVar10;
  long lVar11;
  long lVar12;
  ulong extraout_RDX;
  undefined1 *puVar13;
  ulong unaff_R12;
  undefined1 auVar14 [16];
  undefined1 auVar15 [12];
  undefined1 auStack_70 [12];
  ulong *puStack_60;
  ulong *puStack_58;
  undefined1 *puStack_50;
  undefined *puStack_48;
  ulong uStack_40;
  undefined4 uStack_38;
  
  if (param_3 == 0) goto LAB_02097bf8;
  uVar8 = (*(code *)PTR_DAT_0415a1f8)(param_3,1);
  unaff_R12 = param_2;
  if (uVar8 != 0) {
    (*(code *)PTR_memcpy_0415a260)(uVar8,param_2,param_3);
    uVar10 = *param_1;
joined_r0x02097b63:
    if (uVar10 != 0) {
      (*(code *)PTR_DAT_0415a198)(param_1[1]);
    }
    *param_1 = param_3;
    param_1[1] = uVar8;
    param_1[2] = param_3;
    auVar15 = func_0x031a9670(0);
    uStack_40 = 0;
    uStack_38 = 0;
    auStack_70 = auVar15;
    func_0x031a95b0(&puStack_60,auStack_70,&uStack_40);
    if ((char)puStack_60 != '\0') {
      puStack_60 = puStack_58;
      puStack_58 = (ulong *)CONCAT44(puStack_58._4_4_,puStack_50._0_4_);
      (*(code *)PTR_DAT_0415a318)(&UNK_00c7b487,0x2b,&puStack_60,&UNK_040182f8,&UNK_04018650);
LAB_0209811a:
      uVar8 = unaff_R12;
      (*(code *)PTR_DAT_0415a1e0)(0,unaff_R12,param_5,&UNK_04018668);
      goto LAB_0209812f;
    }
    param_1[7] = (ulong)puStack_58;
    uVar7 = (uint)param_5 & 0x1fff;
    if (uVar7 != 0x2c) {
      if (uVar7 != 0x30) {
        if (param_5 == 0) {
          uVar9 = 1;
          uVar10 = param_1[3];
        }
        else {
          uVar9 = (*(code *)PTR_DAT_0415a1f8)(param_5,1);
          if (uVar9 == 0) goto LAB_0209822e;
          (*(code *)PTR_memcpy_0415a260)(uVar9,param_4,param_5);
          uVar10 = param_1[3];
        }
        if (uVar10 != 0) {
          (*(code *)PTR_DAT_0415a198)(param_1[4]);
        }
        param_1[3] = param_5;
        param_1[4] = uVar9;
        param_1[5] = param_5;
        if (param_3 < 0x14a) {
          return;
        }
        bVar6 = *(char *)(uVar8 + 0x149) - 1;
        if (4 < bVar6) {
          return;
        }
        auStack_70._0_8_ = ZEXT48(*(uint *)(&UNK_00c7fa28 + (ulong)bVar6 * 4));
        if (param_5 == auStack_70._0_8_) {
          return;
        }
        puStack_60 = &uStack_40;
        puStack_58 = (ulong *)PTR_DAT_0415a7c0;
        puStack_50 = auStack_70;
        puStack_48 = PTR_DAT_0415a7c0;
        uStack_40 = param_5;
        (*(code *)PTR_DAT_0415deb8)(&UNK_003a8845,&puStack_60);
        uVar8 = auStack_70._0_8_ - param_5;
        if (param_5 <= (ulong)auStack_70._0_8_ && uVar8 != 0) {
          func_0x02004500(param_1 + 3,param_5,uVar8,1,1);
          uVar10 = param_1[4];
          uVar9 = param_1[5];
          puVar13 = (undefined1 *)(uVar10 + uVar9);
          if (1 < uVar8) {
            (*(code *)PTR_memset_0415a700)(puVar13,0,uVar8 - 1);
            uVar9 = (uVar9 + uVar8) - 1;
            puVar13 = (undefined1 *)(uVar10 + uVar9);
          }
          *puVar13 = 0;
          auStack_70._0_8_ = uVar9 + 1;
        }
        param_1[5] = auStack_70._0_8_;
        return;
      }
      unaff_R12 = param_5 - 0x30;
      if (0x2f < param_5) goto LAB_02097c19;
      (*(code *)PTR_DAT_0415a1e0)(0,unaff_R12,param_5,&UNK_04018788);
LAB_02097bf8:
      uVar8 = 1;
      uVar10 = *param_1;
      goto joined_r0x02097b63;
    }
    unaff_R12 = param_5 - 0x2c;
    if (param_5 < 0x2c) goto LAB_0209811a;
LAB_02097c19:
    if (unaff_R12 == 0) {
      uVar9 = 1;
      uVar10 = param_1[3];
    }
    else {
      uVar9 = (*(code *)PTR_DAT_0415a1f8)(unaff_R12,1);
      if (uVar9 == 0) goto LAB_02098220;
      (*(code *)PTR_memcpy_0415a260)(uVar9,param_4,unaff_R12);
      uVar10 = param_1[3];
    }
    if (uVar10 != 0) {
      (*(code *)PTR_DAT_0415a198)(param_1[4]);
    }
    param_1[3] = unaff_R12;
    param_1[4] = uVar9;
    param_1[5] = unaff_R12;
    if ((0x149 < param_3) && (bVar6 = *(char *)(uVar8 + 0x149) - 1, bVar6 < 5)) {
      auStack_70._0_8_ = CONCAT44(0,*(uint *)(&UNK_00c7fa28 + (ulong)bVar6 * 4));
      if (unaff_R12 != auStack_70._0_8_) {
        puStack_60 = &uStack_40;
        puStack_58 = (ulong *)PTR_DAT_0415a7c0;
        puStack_50 = auStack_70;
        puStack_48 = PTR_DAT_0415a7c0;
        uStack_40 = unaff_R12;
        (*(code *)PTR_DAT_0415deb8)(&UNK_003a8845,&puStack_60);
        param_3 = auStack_70._0_8_ - unaff_R12;
        uVar8 = auStack_70._0_8_;
        if (unaff_R12 <= (ulong)auStack_70._0_8_ && param_3 != 0) {
          func_0x02004500(param_1 + 3,unaff_R12,param_3,1,1);
          uVar10 = param_1[4];
          uVar8 = param_1[5];
          puVar13 = (undefined1 *)(uVar10 + uVar8);
          if (1 < param_3) {
            (*(code *)PTR_memset_0415a700)(puVar13,0,param_3 - 1);
            uVar8 = (uVar8 + param_3) - 1;
            puVar13 = (undefined1 *)(uVar10 + uVar8);
          }
          *puVar13 = 0;
          uVar8 = uVar8 + 1;
        }
        param_1[5] = uVar8;
      }
    }
    uVar8 = unaff_R12 + 4;
    if (param_5 < uVar8) {
LAB_0209812f:
      uVar10 = (*(code *)PTR_DAT_0415a1e0)(unaff_R12);
LAB_02098142:
      auVar14 = (*(code *)PTR_DAT_0415a1e0)(uVar8,uVar10,param_5,&UNK_04018758);
LAB_02098158:
      uVar10 = auVar14._8_8_;
      (*(code *)PTR_DAT_0415a1e0)(auVar14._0_8_,uVar10,param_5,&UNK_04018740);
      uVar8 = extraout_RDX;
LAB_0209816e:
      uVar8 = (*(code *)PTR_DAT_0415a1e0)(uVar8);
LAB_02098181:
      uVar9 = uVar8;
      uVar8 = (*(code *)PTR_DAT_0415a1e0)(uVar10,uVar8,param_5,&UNK_04018710);
LAB_02098197:
      uVar8 = (*(code *)PTR_DAT_0415a1e0)(uVar8);
LAB_020981aa:
      uVar10 = uVar8;
      uVar8 = (*(code *)PTR_DAT_0415a1e0)(uVar9,uVar8,param_5,&UNK_040186e0);
LAB_020981c0:
      uVar8 = (*(code *)PTR_DAT_0415a1e0)(uVar8);
LAB_020981d3:
      uVar9 = uVar8;
      uVar8 = (*(code *)PTR_DAT_0415a1e0)(uVar10,uVar8,param_5,&UNK_040186b0);
LAB_020981e9:
      (*(code *)PTR_DAT_0415a1e0)(uVar8);
    }
    else {
      uVar7 = *(uint *)(param_4 + unaff_R12);
      *(char *)((long)param_1 + 0x49) = (char)uVar7;
      uVar10 = unaff_R12 + 8;
      if (param_5 < uVar10) goto LAB_02098142;
      uVar1 = *(uint *)(param_4 + 4 + unaff_R12);
      *(char *)((long)param_1 + 0x4a) = (char)uVar1;
      uVar8 = unaff_R12 + 0xc;
      auVar14._8_8_ = uVar8;
      auVar14._0_8_ = uVar10;
      if (param_5 < uVar8) goto LAB_02098158;
      uVar2 = *(uint *)(param_4 + 8 + unaff_R12);
      *(char *)((long)param_1 + 0x4b) = (char)uVar2;
      uVar10 = unaff_R12 + 0x10;
      if (param_5 < uVar10) goto LAB_0209816e;
      uVar3 = *(uint *)(param_4 + 0xc + unaff_R12);
      *(char *)((long)param_1 + 0x4c) = (char)uVar3;
      uVar8 = unaff_R12 + 0x14;
      if (param_5 < uVar8) goto LAB_02098181;
      bVar6 = *(byte *)(param_4 + 0x10 + unaff_R12);
      *(byte *)((long)param_1 + 0x4d) = bVar6;
      uVar9 = unaff_R12 + 0x18;
      if (param_5 < uVar9) goto LAB_02098197;
      *(undefined1 *)((long)param_1 + 0x4e) = *(undefined1 *)(param_4 + 0x14 + unaff_R12);
      uVar8 = unaff_R12 + 0x1c;
      if (param_5 < uVar8) goto LAB_020981aa;
      *(undefined1 *)((long)param_1 + 0x4f) = *(undefined1 *)(param_4 + 0x18 + unaff_R12);
      uVar10 = unaff_R12 + 0x20;
      if (param_5 < uVar10) goto LAB_020981c0;
      *(undefined1 *)(param_1 + 10) = *(undefined1 *)(param_4 + 0x1c + unaff_R12);
      uVar8 = unaff_R12 + 0x24;
      if (param_5 < uVar8) goto LAB_020981d3;
      *(undefined1 *)((long)param_1 + 0x51) = *(undefined1 *)(param_4 + 0x20 + unaff_R12);
      uVar9 = unaff_R12 + 0x28;
      if (param_5 < uVar9) goto LAB_020981e9;
      *(undefined1 *)((long)param_1 + 0x52) = *(undefined1 *)(param_4 + 0x24 + unaff_R12);
      if (param_5 - unaff_R12 == 0x30) {
        uVar8 = *(ulong *)(param_4 + uVar9);
        if ((long)uVar8 < 1) {
          return;
        }
LAB_02097eea:
        if ((0 < (long)(param_1[7] - uVar8)) && ((bVar6 & 0x40) == 0)) {
          lVar11 = (param_1[7] - uVar8) +
                   (ulong)((uVar2 & 0xff) * 0xe10 + (uVar1 & 0xff) * 0x3c + (uVar7 & 0xff));
          cVar5 = (char)(lVar11 / 0x3c);
          *(char *)((long)param_1 + 0x49) = (char)lVar11 + cVar5 * -0x3c;
          auVar14 = SEXT816(lVar11 / 0x3c) * ZEXT816(0x8888888888888889);
          *(char *)((long)param_1 + 0x4a) =
               cVar5 + ((char)(auVar14._8_4_ >> 5) - (auVar14[0xf] >> 7)) * -0x3c;
          lVar12 = lVar11 / 0xe10;
          *(char *)((long)param_1 + 0x4b) =
               (char)lVar12 +
               ((char)((uint)((int)(lVar12 / 6) + (int)(lVar12 >> 0x3f)) >> 2) -
               (char)(lVar12 >> 0x3f)) * -0x18;
          lVar12 = ((ulong)(bVar6 & 1) << 8 | (ulong)(uVar3 & 0xff)) + lVar11 / 0x15180;
          *(char *)((long)param_1 + 0x4c) = (char)lVar12;
          bVar6 = (byte)((ulong)lVar12 >> 8) & 1 | bVar6 & 0xbe;
          *(byte *)((long)param_1 + 0x4d) = bVar6;
          if (0x1ff < lVar12) {
            *(byte *)((long)param_1 + 0x4d) = bVar6 | 0x80;
          }
        }
        return;
      }
      unaff_R12 = unaff_R12 + 0x2c;
      if (unaff_R12 <= param_5) {
        uVar8 = (ulong)*(uint *)(param_4 + uVar9);
        if (uVar8 == 0) {
          return;
        }
        goto LAB_02097eea;
      }
    }
    (*(code *)PTR_DAT_0415a1e0)(uVar9,unaff_R12,param_5,&UNK_04018680);
  }
  (*(code *)PTR_DAT_0415a1e8)(1,param_3);
LAB_02098220:
  (*(code *)PTR_DAT_0415a1e8)(1,unaff_R12);
LAB_0209822e:
  (*(code *)PTR_DAT_0415a1e8)(1,param_5);
  pcVar4 = (code *)swi(3);
  (*pcVar4)();
  return;
}

