
void FUN_01e79220(long param_1,long *param_2,long param_3)

{
  long *plVar1;
  ushort uVar2;
  long lVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  code *pcVar7;
  int iVar8;
  ulong uVar9;
  long lVar10;
  ulong uVar11;
  ulong uVar12;
  long lVar13;
  long lVar14;
  bool bVar15;
  
  lVar3 = *(long *)(param_1 + 0x180);
  if (lVar3 != 0) {
    lVar10 = *(long *)(param_1 + 0x188);
    lVar4 = param_2[1];
    uVar5 = param_2[2];
    uVar2 = *(ushort *)(lVar3 + 0x1502);
    do {
      uVar11 = (ulong)uVar2;
      if (uVar11 != 0) {
        lVar14 = 0;
        uVar12 = 0;
        do {
          uVar6 = *(ulong *)(lVar3 + 0x1408 + lVar14);
          uVar9 = uVar6;
          if (uVar5 < uVar6) {
            uVar9 = uVar5;
          }
          iVar8 = (*(code *)PTR_memcmp_0415b110)
                            (lVar4,*(undefined8 *)(lVar3 + 0x1400 + lVar14),uVar9);
          lVar13 = uVar5 - uVar6;
          if (iVar8 != 0) {
            lVar13 = (long)iVar8;
          }
          if ((char)((0 < lVar13) - (lVar13 < 0)) != '\x01') {
            uVar11 = uVar12;
            if (0 < lVar13 == lVar13 < 0) {
              lVar3 = *param_2;
              uVar11 = param_3 - 1;
              if (uVar11 < 4) {
                plVar1 = (long *)(param_1 + uVar11 * 0x18);
                if (*(long *)(param_1 + uVar11 * 0x18) != 0) {
                  (*(code *)PTR_DAT_0415a198)(plVar1[1]);
                }
                *plVar1 = lVar3;
                plVar1[1] = lVar4;
                plVar1[2] = uVar5;
                return;
              }
              (*(code *)PTR_DAT_0415a238)(uVar11,4,&UNK_04003e70);
                    /* WARNING: Does not return */
              pcVar7 = (code *)invalidInstructionException();
              (*pcVar7)();
            }
            break;
          }
          uVar12 = uVar12 + 1;
          lVar14 = lVar14 + 0x18;
        } while ((ulong)((uint)uVar2 * 8) * 3 != lVar14);
      }
      bVar15 = lVar10 == 0;
      lVar10 = lVar10 + -1;
      if (bVar15) break;
      lVar3 = *(long *)(lVar3 + 0x1508 + uVar11 * 8);
      uVar2 = *(ushort *)(lVar3 + 0x1502);
    } while( true );
  }
  (*(code *)PTR_DAT_0415deb8)(&UNK_0067d5f2,0x2b);
  if (*param_2 == 0) {
    return;
  }
  (*(code *)PTR_DAT_0415a198)(param_2[1]);
  return;
}

