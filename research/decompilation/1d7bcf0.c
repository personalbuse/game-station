
void FUN_01e7bcf0(long param_1)

{
  ushort uVar1;
  ulong uVar2;
  code *pcVar3;
  int iVar4;
  long lVar5;
  long lVar6;
  undefined8 uVar7;
  long lVar8;
  ulong uVar9;
  long lVar10;
  long lVar11;
  undefined *puVar12;
  ulong uVar13;
  ulong uVar14;
  long lVar15;
  undefined1 auVar16 [16];
  int iStack_d4;
  int *piStack_b0;
  undefined *puStack_a8;
  long lStack_a0;
  long lStack_98;
  long lStack_90;
  long lStack_88;
  int iStack_80;
  undefined4 uStack_7c;
  long lStack_78;
  long lStack_70;
  long lStack_68;
  long lStack_60;
  ulong uStack_58;
  undefined8 uStack_50;
  undefined *puStack_48;
  long lStack_40;
  
  func_0x01dcc1b0(0x2000);
  lVar5 = (*(code *)PTR_DAT_0415f510)(0);
  *(long *)(param_1 + 0x4b550) = lVar5;
  if (lVar5 == 0) {
    uVar7 = (*(code *)PTR_DAT_0415a6f0)(&UNK_0067d63c,0x39,&UNK_04003ee8);
    if (CONCAT44(uStack_7c,iStack_80) != 0) {
      (*(code *)PTR_DAT_0415a198)();
    }
    func_0x03fdfb90(uVar7);
    pcVar3 = (code *)swi(3);
    (*pcVar3)();
    return;
  }
  lStack_98 = param_1 + 0x4b4b0;
  lStack_60 = param_1 + 0x4b008;
  lStack_90 = *(long *)(param_1 + 0x4b188);
  lStack_68 = *(long *)(param_1 + 0x4b190);
  lVar5 = 0;
  do {
    if ((*(long *)(param_1 + 0x4b128 + lVar5 * 0x18) != -1) &&
       (*(char *)(param_1 + 0x4b1a0 + lVar5) == '\x01')) {
      func_0x01e78c90(&iStack_80);
      lVar15 = lStack_78;
      if (lStack_70 == 0) {
        iStack_d4 = 0;
        lVar8 = CONCAT44(uStack_7c,iStack_80);
      }
      else {
        lVar8 = param_1 + 0x4b128 + lVar5 * 0x18;
        lVar10 = lStack_70 << 2;
        lVar11 = 0;
        do {
          iStack_d4 = *(int *)(lVar15 + lVar11);
          lVar6 = (*(code *)PTR_DAT_0415f488)();
          if (lVar6 != 0) {
            uVar7 = (*(code *)PTR_strlen_0415b328)(lVar6);
            (*(code *)PTR_DAT_0415aa20)(&piStack_b0,lVar6,uVar7);
            if ((char)piStack_b0 != '\0') {
              puStack_48 = puStack_a8;
              lStack_40 = lStack_a0;
              (*(code *)PTR_DAT_0415a318)
                        (&UNK_00458be1,0x2b,&puStack_48,&UNK_04003638,&UNK_04003ed0);
                    /* WARNING: Does not return */
              pcVar3 = (code *)invalidInstructionException();
              (*pcVar3)();
            }
            if ((((lStack_a0 == *(long *)(lVar8 + 0x10)) &&
                 (iVar4 = (*(code *)PTR_bcmp_0415a280)(puStack_a8,*(undefined8 *)(lVar8 + 8)),
                 iVar4 == 0)) && (lVar6 = (*(code *)PTR_DAT_0415f4a0)(iStack_d4), lVar6 == 0)) &&
               (lVar6 = (*(code *)PTR_DAT_0415f4a8)(iStack_d4), lVar6 == 0)) goto LAB_01e7be8f;
          }
          lVar11 = lVar11 + 4;
        } while (lVar10 != lVar11);
        iStack_d4 = 0;
LAB_01e7be8f:
        lVar8 = CONCAT44(uStack_7c,iStack_80);
      }
      if (lVar8 != 0) {
        (*(code *)PTR_DAT_0415a198)(lVar15);
      }
      if ((iStack_d4 != 0) && (lStack_90 != 0)) {
        uStack_50 = *(undefined8 *)(lStack_60 + 8 + lVar5 * 0x18);
        uVar2 = *(ulong *)(lStack_60 + 0x10 + lVar5 * 0x18);
        uVar1 = *(ushort *)(lStack_90 + 0x1502);
        lVar15 = lStack_90;
        lVar8 = lStack_68;
        do {
          uVar14 = (ulong)uVar1;
          lVar10 = lVar8;
          if (uVar14 != 0) {
            lVar11 = 0;
            lVar6 = 0;
            uVar13 = 0;
            lStack_88 = lVar8;
            uStack_58 = uVar14;
            do {
              uVar14 = *(ulong *)(lVar15 + 0x1408 + lVar6);
              uVar9 = uVar14;
              if (uVar2 < uVar14) {
                uVar9 = uVar2;
              }
              iVar4 = (*(code *)PTR_memcmp_0415b110)
                                (uStack_50,*(undefined8 *)(lVar15 + 0x1400 + lVar6),uVar9);
              lVar8 = uVar2 - uVar14;
              if (iVar4 != 0) {
                lVar8 = (long)iVar4;
              }
              lVar10 = lStack_88;
              if ((char)((0 < lVar8) - (lVar8 < 0)) != '\x01') {
                uVar14 = uVar13;
                if (0 < lVar8 == lVar8 < 0) {
                  if (*(char *)(lVar15 + 0x1cc + lVar11) == '\0') {
                    lVar8 = (*(code *)PTR_DAT_0415f4d0)(iStack_d4);
                    lVar15 = lStack_98;
                    if (lVar8 == 0) {
                      puVar12 = &UNK_003e717a;
                      goto LAB_01e7c090;
                    }
                    *(long *)(lStack_98 + 0x10 + lVar5 * 0x28) = lVar8;
                    auVar16 = (*(code *)PTR_DAT_0415f4c8)(iStack_d4);
                  }
                  else {
                    lVar8 = (*(code *)PTR_DAT_0415f4c0)(iStack_d4);
                    lVar15 = lStack_98;
                    if (lVar8 == 0) {
                      puVar12 = &UNK_00399b53;
LAB_01e7c090:
                      piStack_b0 = &iStack_80;
                      puStack_a8 = PTR_DAT_0415abe8;
                      iStack_80 = iStack_d4;
                      (*(code *)PTR_DAT_0415deb8)(puVar12,&piStack_b0);
                      goto LAB_01e7bda1;
                    }
                    *(long *)(lStack_98 + 0x18 + lVar5 * 0x28) = lVar8;
                    auVar16 = (*(code *)PTR_DAT_0415f4b8)(iStack_d4);
                  }
                  *(long *)(lVar15 + lVar5 * 0x28) = auVar16._0_8_;
                  *(long *)(lVar15 + 8 + lVar5 * 0x28) = auVar16._8_8_;
                  goto LAB_01e7bda1;
                }
                break;
              }
              uVar13 = uVar13 + 1;
              lVar6 = lVar6 + 0x18;
              lVar11 = lVar11 + 0x1d0;
              uVar14 = uStack_58;
            } while ((ulong)((uint)uVar1 * 8) * 3 != lVar6);
          }
          lVar8 = lVar10 + -1;
          if (lVar10 == 0) break;
          lVar15 = *(long *)(lVar15 + 0x1508 + uVar14 * 8);
          uVar1 = *(ushort *)(lVar15 + 0x1502);
        } while( true );
      }
      (*(code *)PTR_DAT_0415deb8)(&UNK_0067d619,0x47);
    }
LAB_01e7bda1:
    lVar5 = lVar5 + 1;
    if (lVar5 == 4) {
      return;
    }
  } while( true );
}

