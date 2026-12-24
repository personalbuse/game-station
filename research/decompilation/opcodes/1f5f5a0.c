
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_0205f5a0(long param_1,uint param_2)

{
  undefined8 *puVar1;
  undefined1 uVar2;
  undefined1 uVar3;
  undefined1 uVar4;
  undefined1 uVar5;
  undefined1 uVar6;
  undefined1 uVar7;
  uint uVar8;
  undefined1 auVar9 [16];
  undefined1 auVar10 [32];
  undefined1 auVar11 [32];
  uint uVar12;
  uint uVar13;
  uint uVar14;
  ulong uVar15;
  ulong uVar16;
  byte bVar17;
  undefined1 auVar18 [32];
  undefined8 uStack_48;
  undefined8 uStack_40;
  ulong uStack_38;
  
  uVar8 = *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0x13 & 0x7c));
  uVar12 = (char)((byte)param_2 * '\x02' & 0x80 | (byte)param_2 & 0x7f) * 0x10 + uVar8;
  bVar17 = (byte)(param_2 >> 7) & 0xe;
  uVar16 = (ulong)(param_2 >> 0xc & 0x180);
  puVar1 = (undefined8 *)(param_1 + 0x3860 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  uVar2 = *(undefined1 *)((long)&uStack_48 + ((ulong)(-bVar17 & 0xe) ^ 0xe));
  puVar1 = (undefined8 *)(param_1 + 0x3870 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  uVar14 = param_2 >> 7 & 0xe;
  uStack_38 = (ulong)uVar14;
  uVar15 = (ulong)(2 - bVar17 & 0xe);
  uVar3 = *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xf));
  uVar4 = *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xe));
  puVar1 = (undefined8 *)(param_1 + 0x3880 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  uVar13 = uVar12 & 0xfffffff8;
  uVar15 = (ulong)(4 - bVar17 & 0xe);
  uVar5 = *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xf));
  uVar6 = *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xe));
  uVar14 = (uVar8 & 7) - uVar14;
  auVar11._0_4_ = uVar14 + _DAT_0033d080;
  auVar11._4_4_ = uVar14 + _UNK_0033d084;
  auVar11._8_4_ = uVar14 + _UNK_0033d088;
  auVar11._12_4_ = uVar14 + _UNK_0033d08c;
  auVar11._16_4_ = uVar14 + _UNK_0033d090;
  auVar11._20_4_ = uVar14 + _UNK_0033d094;
  auVar11._24_4_ = uVar14 + _UNK_0033d098;
  auVar11._28_4_ = uVar14 + _UNK_0033d09c;
  auVar18._4_4_ = _DAT_00333ec8;
  auVar18._0_4_ = _DAT_00333ec8;
  auVar18._8_4_ = _DAT_00333ec8;
  auVar18._12_4_ = _DAT_00333ec8;
  auVar18._16_4_ = _DAT_00333ec8;
  auVar18._20_4_ = _DAT_00333ec8;
  auVar18._24_4_ = _DAT_00333ec8;
  auVar18._28_4_ = _DAT_00333ec8;
  auVar11 = vpand_avx2(auVar11,auVar18);
  uVar15 = CONCAT44(uVar12,uVar12) & 0xfffffff8fffffff8;
  auVar10._0_4_ = auVar11._0_4_ + (int)uVar15;
  auVar10._4_4_ = auVar11._4_4_ + (int)(uVar15 >> 0x20);
  auVar10._8_4_ = auVar11._8_4_ + uVar13;
  auVar10._12_4_ = auVar11._12_4_ + uVar13;
  auVar10._16_4_ = auVar11._16_4_ + uVar13;
  auVar10._20_4_ = auVar11._20_4_ + uVar13;
  auVar10._24_4_ = auVar11._24_4_ + uVar13;
  auVar10._28_4_ = auVar11._28_4_ + uVar13;
  puVar1 = (undefined8 *)(param_1 + 0x3890 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  auVar11 = vpshufb_avx2(auVar10,_DAT_00342800);
  auVar11 = vpermq_avx2(auVar11,0xe8);
  auVar9 = vpand_avx(auVar11._0_16_,_DAT_0032ba40);
  uVar15 = (ulong)(6 - bVar17 & 0xe);
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._0_2_) =
       *(undefined1 *)((long)&uStack_48 + ((ulong)(-bVar17 & 0xe) ^ 0xf));
  uVar7 = *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._2_2_) = uVar2;
  uVar2 = *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xe));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._4_2_) = uVar3;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._6_2_) = uVar4;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._8_2_) = uVar5;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._10_2_) = uVar6;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._12_2_) = uVar7;
  *(undefined1 *)(param_1 + 0x1020 + (ulong)auVar9._14_2_) = uVar2;
  puVar1 = (undefined8 *)(param_1 + 0x38a0 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  uVar15 = (ulong)(8 - bVar17 & 0xe);
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 & 0xf ^ 8) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 + 9 & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xe));
  puVar1 = (undefined8 *)(param_1 + 0x38b0 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  uVar15 = (ulong)(10 - bVar17 & 0xe);
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 + 10 & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 + 0xb & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xe));
  puVar1 = (undefined8 *)(param_1 + 0x38c0 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  uVar15 = (ulong)(0xc - bVar17 & 0xe);
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 + 0xc & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xf));
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 + 0xd & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + (uVar15 ^ 0xe));
  puVar1 = (undefined8 *)(param_1 + 0x38d0 + uVar16);
  uStack_48 = *puVar1;
  uStack_40 = puVar1[1];
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 + 0xe & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + uStack_38 + 1);
  *(undefined1 *)(param_1 + 0x1020 + (ulong)((uVar14 - 1 & 0xf) + uVar13 & 0xfff)) =
       *(undefined1 *)((long)&uStack_48 + uStack_38);
  return;
}

