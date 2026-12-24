
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_020623f0(long param_1,ulong param_2,ulong param_3,long param_4,ulong param_5)

{
  long lVar1;
  undefined1 *puVar2;
  undefined1 *puVar3;
  double dVar4;
  byte bVar5;
  ushort uVar6;
  code *pcVar7;
  undefined1 uVar8;
  undefined1 uVar9;
  undefined1 uVar10;
  undefined1 uVar11;
  undefined1 uVar12;
  undefined1 uVar13;
  undefined1 uVar14;
  undefined1 uVar15;
  undefined1 uVar16;
  undefined1 uVar17;
  undefined1 uVar18;
  undefined1 uVar19;
  undefined1 uVar20;
  undefined1 uVar21;
  undefined1 uVar22;
  undefined1 uVar23;
  undefined1 uVar24;
  undefined1 uVar25;
  undefined1 uVar26;
  undefined1 uVar27;
  undefined1 uVar28;
  undefined1 uVar29;
  undefined1 uVar30;
  undefined1 uVar31;
  undefined1 uVar32;
  undefined1 uVar33;
  undefined1 uVar34;
  undefined1 uVar35;
  undefined1 uVar36;
  undefined1 uVar37;
  undefined1 uVar38;
  byte bVar39;
  uint uVar40;
  long lVar41;
  ulong uVar42;
  ulong uVar43;
  ulong uVar44;
  ulong uVar45;
  ulong uVar46;
  ulong uVar47;
  ulong uVar48;
  ulong uVar49;
  ulong uVar50;
  ulong uVar51;
  ulong uVar52;
  ulong uVar53;
  ulong uVar54;
  ulong uVar55;
  ulong uVar56;
  ulong uVar57;
  ulong uVar58;
  ulong uVar59;
  ulong uVar60;
  ulong uVar61;
  ulong uVar62;
  ulong uVar63;
  ulong uVar64;
  ulong uVar65;
  ulong uVar66;
  ulong uVar67;
  ulong uVar68;
  ulong uVar69;
  ulong uVar70;
  ulong uVar71;
  ulong uVar72;
  ulong uVar73;
  short sVar74;
  uint uVar75;
  uint uVar76;
  int iVar77;
  ulong uVar78;
  ulong uVar79;
  long unaff_RBX;
  ulong uVar80;
  short sVar81;
  uint uVar82;
  long lVar83;
  long lVar84;
  ulong uVar85;
  short asStack_122 [113];
  short *psStack_40;
  undefined *puStack_38;
  
  if (param_2 < 4) {
    if (param_5 == 0) {
      uVar40 = (*(code *)PTR_DAT_0415a200)(&UNK_04018500);
code_r0x02062761:
      *(uint *)(unaff_RBX + 0x40) = (uVar40 & 1) << 8 | (uint)*(byte *)(unaff_RBX + 0x40);
      return;
    }
    lVar1 = param_1 + param_2 * 0x60;
    unaff_RBX = lVar1 + 0xb90;
    bVar39 = *(byte *)(param_4 + -1 + param_5);
    uVar40 = (uint)bVar39;
    uVar80 = (param_3 & 0xffff) >> 0xc;
    sVar74 = (short)uVar80;
    if (sVar74 == 8) {
      if (bVar39 == 0x84) {
        if (*(char *)(lVar1 + 0xbea) == '\0') {
          *(undefined2 *)(lVar1 + 0xbe8) = 3;
          *(undefined1 *)(lVar1 + 0xbd6) = 0;
          *(undefined1 *)(lVar1 + 0xbeb) = 0;
        }
        *(undefined1 *)(lVar1 + 0xbea) = 1;
        return;
      }
      if (bVar39 == 0xfe) {
        *(undefined1 *)(lVar1 + 0xbea) = 0;
        return;
      }
      (*(code *)PTR_DAT_0415deb8)(&UNK_00c7b5b9,0x37);
      return;
    }
    if (*(char *)(lVar1 + 0xbea) == '\0') {
      return;
    }
    if (sVar74 == 10) {
      if (3 < bVar39) {
        bVar39 = 0;
      }
      *(ushort *)(lVar1 + 0xbe8) = (ushort)bVar39;
      return;
    }
    if ((int)uVar80 == 0xb) {
      if ((bVar39 & 1) == 0) {
        *(undefined1 *)(lVar1 + 0xbd6) = 0;
        return;
      }
      if (*(char *)(lVar1 + 0xbd6) == '\0') {
        *(undefined1 *)(lVar1 + 0xbeb) = 3;
        *(undefined4 *)(lVar1 + 0xbd0) = 1;
        *(undefined2 *)(lVar1 + 0xbd4) = 0;
        *(undefined1 *)(lVar1 + 0xbd7) = 0;
      }
      *(undefined1 *)(lVar1 + 0xbd6) = 1;
      return;
    }
    if ((uint)(param_3 & 0xffff) < 0xc000) {
      psStack_40 = asStack_122;
      puStack_38 = PTR_DAT_0415c3f0;
      asStack_122[0] = sVar74;
      (*(code *)PTR_DAT_0415deb8)(&UNK_003c65e7,&psStack_40);
      return;
    }
    dVar4 = *(double *)(param_1 + 0x4af98);
    lVar41 = 0x7fffffffffffffff;
    if (dVar4 <= _DAT_003f1048) {
      lVar41 = (long)dVar4;
    }
    lVar84 = 0;
    if (!NAN(dVar4)) {
      lVar84 = lVar41;
    }
    if (*(char *)(lVar1 + 0xbd6) != '\x01') {
      return;
    }
    if (*(ulong *)(lVar1 + 0xba0) < 0x148) {
LAB_0206478e:
      param_2 = 0x2b;
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f871,0x2b,&UNK_04018908);
      goto LAB_020647a7;
    }
    bVar5 = *(byte *)(*(long *)(lVar1 + 0xb98) + 0x147);
    if (0x18 < bVar5 - 3) goto LAB_0206478e;
    uVar82 = *(int *)(lVar1 + 0xbe8) * 0x4000;
    uVar75 = (uint)param_3 & 0x3fff;
    uVar76 = uVar75 | uVar82;
    sVar81 = (short)uVar82;
    sVar74 = (short)uVar76;
    switch((uint)bVar5) {
    case 3:
      uVar40 = uVar75 | uVar82 & 0xffff;
      if (0x1fff < uVar40) {
        if (sVar81 == 0) {
          uVar40 = 1;
          if (1 < (bVar39 & 0x1f)) {
            uVar40 = (uint)(bVar39 & 0x1f);
          }
code_r0x020626e2:
          *(uint *)(lVar1 + 0xbd0) = uVar40 & 0xff;
          return;
        }
        if (uVar40 < 0x6000) {
          *(ushort *)(lVar1 + 0xbd4) = bVar39 & 3;
          return;
        }
        if (-1 < sVar81) {
          *(byte *)(lVar1 + 0xbd8) = bVar39 & 1;
          return;
        }
        if ((uVar76 & 0xe000) != 0xa000) {
          return;
        }
        if (*(char *)(lVar1 + 0xbd7) == '\0') {
          return;
        }
        lVar41 = 0;
        if (*(char *)(lVar1 + 0xbd8) != '\0') {
          lVar41 = (ulong)*(ushort *)(lVar1 + 0xbd4) << 0xd;
        }
        uVar80 = *(ulong *)(lVar1 + 3000);
        if (uVar80 == 0) {
          return;
        }
        lVar1 = *(long *)(lVar1 + 0xbb0);
        if (param_5 < 0x10) {
          uVar79 = 0;
        }
        else {
          if (param_5 < 0x20) {
            uVar85 = 0;
          }
          else {
            uVar79 = param_5 & 0x7fffffffffffffe0;
            lVar84 = (ulong)(uVar75 + uVar82 + 0x6000 & 0xffff) + lVar41;
            uVar85 = 0;
            do {
              uVar78 = lVar84 + uVar85;
              if ((uVar78 | uVar80) >> 0x20 == 0) {
                uVar78 = (uVar78 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar78 = uVar78 % uVar80;
              }
              uVar42 = lVar84 + uVar85 + 1;
              if ((uVar42 | uVar80) >> 0x20 == 0) {
                uVar42 = (uVar42 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar42 = uVar42 % uVar80;
              }
              uVar43 = lVar84 + uVar85 + 2;
              if ((uVar43 | uVar80) >> 0x20 == 0) {
                uVar43 = (uVar43 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar43 = uVar43 % uVar80;
              }
              uVar44 = lVar84 + uVar85 + 3;
              if ((uVar44 | uVar80) >> 0x20 == 0) {
                uVar44 = (uVar44 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar44 = uVar44 % uVar80;
              }
              uVar45 = lVar84 + uVar85 + 4;
              if ((uVar45 | uVar80) >> 0x20 == 0) {
                uVar45 = (uVar45 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar45 = uVar45 % uVar80;
              }
              uVar46 = lVar84 + uVar85 + 5;
              if ((uVar46 | uVar80) >> 0x20 == 0) {
                uVar46 = (uVar46 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar46 = uVar46 % uVar80;
              }
              uVar47 = lVar84 + uVar85 + 6;
              if ((uVar47 | uVar80) >> 0x20 == 0) {
                uVar47 = (uVar47 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar47 = uVar47 % uVar80;
              }
              uVar48 = lVar84 + uVar85 + 7;
              if ((uVar48 | uVar80) >> 0x20 == 0) {
                uVar48 = (uVar48 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar48 = uVar48 % uVar80;
              }
              uVar49 = lVar84 + uVar85 + 8;
              if ((uVar49 | uVar80) >> 0x20 == 0) {
                uVar49 = (uVar49 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar49 = uVar49 % uVar80;
              }
              uVar50 = lVar84 + uVar85 + 9;
              if ((uVar50 | uVar80) >> 0x20 == 0) {
                uVar50 = (uVar50 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar50 = uVar50 % uVar80;
              }
              uVar51 = lVar84 + uVar85 + 10;
              if ((uVar51 | uVar80) >> 0x20 == 0) {
                uVar51 = (uVar51 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar51 = uVar51 % uVar80;
              }
              uVar52 = lVar84 + uVar85 + 0xb;
              if ((uVar52 | uVar80) >> 0x20 == 0) {
                uVar52 = (uVar52 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar52 = uVar52 % uVar80;
              }
              uVar53 = lVar84 + uVar85 + 0xc;
              if ((uVar53 | uVar80) >> 0x20 == 0) {
                uVar53 = (uVar53 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar53 = uVar53 % uVar80;
              }
              uVar54 = lVar84 + uVar85 + 0xd;
              if ((uVar54 | uVar80) >> 0x20 == 0) {
                uVar54 = (uVar54 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar54 = uVar54 % uVar80;
              }
              uVar55 = lVar84 + uVar85 + 0xe;
              if ((uVar55 | uVar80) >> 0x20 == 0) {
                uVar55 = (uVar55 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar55 = uVar55 % uVar80;
              }
              uVar56 = lVar84 + uVar85 + 0xf;
              if ((uVar56 | uVar80) >> 0x20 == 0) {
                uVar56 = (uVar56 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar56 = uVar56 % uVar80;
              }
              uVar58 = lVar84 + uVar85 + 0x10;
              if ((uVar58 | uVar80) >> 0x20 == 0) {
                uVar58 = (uVar58 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar58 = uVar58 % uVar80;
              }
              uVar59 = lVar84 + uVar85 + 0x11;
              if ((uVar59 | uVar80) >> 0x20 == 0) {
                uVar59 = (uVar59 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar59 = uVar59 % uVar80;
              }
              uVar60 = lVar84 + uVar85 + 0x12;
              if ((uVar60 | uVar80) >> 0x20 == 0) {
                uVar60 = (uVar60 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar60 = uVar60 % uVar80;
              }
              uVar61 = lVar84 + uVar85 + 0x13;
              if ((uVar61 | uVar80) >> 0x20 == 0) {
                uVar61 = (uVar61 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar61 = uVar61 % uVar80;
              }
              uVar62 = lVar84 + uVar85 + 0x14;
              if ((uVar62 | uVar80) >> 0x20 == 0) {
                uVar62 = (uVar62 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar62 = uVar62 % uVar80;
              }
              uVar63 = lVar84 + uVar85 + 0x15;
              if ((uVar63 | uVar80) >> 0x20 == 0) {
                uVar63 = (uVar63 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar63 = uVar63 % uVar80;
              }
              uVar64 = lVar84 + uVar85 + 0x16;
              if ((uVar64 | uVar80) >> 0x20 == 0) {
                uVar64 = (uVar64 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar64 = uVar64 % uVar80;
              }
              uVar65 = lVar84 + uVar85 + 0x17;
              if ((uVar65 | uVar80) >> 0x20 == 0) {
                uVar65 = (uVar65 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar65 = uVar65 % uVar80;
              }
              uVar66 = lVar84 + uVar85 + 0x18;
              if ((uVar66 | uVar80) >> 0x20 == 0) {
                uVar66 = (uVar66 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar66 = uVar66 % uVar80;
              }
              uVar67 = lVar84 + uVar85 + 0x19;
              if ((uVar67 | uVar80) >> 0x20 == 0) {
                uVar67 = (uVar67 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar67 = uVar67 % uVar80;
              }
              uVar68 = lVar84 + uVar85 + 0x1a;
              if ((uVar68 | uVar80) >> 0x20 == 0) {
                uVar68 = (uVar68 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar68 = uVar68 % uVar80;
              }
              uVar69 = lVar84 + uVar85 + 0x1b;
              if ((uVar69 | uVar80) >> 0x20 == 0) {
                uVar69 = (uVar69 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar69 = uVar69 % uVar80;
              }
              uVar70 = lVar84 + uVar85 + 0x1c;
              if ((uVar70 | uVar80) >> 0x20 == 0) {
                uVar70 = (uVar70 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar70 = uVar70 % uVar80;
              }
              uVar71 = lVar84 + uVar85 + 0x1d;
              if ((uVar71 | uVar80) >> 0x20 == 0) {
                uVar71 = (uVar71 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar71 = uVar71 % uVar80;
              }
              uVar72 = lVar84 + uVar85 + 0x1e;
              if ((uVar72 | uVar80) >> 0x20 == 0) {
                uVar72 = (uVar72 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar72 = uVar72 % uVar80;
              }
              uVar73 = lVar84 + uVar85 + 0x1f;
              if ((uVar73 | uVar80) >> 0x20 == 0) {
                uVar73 = (uVar73 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar73 = uVar73 % uVar80;
              }
              puVar2 = (undefined1 *)(param_4 + uVar85);
              uVar8 = puVar2[1];
              uVar9 = puVar2[2];
              uVar10 = puVar2[3];
              uVar11 = puVar2[4];
              uVar12 = puVar2[5];
              uVar13 = puVar2[6];
              uVar14 = puVar2[7];
              uVar15 = puVar2[8];
              uVar16 = puVar2[9];
              uVar17 = puVar2[10];
              uVar18 = puVar2[0xb];
              uVar19 = puVar2[0xc];
              uVar20 = puVar2[0xd];
              uVar21 = puVar2[0xe];
              uVar22 = puVar2[0xf];
              puVar3 = (undefined1 *)(param_4 + 0x10 + uVar85);
              uVar23 = *puVar3;
              uVar24 = puVar3[1];
              uVar25 = puVar3[2];
              uVar26 = puVar3[3];
              uVar27 = puVar3[4];
              uVar28 = puVar3[5];
              uVar29 = puVar3[6];
              uVar30 = puVar3[7];
              uVar31 = puVar3[8];
              uVar32 = puVar3[9];
              uVar33 = puVar3[10];
              uVar34 = puVar3[0xb];
              uVar35 = puVar3[0xc];
              uVar36 = puVar3[0xd];
              uVar37 = puVar3[0xe];
              uVar38 = puVar3[0xf];
              *(undefined1 *)(lVar1 + uVar78) = *puVar2;
              *(undefined1 *)(lVar1 + uVar42) = uVar8;
              *(undefined1 *)(lVar1 + uVar43) = uVar9;
              *(undefined1 *)(lVar1 + uVar44) = uVar10;
              *(undefined1 *)(lVar1 + uVar45) = uVar11;
              *(undefined1 *)(lVar1 + uVar46) = uVar12;
              *(undefined1 *)(lVar1 + uVar47) = uVar13;
              *(undefined1 *)(lVar1 + uVar48) = uVar14;
              *(undefined1 *)(lVar1 + uVar49) = uVar15;
              *(undefined1 *)(lVar1 + uVar50) = uVar16;
              *(undefined1 *)(lVar1 + uVar51) = uVar17;
              *(undefined1 *)(lVar1 + uVar52) = uVar18;
              *(undefined1 *)(lVar1 + uVar53) = uVar19;
              *(undefined1 *)(lVar1 + uVar54) = uVar20;
              *(undefined1 *)(lVar1 + uVar55) = uVar21;
              *(undefined1 *)(lVar1 + uVar56) = uVar22;
              *(undefined1 *)(lVar1 + uVar58) = uVar23;
              *(undefined1 *)(lVar1 + uVar59) = uVar24;
              *(undefined1 *)(lVar1 + uVar60) = uVar25;
              *(undefined1 *)(lVar1 + uVar61) = uVar26;
              *(undefined1 *)(lVar1 + uVar62) = uVar27;
              *(undefined1 *)(lVar1 + uVar63) = uVar28;
              *(undefined1 *)(lVar1 + uVar64) = uVar29;
              *(undefined1 *)(lVar1 + uVar65) = uVar30;
              *(undefined1 *)(lVar1 + uVar66) = uVar31;
              *(undefined1 *)(lVar1 + uVar67) = uVar32;
              *(undefined1 *)(lVar1 + uVar68) = uVar33;
              *(undefined1 *)(lVar1 + uVar69) = uVar34;
              *(undefined1 *)(lVar1 + uVar70) = uVar35;
              *(undefined1 *)(lVar1 + uVar71) = uVar36;
              *(undefined1 *)(lVar1 + uVar72) = uVar37;
              *(undefined1 *)(lVar1 + uVar73) = uVar38;
              uVar85 = uVar85 + 0x20;
            } while (uVar79 != uVar85);
            if (param_5 == uVar79) {
              return;
            }
            uVar85 = uVar79;
            if ((param_5 & 0x10) == 0) goto code_r0x02063949;
          }
          uVar79 = param_5 & 0x7ffffffffffffff0;
          lVar83 = (ulong)(uVar75 + uVar82 + 0x6000 & 0xffff) + lVar41;
          lVar84 = param_4;
          uVar78 = uVar79;
          do {
            uVar42 = lVar83 + uVar85;
            if ((uVar42 | uVar80) >> 0x20 == 0) {
              uVar42 = (uVar42 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar42 = uVar42 % uVar80;
            }
            uVar43 = lVar83 + uVar85 + 1;
            if ((uVar43 | uVar80) >> 0x20 == 0) {
              uVar43 = (uVar43 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar43 = uVar43 % uVar80;
            }
            uVar44 = lVar83 + uVar85 + 2;
            if ((uVar44 | uVar80) >> 0x20 == 0) {
              uVar44 = (uVar44 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar44 = uVar44 % uVar80;
            }
            uVar45 = lVar83 + uVar85 + 3;
            if ((uVar45 | uVar80) >> 0x20 == 0) {
              uVar45 = (uVar45 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar45 = uVar45 % uVar80;
            }
            uVar46 = lVar83 + uVar85 + 4;
            if ((uVar46 | uVar80) >> 0x20 == 0) {
              uVar46 = (uVar46 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar46 = uVar46 % uVar80;
            }
            uVar47 = lVar83 + uVar85 + 5;
            if ((uVar47 | uVar80) >> 0x20 == 0) {
              uVar47 = (uVar47 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar47 = uVar47 % uVar80;
            }
            uVar48 = lVar83 + uVar85 + 6;
            if ((uVar48 | uVar80) >> 0x20 == 0) {
              uVar48 = (uVar48 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar48 = uVar48 % uVar80;
            }
            uVar49 = lVar83 + uVar85 + 7;
            if ((uVar49 | uVar80) >> 0x20 == 0) {
              uVar49 = (uVar49 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar49 = uVar49 % uVar80;
            }
            uVar50 = lVar83 + uVar85 + 8;
            if ((uVar50 | uVar80) >> 0x20 == 0) {
              uVar50 = (uVar50 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar50 = uVar50 % uVar80;
            }
            uVar51 = lVar83 + uVar85 + 9;
            if ((uVar51 | uVar80) >> 0x20 == 0) {
              uVar51 = (uVar51 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar51 = uVar51 % uVar80;
            }
            uVar52 = lVar83 + uVar85 + 10;
            if ((uVar52 | uVar80) >> 0x20 == 0) {
              uVar52 = (uVar52 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar52 = uVar52 % uVar80;
            }
            uVar53 = lVar83 + uVar85 + 0xb;
            if ((uVar53 | uVar80) >> 0x20 == 0) {
              uVar53 = (uVar53 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar53 = uVar53 % uVar80;
            }
            uVar54 = lVar83 + uVar85 + 0xc;
            if ((uVar54 | uVar80) >> 0x20 == 0) {
              uVar54 = (uVar54 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar54 = uVar54 % uVar80;
            }
            uVar55 = lVar83 + uVar85 + 0xd;
            if ((uVar55 | uVar80) >> 0x20 == 0) {
              uVar55 = (uVar55 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar55 = uVar55 % uVar80;
            }
            uVar56 = lVar83 + uVar85 + 0xe;
            if ((uVar56 | uVar80) >> 0x20 == 0) {
              uVar56 = (uVar56 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar56 = uVar56 % uVar80;
            }
            uVar58 = lVar83 + uVar85 + 0xf;
            if ((uVar58 | uVar80) >> 0x20 == 0) {
              uVar58 = (uVar58 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar58 = uVar58 % uVar80;
            }
            puVar2 = (undefined1 *)(lVar84 + uVar85);
            uVar8 = puVar2[1];
            uVar9 = puVar2[2];
            uVar10 = puVar2[3];
            uVar11 = puVar2[4];
            uVar12 = puVar2[5];
            uVar13 = puVar2[6];
            uVar14 = puVar2[7];
            uVar15 = puVar2[8];
            uVar16 = puVar2[9];
            uVar17 = puVar2[10];
            uVar18 = puVar2[0xb];
            uVar19 = puVar2[0xc];
            uVar20 = puVar2[0xd];
            uVar21 = puVar2[0xe];
            uVar22 = puVar2[0xf];
            *(undefined1 *)(lVar1 + uVar42) = *puVar2;
            *(undefined1 *)(lVar1 + uVar43) = uVar8;
            *(undefined1 *)(lVar1 + uVar44) = uVar9;
            *(undefined1 *)(lVar1 + uVar45) = uVar10;
            *(undefined1 *)(lVar1 + uVar46) = uVar11;
            *(undefined1 *)(lVar1 + uVar47) = uVar12;
            *(undefined1 *)(lVar1 + uVar48) = uVar13;
            *(undefined1 *)(lVar1 + uVar49) = uVar14;
            *(undefined1 *)(lVar1 + uVar50) = uVar15;
            *(undefined1 *)(lVar1 + uVar51) = uVar16;
            *(undefined1 *)(lVar1 + uVar52) = uVar17;
            *(undefined1 *)(lVar1 + uVar53) = uVar18;
            *(undefined1 *)(lVar1 + uVar54) = uVar19;
            *(undefined1 *)(lVar1 + uVar55) = uVar20;
            *(undefined1 *)(lVar1 + uVar56) = uVar21;
            *(undefined1 *)(lVar1 + uVar58) = uVar22;
            lVar83 = lVar83 + 0x10;
            uVar78 = uVar78 - 0x10;
            lVar84 = lVar84 + 0x10;
          } while (uVar85 != uVar78);
          if (param_5 == uVar79) {
            return;
          }
        }
code_r0x02063949:
        do {
          uVar85 = lVar41 + (ulong)(uVar75 + uVar82 + 0x6000 & 0xffff) + uVar79;
          if ((uVar85 | uVar80) >> 0x20 == 0) {
            uVar85 = (uVar85 & 0xffffffff) % (uVar80 & 0xffffffff);
          }
          else {
            uVar85 = uVar85 % uVar80;
          }
          puVar2 = (undefined1 *)(param_4 + uVar79);
          uVar79 = uVar79 + 1;
          *(undefined1 *)(lVar1 + uVar85) = *puVar2;
        } while (param_5 != uVar79);
        return;
      }
code_r0x0206266d:
      *(bool *)(lVar1 + 0xbd7) = (bVar39 & 0xf) == 10;
      return;
    default:
      goto LAB_0206478e;
    case 0x10:
    case 0x13:
      uVar40 = uVar75 | uVar82 & 0xffff;
      if (uVar40 < 0x2000) goto code_r0x0206266d;
      if (sVar81 == 0) {
        bVar5 = bVar39 & 0x7f;
        if (0x200000 < *(ulong *)(lVar1 + 0xba0)) {
          bVar5 = bVar39;
        }
        uVar40 = (uint)bVar5 + (uint)(bVar5 == 0);
        goto code_r0x020626e2;
      }
      if (uVar40 < 0x6000) {
code_r0x020626c1:
        *(ushort *)(lVar1 + 0xbd4) = bVar39 & 0xf;
        return;
      }
      if (-1 < sVar81) {
        if ((bVar39 & 1) == 0) {
          return;
        }
        if (bVar5 != 0x10) {
          return;
        }
        asStack_122[0] = sVar74;
        func_0x020979e0(unaff_RBX,lVar84);
        *(undefined1 *)(lVar1 + 0xbe2) = *(undefined1 *)(lVar1 + 0xbdd);
        *(undefined4 *)(lVar1 + 0xbde) = *(undefined4 *)(lVar1 + 0xbd9);
        return;
      }
      asStack_122[0] = sVar74;
      if ((uVar76 & 0xe000) == 0xa000) {
        if (*(char *)(lVar1 + 0xbd7) != '\x01') {
          return;
        }
        uVar6 = *(ushort *)(lVar1 + 0xbd4);
        if (uVar6 < 8) {
          uVar80 = *(ulong *)(lVar1 + 3000);
          if (uVar80 == 0) {
            return;
          }
          iVar77 = (uint)uVar6 * 0x2000;
          lVar1 = *(long *)(lVar1 + 0xbb0);
          if (param_5 < 0x10) {
            uVar78 = 0;
          }
          else {
            if (param_5 < 0x20) {
              uVar79 = 0;
            }
            else {
              uVar78 = param_5 & 0x7fffffffffffffe0;
              uVar79 = (ulong)(iVar77 + uVar82 + uVar75 + 0x6000 & 0xffff);
              uVar85 = 0;
              do {
                uVar42 = uVar79 + uVar85;
                if ((uVar42 | uVar80) >> 0x20 == 0) {
                  uVar42 = (uVar42 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar42 = uVar42 % uVar80;
                }
                uVar43 = uVar79 + uVar85 + 1;
                if ((uVar43 | uVar80) >> 0x20 == 0) {
                  uVar43 = (uVar43 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar43 = uVar43 % uVar80;
                }
                uVar44 = uVar79 + uVar85 + 2;
                if ((uVar44 | uVar80) >> 0x20 == 0) {
                  uVar44 = (uVar44 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar44 = uVar44 % uVar80;
                }
                uVar45 = uVar79 + uVar85 + 3;
                if ((uVar45 | uVar80) >> 0x20 == 0) {
                  uVar45 = (uVar45 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar45 = uVar45 % uVar80;
                }
                uVar46 = uVar79 + uVar85 + 4;
                if ((uVar46 | uVar80) >> 0x20 == 0) {
                  uVar46 = (uVar46 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar46 = uVar46 % uVar80;
                }
                uVar47 = uVar79 + uVar85 + 5;
                if ((uVar47 | uVar80) >> 0x20 == 0) {
                  uVar47 = (uVar47 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar47 = uVar47 % uVar80;
                }
                uVar48 = uVar79 + uVar85 + 6;
                if ((uVar48 | uVar80) >> 0x20 == 0) {
                  uVar48 = (uVar48 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar48 = uVar48 % uVar80;
                }
                uVar49 = uVar79 + uVar85 + 7;
                if ((uVar49 | uVar80) >> 0x20 == 0) {
                  uVar49 = (uVar49 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar49 = uVar49 % uVar80;
                }
                uVar50 = uVar79 + uVar85 + 8;
                if ((uVar50 | uVar80) >> 0x20 == 0) {
                  uVar50 = (uVar50 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar50 = uVar50 % uVar80;
                }
                uVar51 = uVar79 + uVar85 + 9;
                if ((uVar51 | uVar80) >> 0x20 == 0) {
                  uVar51 = (uVar51 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar51 = uVar51 % uVar80;
                }
                uVar52 = uVar79 + uVar85 + 10;
                if ((uVar52 | uVar80) >> 0x20 == 0) {
                  uVar52 = (uVar52 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar52 = uVar52 % uVar80;
                }
                uVar53 = uVar79 + uVar85 + 0xb;
                if ((uVar53 | uVar80) >> 0x20 == 0) {
                  uVar53 = (uVar53 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar53 = uVar53 % uVar80;
                }
                uVar54 = uVar79 + uVar85 + 0xc;
                if ((uVar54 | uVar80) >> 0x20 == 0) {
                  uVar54 = (uVar54 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar54 = uVar54 % uVar80;
                }
                uVar55 = uVar79 + uVar85 + 0xd;
                if ((uVar55 | uVar80) >> 0x20 == 0) {
                  uVar55 = (uVar55 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar55 = uVar55 % uVar80;
                }
                uVar56 = uVar79 + uVar85 + 0xe;
                if ((uVar56 | uVar80) >> 0x20 == 0) {
                  uVar56 = (uVar56 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar56 = uVar56 % uVar80;
                }
                uVar58 = uVar79 + uVar85 + 0xf;
                if ((uVar58 | uVar80) >> 0x20 == 0) {
                  uVar58 = (uVar58 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar58 = uVar58 % uVar80;
                }
                uVar59 = uVar79 + uVar85 + 0x10;
                if ((uVar59 | uVar80) >> 0x20 == 0) {
                  uVar59 = (uVar59 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar59 = uVar59 % uVar80;
                }
                uVar60 = uVar79 + uVar85 + 0x11;
                if ((uVar60 | uVar80) >> 0x20 == 0) {
                  uVar60 = (uVar60 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar60 = uVar60 % uVar80;
                }
                uVar61 = uVar79 + uVar85 + 0x12;
                if ((uVar61 | uVar80) >> 0x20 == 0) {
                  uVar61 = (uVar61 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar61 = uVar61 % uVar80;
                }
                uVar62 = uVar79 + uVar85 + 0x13;
                if ((uVar62 | uVar80) >> 0x20 == 0) {
                  uVar62 = (uVar62 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar62 = uVar62 % uVar80;
                }
                uVar63 = uVar79 + uVar85 + 0x14;
                if ((uVar63 | uVar80) >> 0x20 == 0) {
                  uVar63 = (uVar63 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar63 = uVar63 % uVar80;
                }
                uVar64 = uVar79 + uVar85 + 0x15;
                if ((uVar64 | uVar80) >> 0x20 == 0) {
                  uVar64 = (uVar64 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar64 = uVar64 % uVar80;
                }
                uVar65 = uVar79 + uVar85 + 0x16;
                if ((uVar65 | uVar80) >> 0x20 == 0) {
                  uVar65 = (uVar65 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar65 = uVar65 % uVar80;
                }
                uVar66 = uVar79 + uVar85 + 0x17;
                if ((uVar66 | uVar80) >> 0x20 == 0) {
                  uVar66 = (uVar66 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar66 = uVar66 % uVar80;
                }
                uVar67 = uVar79 + uVar85 + 0x18;
                if ((uVar67 | uVar80) >> 0x20 == 0) {
                  uVar67 = (uVar67 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar67 = uVar67 % uVar80;
                }
                uVar68 = uVar79 + uVar85 + 0x19;
                if ((uVar68 | uVar80) >> 0x20 == 0) {
                  uVar68 = (uVar68 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar68 = uVar68 % uVar80;
                }
                uVar69 = uVar79 + uVar85 + 0x1a;
                if ((uVar69 | uVar80) >> 0x20 == 0) {
                  uVar69 = (uVar69 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar69 = uVar69 % uVar80;
                }
                uVar70 = uVar79 + uVar85 + 0x1b;
                if ((uVar70 | uVar80) >> 0x20 == 0) {
                  uVar70 = (uVar70 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar70 = uVar70 % uVar80;
                }
                uVar71 = uVar79 + uVar85 + 0x1c;
                if ((uVar71 | uVar80) >> 0x20 == 0) {
                  uVar71 = (uVar71 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar71 = uVar71 % uVar80;
                }
                uVar72 = uVar79 + uVar85 + 0x1d;
                if ((uVar72 | uVar80) >> 0x20 == 0) {
                  uVar72 = (uVar72 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar72 = uVar72 % uVar80;
                }
                uVar73 = uVar79 + uVar85 + 0x1e;
                if ((uVar73 | uVar80) >> 0x20 == 0) {
                  uVar73 = (uVar73 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar73 = uVar73 % uVar80;
                }
                uVar57 = uVar79 + uVar85 + 0x1f;
                if ((uVar57 | uVar80) >> 0x20 == 0) {
                  uVar57 = (uVar57 & 0xffffffff) % (uVar80 & 0xffffffff);
                }
                else {
                  uVar57 = uVar57 % uVar80;
                }
                puVar2 = (undefined1 *)(param_4 + uVar85);
                uVar8 = puVar2[1];
                uVar9 = puVar2[2];
                uVar10 = puVar2[3];
                uVar11 = puVar2[4];
                uVar12 = puVar2[5];
                uVar13 = puVar2[6];
                uVar14 = puVar2[7];
                uVar15 = puVar2[8];
                uVar16 = puVar2[9];
                uVar17 = puVar2[10];
                uVar18 = puVar2[0xb];
                uVar19 = puVar2[0xc];
                uVar20 = puVar2[0xd];
                uVar21 = puVar2[0xe];
                uVar22 = puVar2[0xf];
                puVar3 = (undefined1 *)(param_4 + 0x10 + uVar85);
                uVar23 = *puVar3;
                uVar24 = puVar3[1];
                uVar25 = puVar3[2];
                uVar26 = puVar3[3];
                uVar27 = puVar3[4];
                uVar28 = puVar3[5];
                uVar29 = puVar3[6];
                uVar30 = puVar3[7];
                uVar31 = puVar3[8];
                uVar32 = puVar3[9];
                uVar33 = puVar3[10];
                uVar34 = puVar3[0xb];
                uVar35 = puVar3[0xc];
                uVar36 = puVar3[0xd];
                uVar37 = puVar3[0xe];
                uVar38 = puVar3[0xf];
                *(undefined1 *)(lVar1 + uVar42) = *puVar2;
                *(undefined1 *)(lVar1 + uVar43) = uVar8;
                *(undefined1 *)(lVar1 + uVar44) = uVar9;
                *(undefined1 *)(lVar1 + uVar45) = uVar10;
                *(undefined1 *)(lVar1 + uVar46) = uVar11;
                *(undefined1 *)(lVar1 + uVar47) = uVar12;
                *(undefined1 *)(lVar1 + uVar48) = uVar13;
                *(undefined1 *)(lVar1 + uVar49) = uVar14;
                *(undefined1 *)(lVar1 + uVar50) = uVar15;
                *(undefined1 *)(lVar1 + uVar51) = uVar16;
                *(undefined1 *)(lVar1 + uVar52) = uVar17;
                *(undefined1 *)(lVar1 + uVar53) = uVar18;
                *(undefined1 *)(lVar1 + uVar54) = uVar19;
                *(undefined1 *)(lVar1 + uVar55) = uVar20;
                *(undefined1 *)(lVar1 + uVar56) = uVar21;
                *(undefined1 *)(lVar1 + uVar58) = uVar22;
                *(undefined1 *)(lVar1 + uVar59) = uVar23;
                *(undefined1 *)(lVar1 + uVar60) = uVar24;
                *(undefined1 *)(lVar1 + uVar61) = uVar25;
                *(undefined1 *)(lVar1 + uVar62) = uVar26;
                *(undefined1 *)(lVar1 + uVar63) = uVar27;
                *(undefined1 *)(lVar1 + uVar64) = uVar28;
                *(undefined1 *)(lVar1 + uVar65) = uVar29;
                *(undefined1 *)(lVar1 + uVar66) = uVar30;
                *(undefined1 *)(lVar1 + uVar67) = uVar31;
                *(undefined1 *)(lVar1 + uVar68) = uVar32;
                *(undefined1 *)(lVar1 + uVar69) = uVar33;
                *(undefined1 *)(lVar1 + uVar70) = uVar34;
                *(undefined1 *)(lVar1 + uVar71) = uVar35;
                *(undefined1 *)(lVar1 + uVar72) = uVar36;
                *(undefined1 *)(lVar1 + uVar73) = uVar37;
                *(undefined1 *)(lVar1 + uVar57) = uVar38;
                uVar85 = uVar85 + 0x20;
              } while (uVar78 != uVar85);
              if (param_5 == uVar78) {
                return;
              }
              uVar79 = uVar78;
              if ((param_5 & 0x10) == 0) goto code_r0x02064043;
            }
            uVar78 = param_5 & 0x7ffffffffffffff0;
            uVar85 = (ulong)(uVar82 + iVar77 + uVar75 + 0x6000 & 0xffff);
            do {
              uVar42 = uVar85 + uVar79;
              if ((uVar42 | uVar80) >> 0x20 == 0) {
                uVar42 = (uVar42 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar42 = uVar42 % uVar80;
              }
              uVar43 = uVar85 + uVar79 + 1;
              if ((uVar43 | uVar80) >> 0x20 == 0) {
                uVar43 = (uVar43 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar43 = uVar43 % uVar80;
              }
              uVar44 = uVar85 + uVar79 + 2;
              if ((uVar44 | uVar80) >> 0x20 == 0) {
                uVar44 = (uVar44 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar44 = uVar44 % uVar80;
              }
              uVar45 = uVar85 + uVar79 + 3;
              if ((uVar45 | uVar80) >> 0x20 == 0) {
                uVar45 = (uVar45 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar45 = uVar45 % uVar80;
              }
              uVar46 = uVar85 + uVar79 + 4;
              if ((uVar46 | uVar80) >> 0x20 == 0) {
                uVar46 = (uVar46 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar46 = uVar46 % uVar80;
              }
              uVar47 = uVar85 + uVar79 + 5;
              if ((uVar47 | uVar80) >> 0x20 == 0) {
                uVar47 = (uVar47 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar47 = uVar47 % uVar80;
              }
              uVar48 = uVar85 + uVar79 + 6;
              if ((uVar48 | uVar80) >> 0x20 == 0) {
                uVar48 = (uVar48 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar48 = uVar48 % uVar80;
              }
              uVar49 = uVar85 + uVar79 + 7;
              if ((uVar49 | uVar80) >> 0x20 == 0) {
                uVar49 = (uVar49 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar49 = uVar49 % uVar80;
              }
              uVar50 = uVar85 + uVar79 + 8;
              if ((uVar50 | uVar80) >> 0x20 == 0) {
                uVar50 = (uVar50 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar50 = uVar50 % uVar80;
              }
              uVar51 = uVar85 + uVar79 + 9;
              if ((uVar51 | uVar80) >> 0x20 == 0) {
                uVar51 = (uVar51 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar51 = uVar51 % uVar80;
              }
              uVar52 = uVar85 + uVar79 + 10;
              if ((uVar52 | uVar80) >> 0x20 == 0) {
                uVar52 = (uVar52 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar52 = uVar52 % uVar80;
              }
              uVar53 = uVar85 + uVar79 + 0xb;
              if ((uVar53 | uVar80) >> 0x20 == 0) {
                uVar53 = (uVar53 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar53 = uVar53 % uVar80;
              }
              uVar54 = uVar85 + uVar79 + 0xc;
              if ((uVar54 | uVar80) >> 0x20 == 0) {
                uVar54 = (uVar54 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar54 = uVar54 % uVar80;
              }
              uVar55 = uVar85 + uVar79 + 0xd;
              if ((uVar55 | uVar80) >> 0x20 == 0) {
                uVar55 = (uVar55 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar55 = uVar55 % uVar80;
              }
              uVar56 = uVar85 + uVar79 + 0xe;
              if ((uVar56 | uVar80) >> 0x20 == 0) {
                uVar56 = (uVar56 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar56 = uVar56 % uVar80;
              }
              uVar58 = uVar85 + uVar79 + 0xf;
              if ((uVar58 | uVar80) >> 0x20 == 0) {
                uVar58 = (uVar58 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar58 = uVar58 % uVar80;
              }
              puVar2 = (undefined1 *)(param_4 + uVar79);
              uVar8 = puVar2[1];
              uVar9 = puVar2[2];
              uVar10 = puVar2[3];
              uVar11 = puVar2[4];
              uVar12 = puVar2[5];
              uVar13 = puVar2[6];
              uVar14 = puVar2[7];
              uVar15 = puVar2[8];
              uVar16 = puVar2[9];
              uVar17 = puVar2[10];
              uVar18 = puVar2[0xb];
              uVar19 = puVar2[0xc];
              uVar20 = puVar2[0xd];
              uVar21 = puVar2[0xe];
              uVar22 = puVar2[0xf];
              *(undefined1 *)(lVar1 + uVar42) = *puVar2;
              *(undefined1 *)(lVar1 + uVar43) = uVar8;
              *(undefined1 *)(lVar1 + uVar44) = uVar9;
              *(undefined1 *)(lVar1 + uVar45) = uVar10;
              *(undefined1 *)(lVar1 + uVar46) = uVar11;
              *(undefined1 *)(lVar1 + uVar47) = uVar12;
              *(undefined1 *)(lVar1 + uVar48) = uVar13;
              *(undefined1 *)(lVar1 + uVar49) = uVar14;
              *(undefined1 *)(lVar1 + uVar50) = uVar15;
              *(undefined1 *)(lVar1 + uVar51) = uVar16;
              *(undefined1 *)(lVar1 + uVar52) = uVar17;
              *(undefined1 *)(lVar1 + uVar53) = uVar18;
              *(undefined1 *)(lVar1 + uVar54) = uVar19;
              *(undefined1 *)(lVar1 + uVar55) = uVar20;
              *(undefined1 *)(lVar1 + uVar56) = uVar21;
              *(undefined1 *)(lVar1 + uVar58) = uVar22;
              uVar79 = uVar79 + 0x10;
            } while (uVar78 != uVar79);
            if (param_5 == uVar78) {
              return;
            }
          }
code_r0x02064043:
          do {
            uVar79 = (uVar75 + uVar82 + iVar77 + 0x6000 & 0xffff) + uVar78;
            if ((uVar79 | uVar80) >> 0x20 == 0) {
              uVar79 = (uVar79 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar79 = uVar79 % uVar80;
            }
            puVar2 = (undefined1 *)(param_4 + uVar78);
            uVar78 = uVar78 + 1;
            *(undefined1 *)(lVar1 + uVar79) = *puVar2;
          } while (param_5 != uVar78);
          return;
        }
        if (0xc < uVar6 || bVar5 != 0x10) {
          return;
        }
        func_0x020979e0(unaff_RBX,lVar84);
        uVar80 = (ulong)*(ushort *)(lVar1 + 0xbd4) - 8;
        if (uVar80 < 5) {
          *(byte *)(lVar1 + 0xbd9 + uVar80) = bVar39;
          return;
        }
        goto code_r0x0206482c;
      }
      goto code_r0x020647bc;
    case 0x1b:
      uVar76 = uVar75 | uVar82 & 0xffff;
      if (uVar76 < 0x2000) goto code_r0x0206266d;
      if (uVar76 < 0x3000) {
        *(uint *)(lVar1 + 0xbd0) = (uint)CONCAT11(*(undefined1 *)(lVar1 + 0xbd1),bVar39);
        return;
      }
      if (sVar81 == 0) goto code_r0x02062761;
      if (uVar76 < 0x6000) goto code_r0x020626c1;
      if (uVar76 < 0xa000) {
        return;
      }
      asStack_122[0] = sVar74;
      if ((uVar82 & 0xffff) != 0xc000) {
        if (*(char *)(lVar1 + 0xbd7) != '\x01') {
          return;
        }
        uVar80 = *(ulong *)(lVar1 + 3000);
        if (uVar80 == 0) {
          return;
        }
        lVar41 = (ulong)*(ushort *)(lVar1 + 0xbd4) * 0x2000;
        lVar1 = *(long *)(lVar1 + 0xbb0);
        if (param_5 < 0x10) {
          uVar85 = 0;
        }
        else {
          if (param_5 < 0x20) {
            uVar79 = 0;
          }
          else {
            uVar85 = param_5 & 0x7fffffffffffffe0;
            lVar84 = (ulong)(uVar75 + uVar82 + 0x6000 & 0xffff) + lVar41;
            uVar79 = 0;
            do {
              uVar78 = lVar84 + uVar79;
              if ((uVar78 | uVar80) >> 0x20 == 0) {
                uVar78 = (uVar78 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar78 = uVar78 % uVar80;
              }
              uVar42 = lVar84 + uVar79 + 1;
              if ((uVar42 | uVar80) >> 0x20 == 0) {
                uVar42 = (uVar42 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar42 = uVar42 % uVar80;
              }
              uVar43 = lVar84 + uVar79 + 2;
              if ((uVar43 | uVar80) >> 0x20 == 0) {
                uVar43 = (uVar43 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar43 = uVar43 % uVar80;
              }
              uVar44 = lVar84 + uVar79 + 3;
              if ((uVar44 | uVar80) >> 0x20 == 0) {
                uVar44 = (uVar44 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar44 = uVar44 % uVar80;
              }
              uVar45 = lVar84 + uVar79 + 4;
              if ((uVar45 | uVar80) >> 0x20 == 0) {
                uVar45 = (uVar45 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar45 = uVar45 % uVar80;
              }
              uVar46 = lVar84 + uVar79 + 5;
              if ((uVar46 | uVar80) >> 0x20 == 0) {
                uVar46 = (uVar46 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar46 = uVar46 % uVar80;
              }
              uVar47 = lVar84 + uVar79 + 6;
              if ((uVar47 | uVar80) >> 0x20 == 0) {
                uVar47 = (uVar47 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar47 = uVar47 % uVar80;
              }
              uVar48 = lVar84 + uVar79 + 7;
              if ((uVar48 | uVar80) >> 0x20 == 0) {
                uVar48 = (uVar48 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar48 = uVar48 % uVar80;
              }
              uVar49 = lVar84 + uVar79 + 8;
              if ((uVar49 | uVar80) >> 0x20 == 0) {
                uVar49 = (uVar49 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar49 = uVar49 % uVar80;
              }
              uVar50 = lVar84 + uVar79 + 9;
              if ((uVar50 | uVar80) >> 0x20 == 0) {
                uVar50 = (uVar50 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar50 = uVar50 % uVar80;
              }
              uVar51 = lVar84 + uVar79 + 10;
              if ((uVar51 | uVar80) >> 0x20 == 0) {
                uVar51 = (uVar51 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar51 = uVar51 % uVar80;
              }
              uVar52 = lVar84 + uVar79 + 0xb;
              if ((uVar52 | uVar80) >> 0x20 == 0) {
                uVar52 = (uVar52 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar52 = uVar52 % uVar80;
              }
              uVar53 = lVar84 + uVar79 + 0xc;
              if ((uVar53 | uVar80) >> 0x20 == 0) {
                uVar53 = (uVar53 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar53 = uVar53 % uVar80;
              }
              uVar54 = lVar84 + uVar79 + 0xd;
              if ((uVar54 | uVar80) >> 0x20 == 0) {
                uVar54 = (uVar54 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar54 = uVar54 % uVar80;
              }
              uVar55 = lVar84 + uVar79 + 0xe;
              if ((uVar55 | uVar80) >> 0x20 == 0) {
                uVar55 = (uVar55 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar55 = uVar55 % uVar80;
              }
              uVar56 = lVar84 + uVar79 + 0xf;
              if ((uVar56 | uVar80) >> 0x20 == 0) {
                uVar56 = (uVar56 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar56 = uVar56 % uVar80;
              }
              uVar58 = lVar84 + uVar79 + 0x10;
              if ((uVar58 | uVar80) >> 0x20 == 0) {
                uVar58 = (uVar58 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar58 = uVar58 % uVar80;
              }
              uVar59 = lVar84 + uVar79 + 0x11;
              if ((uVar59 | uVar80) >> 0x20 == 0) {
                uVar59 = (uVar59 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar59 = uVar59 % uVar80;
              }
              uVar60 = lVar84 + uVar79 + 0x12;
              if ((uVar60 | uVar80) >> 0x20 == 0) {
                uVar60 = (uVar60 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar60 = uVar60 % uVar80;
              }
              uVar61 = lVar84 + uVar79 + 0x13;
              if ((uVar61 | uVar80) >> 0x20 == 0) {
                uVar61 = (uVar61 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar61 = uVar61 % uVar80;
              }
              uVar62 = lVar84 + uVar79 + 0x14;
              if ((uVar62 | uVar80) >> 0x20 == 0) {
                uVar62 = (uVar62 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar62 = uVar62 % uVar80;
              }
              uVar63 = lVar84 + uVar79 + 0x15;
              if ((uVar63 | uVar80) >> 0x20 == 0) {
                uVar63 = (uVar63 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar63 = uVar63 % uVar80;
              }
              uVar64 = lVar84 + uVar79 + 0x16;
              if ((uVar64 | uVar80) >> 0x20 == 0) {
                uVar64 = (uVar64 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar64 = uVar64 % uVar80;
              }
              uVar65 = lVar84 + uVar79 + 0x17;
              if ((uVar65 | uVar80) >> 0x20 == 0) {
                uVar65 = (uVar65 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar65 = uVar65 % uVar80;
              }
              uVar66 = lVar84 + uVar79 + 0x18;
              if ((uVar66 | uVar80) >> 0x20 == 0) {
                uVar66 = (uVar66 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar66 = uVar66 % uVar80;
              }
              uVar67 = lVar84 + uVar79 + 0x19;
              if ((uVar67 | uVar80) >> 0x20 == 0) {
                uVar67 = (uVar67 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar67 = uVar67 % uVar80;
              }
              uVar68 = lVar84 + uVar79 + 0x1a;
              if ((uVar68 | uVar80) >> 0x20 == 0) {
                uVar68 = (uVar68 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar68 = uVar68 % uVar80;
              }
              uVar69 = lVar84 + uVar79 + 0x1b;
              if ((uVar69 | uVar80) >> 0x20 == 0) {
                uVar69 = (uVar69 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar69 = uVar69 % uVar80;
              }
              uVar70 = lVar84 + uVar79 + 0x1c;
              if ((uVar70 | uVar80) >> 0x20 == 0) {
                uVar70 = (uVar70 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar70 = uVar70 % uVar80;
              }
              uVar71 = lVar84 + uVar79 + 0x1d;
              if ((uVar71 | uVar80) >> 0x20 == 0) {
                uVar71 = (uVar71 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar71 = uVar71 % uVar80;
              }
              uVar72 = lVar84 + uVar79 + 0x1e;
              if ((uVar72 | uVar80) >> 0x20 == 0) {
                uVar72 = (uVar72 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar72 = uVar72 % uVar80;
              }
              uVar73 = lVar84 + uVar79 + 0x1f;
              if ((uVar73 | uVar80) >> 0x20 == 0) {
                uVar73 = (uVar73 & 0xffffffff) % (uVar80 & 0xffffffff);
              }
              else {
                uVar73 = uVar73 % uVar80;
              }
              puVar2 = (undefined1 *)(param_4 + uVar79);
              uVar8 = puVar2[1];
              uVar9 = puVar2[2];
              uVar10 = puVar2[3];
              uVar11 = puVar2[4];
              uVar12 = puVar2[5];
              uVar13 = puVar2[6];
              uVar14 = puVar2[7];
              uVar15 = puVar2[8];
              uVar16 = puVar2[9];
              uVar17 = puVar2[10];
              uVar18 = puVar2[0xb];
              uVar19 = puVar2[0xc];
              uVar20 = puVar2[0xd];
              uVar21 = puVar2[0xe];
              uVar22 = puVar2[0xf];
              puVar3 = (undefined1 *)(param_4 + 0x10 + uVar79);
              uVar23 = *puVar3;
              uVar24 = puVar3[1];
              uVar25 = puVar3[2];
              uVar26 = puVar3[3];
              uVar27 = puVar3[4];
              uVar28 = puVar3[5];
              uVar29 = puVar3[6];
              uVar30 = puVar3[7];
              uVar31 = puVar3[8];
              uVar32 = puVar3[9];
              uVar33 = puVar3[10];
              uVar34 = puVar3[0xb];
              uVar35 = puVar3[0xc];
              uVar36 = puVar3[0xd];
              uVar37 = puVar3[0xe];
              uVar38 = puVar3[0xf];
              *(undefined1 *)(lVar1 + uVar78) = *puVar2;
              *(undefined1 *)(lVar1 + uVar42) = uVar8;
              *(undefined1 *)(lVar1 + uVar43) = uVar9;
              *(undefined1 *)(lVar1 + uVar44) = uVar10;
              *(undefined1 *)(lVar1 + uVar45) = uVar11;
              *(undefined1 *)(lVar1 + uVar46) = uVar12;
              *(undefined1 *)(lVar1 + uVar47) = uVar13;
              *(undefined1 *)(lVar1 + uVar48) = uVar14;
              *(undefined1 *)(lVar1 + uVar49) = uVar15;
              *(undefined1 *)(lVar1 + uVar50) = uVar16;
              *(undefined1 *)(lVar1 + uVar51) = uVar17;
              *(undefined1 *)(lVar1 + uVar52) = uVar18;
              *(undefined1 *)(lVar1 + uVar53) = uVar19;
              *(undefined1 *)(lVar1 + uVar54) = uVar20;
              *(undefined1 *)(lVar1 + uVar55) = uVar21;
              *(undefined1 *)(lVar1 + uVar56) = uVar22;
              *(undefined1 *)(lVar1 + uVar58) = uVar23;
              *(undefined1 *)(lVar1 + uVar59) = uVar24;
              *(undefined1 *)(lVar1 + uVar60) = uVar25;
              *(undefined1 *)(lVar1 + uVar61) = uVar26;
              *(undefined1 *)(lVar1 + uVar62) = uVar27;
              *(undefined1 *)(lVar1 + uVar63) = uVar28;
              *(undefined1 *)(lVar1 + uVar64) = uVar29;
              *(undefined1 *)(lVar1 + uVar65) = uVar30;
              *(undefined1 *)(lVar1 + uVar66) = uVar31;
              *(undefined1 *)(lVar1 + uVar67) = uVar32;
              *(undefined1 *)(lVar1 + uVar68) = uVar33;
              *(undefined1 *)(lVar1 + uVar69) = uVar34;
              *(undefined1 *)(lVar1 + uVar70) = uVar35;
              *(undefined1 *)(lVar1 + uVar71) = uVar36;
              *(undefined1 *)(lVar1 + uVar72) = uVar37;
              *(undefined1 *)(lVar1 + uVar73) = uVar38;
              uVar79 = uVar79 + 0x20;
            } while (uVar85 != uVar79);
            if (param_5 == uVar85) {
              return;
            }
            uVar79 = uVar85;
            if ((param_5 & 0x10) == 0) goto code_r0x02064749;
          }
          uVar85 = param_5 & 0x7ffffffffffffff0;
          lVar84 = (ulong)(uVar75 + uVar82 + 0x6000 & 0xffff) + lVar41;
          do {
            uVar78 = lVar84 + uVar79;
            if ((uVar78 | uVar80) >> 0x20 == 0) {
              uVar78 = (uVar78 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar78 = uVar78 % uVar80;
            }
            uVar42 = lVar84 + uVar79 + 1;
            if ((uVar42 | uVar80) >> 0x20 == 0) {
              uVar42 = (uVar42 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar42 = uVar42 % uVar80;
            }
            uVar43 = lVar84 + uVar79 + 2;
            if ((uVar43 | uVar80) >> 0x20 == 0) {
              uVar43 = (uVar43 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar43 = uVar43 % uVar80;
            }
            uVar44 = lVar84 + uVar79 + 3;
            if ((uVar44 | uVar80) >> 0x20 == 0) {
              uVar44 = (uVar44 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar44 = uVar44 % uVar80;
            }
            uVar45 = lVar84 + uVar79 + 4;
            if ((uVar45 | uVar80) >> 0x20 == 0) {
              uVar45 = (uVar45 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar45 = uVar45 % uVar80;
            }
            uVar46 = lVar84 + uVar79 + 5;
            if ((uVar46 | uVar80) >> 0x20 == 0) {
              uVar46 = (uVar46 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar46 = uVar46 % uVar80;
            }
            uVar47 = lVar84 + uVar79 + 6;
            if ((uVar47 | uVar80) >> 0x20 == 0) {
              uVar47 = (uVar47 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar47 = uVar47 % uVar80;
            }
            uVar48 = lVar84 + uVar79 + 7;
            if ((uVar48 | uVar80) >> 0x20 == 0) {
              uVar48 = (uVar48 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar48 = uVar48 % uVar80;
            }
            uVar49 = lVar84 + uVar79 + 8;
            if ((uVar49 | uVar80) >> 0x20 == 0) {
              uVar49 = (uVar49 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar49 = uVar49 % uVar80;
            }
            uVar50 = lVar84 + uVar79 + 9;
            if ((uVar50 | uVar80) >> 0x20 == 0) {
              uVar50 = (uVar50 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar50 = uVar50 % uVar80;
            }
            uVar51 = lVar84 + uVar79 + 10;
            if ((uVar51 | uVar80) >> 0x20 == 0) {
              uVar51 = (uVar51 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar51 = uVar51 % uVar80;
            }
            uVar52 = lVar84 + uVar79 + 0xb;
            if ((uVar52 | uVar80) >> 0x20 == 0) {
              uVar52 = (uVar52 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar52 = uVar52 % uVar80;
            }
            uVar53 = lVar84 + uVar79 + 0xc;
            if ((uVar53 | uVar80) >> 0x20 == 0) {
              uVar53 = (uVar53 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar53 = uVar53 % uVar80;
            }
            uVar54 = lVar84 + uVar79 + 0xd;
            if ((uVar54 | uVar80) >> 0x20 == 0) {
              uVar54 = (uVar54 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar54 = uVar54 % uVar80;
            }
            uVar55 = lVar84 + uVar79 + 0xe;
            if ((uVar55 | uVar80) >> 0x20 == 0) {
              uVar55 = (uVar55 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar55 = uVar55 % uVar80;
            }
            uVar56 = lVar84 + uVar79 + 0xf;
            if ((uVar56 | uVar80) >> 0x20 == 0) {
              uVar56 = (uVar56 & 0xffffffff) % (uVar80 & 0xffffffff);
            }
            else {
              uVar56 = uVar56 % uVar80;
            }
            puVar2 = (undefined1 *)(param_4 + uVar79);
            uVar8 = puVar2[1];
            uVar9 = puVar2[2];
            uVar10 = puVar2[3];
            uVar11 = puVar2[4];
            uVar12 = puVar2[5];
            uVar13 = puVar2[6];
            uVar14 = puVar2[7];
            uVar15 = puVar2[8];
            uVar16 = puVar2[9];
            uVar17 = puVar2[10];
            uVar18 = puVar2[0xb];
            uVar19 = puVar2[0xc];
            uVar20 = puVar2[0xd];
            uVar21 = puVar2[0xe];
            uVar22 = puVar2[0xf];
            *(undefined1 *)(lVar1 + uVar78) = *puVar2;
            *(undefined1 *)(lVar1 + uVar42) = uVar8;
            *(undefined1 *)(lVar1 + uVar43) = uVar9;
            *(undefined1 *)(lVar1 + uVar44) = uVar10;
            *(undefined1 *)(lVar1 + uVar45) = uVar11;
            *(undefined1 *)(lVar1 + uVar46) = uVar12;
            *(undefined1 *)(lVar1 + uVar47) = uVar13;
            *(undefined1 *)(lVar1 + uVar48) = uVar14;
            *(undefined1 *)(lVar1 + uVar49) = uVar15;
            *(undefined1 *)(lVar1 + uVar50) = uVar16;
            *(undefined1 *)(lVar1 + uVar51) = uVar17;
            *(undefined1 *)(lVar1 + uVar52) = uVar18;
            *(undefined1 *)(lVar1 + uVar53) = uVar19;
            *(undefined1 *)(lVar1 + uVar54) = uVar20;
            *(undefined1 *)(lVar1 + uVar55) = uVar21;
            *(undefined1 *)(lVar1 + uVar56) = uVar22;
            uVar79 = uVar79 + 0x10;
          } while (uVar85 != uVar79);
          if (param_5 == uVar85) {
            return;
          }
        }
code_r0x02064749:
        do {
          uVar79 = lVar41 + (ulong)(uVar75 + uVar82 + 0x6000 & 0xffff) + uVar85;
          if ((uVar79 | uVar80) >> 0x20 == 0) {
            uVar79 = (uVar79 & 0xffffffff) % (uVar80 & 0xffffffff);
          }
          else {
            uVar79 = uVar79 % uVar80;
          }
          puVar2 = (undefined1 *)(param_4 + uVar85);
          uVar85 = uVar85 + 1;
          *(undefined1 *)(lVar1 + uVar79) = *puVar2;
        } while (param_5 != uVar85);
        return;
      }
    }
  }
  else {
LAB_020647a7:
    (*(code *)PTR_DAT_0415a238)(param_2,4,&UNK_040184e8);
code_r0x020647bc:
    psStack_40 = asStack_122;
    puStack_38 = PTR_DAT_0415c3f0;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_0039ec9f,&psStack_40,&UNK_04018608);
  }
  psStack_40 = asStack_122;
  puStack_38 = PTR_DAT_0415c3f0;
  (*(code *)PTR_DAT_0415a6f0)(&UNK_0039ec9f,&psStack_40,&UNK_04018638);
code_r0x0206482c:
  (*(code *)PTR_DAT_0415a238)();
  pcVar7 = (code *)swi(3);
  (*pcVar7)();
  return;
}

