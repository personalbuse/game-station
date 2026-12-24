
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_020d4190(ulong param_1)

{
  long lVar1;
  long lVar2;
  code *pcVar3;
  undefined8 uVar4;
  undefined8 uVar5;
  undefined8 uVar6;
  undefined8 uVar7;
  undefined8 uVar8;
  undefined8 uVar9;
  undefined8 uVar10;
  undefined8 uVar11;
  undefined8 uVar12;
  undefined8 uVar13;
  undefined8 uVar14;
  undefined8 uVar15;
  undefined8 uVar16;
  undefined8 uVar17;
  int iVar18;
  long lVar19;
  undefined8 *puVar20;
  undefined8 uVar21;
  long lVar22;
  ulong uVar23;
  long lVar24;
  ulong uVar25;
  ulong extraout_RDX;
  ulong uVar26;
  ulong uVar27;
  long lVar28;
  long lVar29;
  ulong uVar30;
  long lVar31;
  ulong uVar32;
  long lVar33;
  undefined8 *puVar34;
  long lStack_e0;
  
  uVar26 = *(ulong *)(param_1 + 0x4b3a8);
  if (0x1ffff < uVar26) {
    return;
  }
  uVar23 = 0x20000 - uVar26;
  if (*(long *)(param_1 + 0x4b398) - uVar26 < uVar23) goto LAB_020d474b;
  lVar2 = *(long *)(param_1 + 0x4b3a0);
  uVar23 = uVar26;
  do {
    if (uVar26 != 0x1ffff) {
      (*(code *)PTR_memset_0415a700)(lVar2 + uVar23,0,uVar26 ^ 0x1ffff);
      uVar23 = uVar23 + (uVar26 ^ 0x1ffff);
    }
    *(undefined1 *)(lVar2 + uVar23) = 0;
    lVar1 = uVar23 + 1;
    *(long *)(param_1 + 0x4b3a8) = lVar1;
    uVar30 = uVar23 - 0x2ff;
    lVar33 = lVar2 + 0x10f;
    lVar24 = lVar2 + 0x300;
    lVar28 = 0;
    lStack_e0 = 0;
    uVar26 = 0;
    lVar29 = lVar2;
    lVar31 = lVar1;
    while( true ) {
      uVar32 = 0x79ff;
      if (uVar30 < 0x79ff) {
        uVar32 = uVar30;
      }
      param_1 = lVar28 * 0x8000;
      uVar25 = (uVar23 - 0x2ff) + lVar28 * -0x8000;
      uVar27 = 0x79ff;
      if (uVar25 < 0x79ff) {
        uVar27 = uVar25;
      }
      if (uVar23 + 1 < param_1 + 0x8000) break;
      puVar34 = (undefined8 *)(param_1 + lVar2);
      iVar18 = (*(code *)PTR_bcmp_0415a280)(puVar34,&UNK_00c80fd9,0x8000);
      uVar5 = _UNK_0033d238;
      uVar4 = _UNK_0033d230;
      uVar21 = _UNK_0033d228;
      if (iVar18 == 0) {
        *puVar34 = _DAT_0033d220;
        puVar34[1] = uVar21;
        puVar34[2] = uVar4;
        puVar34[3] = uVar5;
        uVar27 = uVar27 + 1;
        puVar34[4] = 0x135f1a05ffffffff;
        puVar34[5] = 0;
        puVar34[6] = 0xffffffffffffffff;
        *(undefined2 *)(puVar34 + 7) = 0xffff;
        *(undefined4 *)((long)puVar34 + 0x3a) = 0x2566ff01;
        *(undefined2 *)((long)puVar34 + 0x3e) = 0xcd99;
        puVar34[8] = 0;
        puVar34[9] = 0;
        puVar34[10] = 0;
        puVar34[0xb] = 0;
        puVar34[0xc] = 0x135f1a05ffffffff;
        puVar34[0xd] = 0;
        puVar34[0xe] = 0xffffffffffffffff;
        *(undefined2 *)(puVar34 + 0xf) = 0xffff;
        *(undefined4 *)((long)puVar34 + 0x7a) = 0x2566ff01;
        *(undefined1 *)((long)puVar34 + 0x7e) = 0x99;
        *(undefined1 *)((long)puVar34 + 0x7f) = 0xcd;
        puVar34[0x10] = 0x135f1a05ffffffff;
        puVar34[0x11] = 0;
        *(undefined2 *)(puVar34 + 0x13) = 0xffff;
        puVar34[0x12] = 0xffffffffffffffff;
        *(undefined4 *)((long)puVar34 + 0x9a) = 0x2566ff01;
        *(undefined2 *)((long)puVar34 + 0x9e) = 0xcd99;
        puVar34[0x14] = 0;
        puVar34[0x15] = 0;
        puVar34[0x16] = 0;
        puVar34[0x17] = 0;
        puVar34[0x18] = 0x135f1a05ffffffff;
        puVar34[0x19] = 0;
        *(undefined2 *)(puVar34 + 0x1b) = 0xffff;
        puVar34[0x1a] = 0xffffffffffffffff;
        *(undefined4 *)((long)puVar34 + 0xda) = 0x2566ff01;
        *(undefined2 *)((long)puVar34 + 0xde) = 0xcd99;
        puVar34[0x1c] = 0;
        puVar34[0x1d] = 0;
        puVar34[0x1e] = 0;
        puVar34[0x1f] = 0;
        lVar19 = 0;
        do {
          param_1 = uVar26 + lVar19 + 0x10a;
          if (uVar23 < param_1) goto LAB_020d4737;
          *(undefined1 *)(lVar33 + -5 + lVar19) = 0;
          if (uVar23 <= param_1) {
LAB_020d47d1:
            lVar19 = uVar26 + lVar19 + 0x10b;
            (*(code *)PTR_DAT_0415a238)(lVar19,lVar1,&UNK_0401a7f0);
            goto LAB_020d47f0;
          }
          *(undefined1 *)(lVar33 + -4 + lVar19) = 3;
          param_1 = uVar26 + lVar19 + 0x10c;
          if (uVar23 < param_1) goto LAB_020d4737;
          *(undefined1 *)(lVar33 + -3 + lVar19) = 0;
          if (uVar23 <= param_1) {
LAB_020d47b2:
            lVar19 = (*(code *)PTR_DAT_0415a238)(uVar26 + lVar19 + 0x10d,lVar1,&UNK_0401a7f0);
            goto LAB_020d47d1;
          }
          *(undefined1 *)(lVar33 + -2 + lVar19) = 3;
          param_1 = uVar26 + lVar19 + 0x10e;
          if (uVar23 < param_1) goto LAB_020d4737;
          *(undefined1 *)(lVar33 + -1 + lVar19) = 0;
          if (uVar23 <= param_1) {
            lVar19 = (*(code *)PTR_DAT_0415a238)(uVar26 + lVar19 + 0x10f,lVar1,&UNK_0401a7f0);
            goto LAB_020d47b2;
          }
          *(undefined1 *)(lVar33 + lVar19) = 3;
          lVar19 = lVar19 + 6;
        } while (lVar19 != 0xf6);
        *(undefined1 *)((long)puVar34 + 0x101) = 0x71;
        puVar20 = (undefined8 *)(*(code *)PTR_DAT_0415a1f8)(0x100,1);
        if (puVar20 == (undefined8 *)0x0) {
          uVar21 = (*(code *)PTR_DAT_0415a1e8)(1,0x100);
          (*(code *)PTR_DAT_0415a198)(lVar33);
          func_0x03fdfb90(uVar21);
          pcVar3 = (code *)swi(3);
          (*pcVar3)();
          return;
        }
        uVar21 = puVar34[0x3d];
        uVar4 = puVar34[0x3e];
        uVar5 = puVar34[0x3f];
        puVar20[0x1c] = puVar34[0x3c];
        puVar20[0x1d] = uVar21;
        puVar20[0x1e] = uVar4;
        puVar20[0x1f] = uVar5;
        uVar21 = puVar34[0x39];
        uVar4 = puVar34[0x3a];
        uVar5 = puVar34[0x3b];
        puVar20[0x18] = puVar34[0x38];
        puVar20[0x19] = uVar21;
        puVar20[0x1a] = uVar4;
        puVar20[0x1b] = uVar5;
        uVar21 = puVar34[0x35];
        uVar4 = puVar34[0x36];
        uVar5 = puVar34[0x37];
        puVar20[0x14] = puVar34[0x34];
        puVar20[0x15] = uVar21;
        puVar20[0x16] = uVar4;
        puVar20[0x17] = uVar5;
        uVar21 = puVar34[0x31];
        uVar4 = puVar34[0x32];
        uVar5 = puVar34[0x33];
        puVar20[0x10] = puVar34[0x30];
        puVar20[0x11] = uVar21;
        puVar20[0x12] = uVar4;
        puVar20[0x13] = uVar5;
        uVar21 = puVar34[0x20];
        uVar4 = puVar34[0x21];
        uVar5 = puVar34[0x22];
        uVar6 = puVar34[0x23];
        uVar7 = puVar34[0x24];
        uVar8 = puVar34[0x25];
        uVar9 = puVar34[0x26];
        uVar10 = puVar34[0x27];
        uVar11 = puVar34[0x28];
        uVar12 = puVar34[0x29];
        uVar13 = puVar34[0x2a];
        uVar14 = puVar34[0x2b];
        uVar15 = puVar34[0x2d];
        uVar16 = puVar34[0x2e];
        uVar17 = puVar34[0x2f];
        puVar20[0xc] = puVar34[0x2c];
        puVar20[0xd] = uVar15;
        puVar20[0xe] = uVar16;
        puVar20[0xf] = uVar17;
        puVar20[8] = uVar11;
        puVar20[9] = uVar12;
        puVar20[10] = uVar13;
        puVar20[0xb] = uVar14;
        puVar20[4] = uVar7;
        puVar20[5] = uVar8;
        puVar20[6] = uVar9;
        puVar20[7] = uVar10;
        *puVar20 = uVar21;
        puVar20[1] = uVar4;
        puVar20[2] = uVar5;
        puVar20[3] = uVar6;
        puVar34[0x40] = puVar34[0x20];
        puVar34[0x41] = puVar34[0x21];
        puVar34[0x42] = puVar34[0x22];
        puVar34[0x43] = puVar34[0x23];
        puVar34[0x44] = puVar34[0x24];
        puVar34[0x45] = puVar34[0x25];
        puVar34[0x46] = puVar34[0x26];
        puVar34[0x47] = puVar34[0x27];
        *(undefined1 (*) [32])(puVar34 + 0x48) = *(undefined1 (*) [32])(puVar34 + 0x28);
        *(undefined1 (*) [32])(puVar34 + 0x4c) = *(undefined1 (*) [32])(puVar34 + 0x2c);
        puVar34[0x50] = puVar34[0x30];
        puVar34[0x51] = puVar34[0x31];
        puVar34[0x52] = puVar34[0x32];
        puVar34[0x53] = puVar34[0x33];
        puVar34[0x54] = puVar34[0x34];
        puVar34[0x55] = puVar34[0x35];
        puVar34[0x56] = puVar34[0x36];
        puVar34[0x57] = puVar34[0x37];
        puVar34[0x58] = puVar34[0x38];
        puVar34[0x59] = puVar34[0x39];
        puVar34[0x5a] = puVar34[0x3a];
        puVar34[0x5b] = puVar34[0x3b];
        puVar34[0x5c] = puVar34[0x3c];
        puVar34[0x5d] = puVar34[0x3d];
        puVar34[0x5e] = puVar34[0x3e];
        puVar34[0x5f] = puVar34[0x3f];
        lVar19 = 0x300;
        if (0x1f < uVar25) {
          uVar25 = (ulong)((uint)uVar27 & 0x1f);
          if ((uVar27 & 0x1f) == 0) {
            uVar25 = 0x20;
          }
          lVar19 = (uVar27 - uVar25) + 0x300;
          lVar22 = 0;
          do {
            *(undefined1 (*) [32])(lVar24 + lVar22) = ZEXT832(0) << 0x20;
            lVar22 = lVar22 + 0x20;
          } while ((uVar32 - uVar25) + 1 != lVar22);
        }
        do {
          if (lVar31 == lVar19) {
LAB_020d47f0:
            (*(code *)PTR_DAT_0415a238)(lVar19 - lStack_e0,lVar1,&UNK_0401a7c0);
                    /* WARNING: Does not return */
            pcVar3 = (code *)invalidInstructionException();
            (*pcVar3)();
          }
          *(undefined1 *)(lVar29 + lVar19) = 0;
          lVar19 = lVar19 + 1;
        } while (lVar19 != 32000);
        (*(code *)PTR_DAT_0415a198)(puVar20);
      }
      lVar28 = lVar28 + 1;
      lVar31 = lVar31 + -0x8000;
      uVar26 = uVar26 + 0x8000;
      lVar33 = lVar33 + 0x8000;
      lVar24 = lVar24 + 0x8000;
      uVar30 = uVar30 - 0x8000;
      lStack_e0 = lStack_e0 + -0x8000;
      lVar29 = lVar29 + 0x8000;
      if (lVar28 == 4) {
        return;
      }
    }
    (*(code *)PTR_DAT_0415a1e0)(param_1,param_1 + 0x8000,lVar1,&UNK_0401a808);
LAB_020d4737:
    (*(code *)PTR_DAT_0415a238)();
    uVar23 = extraout_RDX;
LAB_020d474b:
    func_0x02004500(param_1 + 0x4b398,uVar26,uVar23,1,1);
    uVar23 = *(ulong *)(param_1 + 0x4b3a8);
    lVar2 = *(long *)(param_1 + 0x4b3a0);
  } while( true );
}

