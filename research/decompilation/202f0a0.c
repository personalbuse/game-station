
long FUN_0212f0a0(undefined8 *param_1)

{
  ulong uVar1;
  code *pcVar2;
  bool bVar3;
  byte bVar4;
  long lVar5;
  undefined8 *puVar6;
  byte extraout_DL;
  byte bVar7;
  undefined *puVar8;
  undefined *puVar9;
  long lVar10;
  ulong uVar11;
  long lVar12;
  uint uVar13;
  bool bVar14;
  undefined *puStack_140;
  undefined8 uStack_128;
  undefined8 uStack_120;
  undefined8 uStack_118;
  undefined8 uStack_110;
  undefined8 uStack_108;
  undefined8 uStack_100;
  undefined8 uStack_f8;
  undefined8 uStack_f0;
  undefined8 auStack_e8 [4];
  undefined8 uStack_c8;
  undefined8 uStack_c0;
  undefined8 uStack_b8;
  undefined8 uStack_b0;
  undefined8 uStack_a8;
  undefined8 uStack_a0;
  undefined8 uStack_98;
  undefined8 uStack_90;
  undefined8 uStack_88;
  undefined8 uStack_80;
  undefined8 uStack_78;
  undefined8 uStack_70;
  undefined8 uStack_68;
  undefined8 uStack_60;
  undefined8 uStack_58;
  undefined8 uStack_50;
  undefined8 uStack_48;
  undefined8 uStack_40;
  undefined8 uStack_38;
  
  uStack_108 = param_1[0x110];
  uStack_100 = param_1[0x111];
  uStack_f8 = param_1[0x112];
  uStack_f0 = param_1[0x113];
  uStack_128 = param_1[0x10c];
  uStack_120 = param_1[0x10d];
  uStack_118 = param_1[0x10e];
  uStack_110 = param_1[0x10f];
  uStack_58 = param_1[0x10];
  uStack_50 = param_1[0x11];
  uStack_48 = param_1[0x12];
  uStack_40 = param_1[0x13];
  uStack_78 = param_1[0xc];
  uStack_70 = param_1[0xd];
  uStack_68 = param_1[0xe];
  uStack_60 = param_1[0xf];
  uStack_98 = param_1[8];
  uStack_90 = param_1[9];
  uStack_88 = param_1[10];
  uStack_80 = param_1[0xb];
  uStack_b8 = param_1[4];
  uStack_b0 = param_1[5];
  uStack_a8 = param_1[6];
  uStack_a0 = param_1[7];
  auStack_e8[2] = *param_1;
  auStack_e8[3] = param_1[1];
  uStack_c8 = param_1[2];
  uStack_c0 = param_1[3];
  auStack_e8[0] = 0;
  uStack_38 = 0;
  puVar8 = (undefined *)0x5;
  lVar5 = 0x5780;
  bVar3 = false;
LAB_0212f13b:
  lVar12 = 1 - (long)puVar8;
  puVar6 = auStack_e8 + (long)puVar8 * 4;
  do {
    if (puVar6[-2] == 2) goto LAB_0212f29a;
    if ((puVar6[-2] & 1) != 0) {
      uVar1 = puVar6[-1];
      if (0x3f < uVar1) {
        puStack_140 = &UNK_0401e468;
        (*(code *)PTR_DAT_0415a1e0)(uVar1,0x3f,0x40,&UNK_0401e468);
        goto LAB_0212f33c;
      }
      if (uVar1 < 0x3e) {
        bVar7 = *(byte *)((long)&uStack_128 + uVar1);
        uVar11 = (ulong)bVar7;
        if (uVar11 < 0x40) {
          uVar13 = *(byte *)((long)&uStack_128 + uVar1 + 1) & 0x3f;
          if (0x3dU - (int)uVar1 < uVar13 + bVar7) {
            *(byte *)((long)&uStack_128 + uVar1 + 1) = (byte)uVar13 + 0x40;
          }
          else if (uVar11 != 0) break;
        }
      }
    }
    lVar12 = lVar12 + 1;
    puVar6 = puVar6 + -4;
    if (lVar12 == 1) goto LAB_0212f29a;
  } while( true );
  puVar8 = (undefined *)-lVar12;
  if ((code *)*puVar6 == (code *)0x0) {
    bVar4 = 1;
    bVar7 = 0x80;
  }
  else {
    bVar4 = (*(code *)*puVar6)(param_1,puVar8,(long)&uStack_128 + uVar1 + 2,uVar11,
                               (byte *)((long)&uStack_128 + uVar1) + uVar11 + 2,(ulong)uVar13);
    bVar7 = extraout_DL;
  }
  puVar9 = puStack_140;
  if (puVar8 < puStack_140) {
    puVar9 = puVar8;
  }
  if (!bVar3) {
    puVar9 = puVar8;
  }
  if ((~bVar4 & bVar7 & 1) != 0) {
    bVar3 = true;
    puStack_140 = puVar9;
  }
  lVar10 = (ulong)uVar13 * 0xc35;
  bVar14 = (bVar4 & 1) != 0;
  if (bVar14) {
    lVar10 = 8000;
  }
  bVar4 = 0;
  if (bVar14) {
    bVar4 = bVar7;
  }
  if (bVar7 == 0x3f) {
    bVar4 = 0;
  }
  lVar5 = lVar5 + uVar11 * 0xc35 + lVar10 + 0x4970;
  *(byte *)((long)&uStack_128 + uVar1 + 1) = bVar4 | (byte)uVar13;
  if (lVar12 == 0) {
LAB_0212f29a:
    param_1[0x110] = uStack_108;
    param_1[0x111] = uStack_100;
    param_1[0x112] = uStack_f8;
    param_1[0x113] = uStack_f0;
    param_1[0x10c] = uStack_128;
    param_1[0x10d] = uStack_120;
    param_1[0x10e] = uStack_118;
    param_1[0x10f] = uStack_110;
    if ((bVar3) && (*(char *)(param_1 + 0x9352) == '\0')) {
      if ((undefined *)0x4 < puStack_140) {
LAB_0212f33c:
        (*(code *)PTR_DAT_0415a238)(puStack_140,5,&UNK_0401e408);
        pcVar2 = (code *)swi(3);
        lVar5 = (*pcVar2)();
        return lVar5;
      }
      *(undefined1 *)((long)param_1 + (long)puStack_140 * 0x20 + 0x19) =
           *(undefined1 *)(param_1 + (long)puStack_140 * 4 + 3);
      *(undefined1 *)(param_1 + (long)puStack_140 * 4 + 3) = 0;
      param_1[0x9351] = ((ulong)param_1[0x91b6] >> 1) + param_1[0x9524];
      *(undefined1 *)(param_1 + 0x9352) = 1;
      func_0x01ec0150();
    }
    return lVar5;
  }
  goto LAB_0212f13b;
}

