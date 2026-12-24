
/* WARNING: Possible PIC construction at 0x02062268: Changing call to branch */
/* WARNING: Removing unreachable block (ram,0x0206226d) */

void FUN_02062070(long param_1,short **param_2,ulong param_3,undefined1 (*param_4) [32])

{
  char cVar1;
  ushort uVar2;
  long lVar3;
  code *pcVar4;
  byte bVar5;
  ulong uVar6;
  short sVar7;
  uint uVar8;
  uint uVar9;
  ulong uVar10;
  undefined1 uVar11;
  ulong uVar12;
  short sVar13;
  uint uVar14;
  undefined1 auVar15 [32];
  undefined1 in_ZMM0 [64];
  short sStack_1a;
  short *psStack_18;
  undefined *puStack_10;
  
  if (param_2 < (short **)0x4) {
    sVar7 = (short)((param_3 & 0xffff) >> 0xc);
    cVar1 = *(char *)(param_1 + 0xbea + (long)param_2 * 0x60);
    if (sVar7 == 8) {
      bVar5 = 0x84;
      if (cVar1 == '\0') {
        bVar5 = 0;
      }
      goto LAB_020620af;
    }
    if (cVar1 == '\0') {
LAB_020621c0:
      *param_4 = ZEXT1232(ZEXT812(0));
      return;
    }
    param_1 = param_1 + (long)param_2 * 0x60;
    if (sVar7 == 0xb) {
      cVar1 = *(char *)(param_1 + 0xbeb);
      bVar5 = cVar1 * '\x04' & 0xcU | *(byte *)(param_1 + 0xbd6) | 0x80;
      if (*(byte *)(param_1 + 0xbd6) == 0) {
        if (cVar1 == '\x02') {
          uVar11 = 1;
        }
        else {
          if (cVar1 != '\x01') goto LAB_020620af;
          uVar11 = 0;
        }
      }
      else {
        uVar11 = 2;
        if (cVar1 != '\x03') goto LAB_020620af;
      }
      *(undefined1 *)(param_1 + 0xbeb) = uVar11;
LAB_020620af:
      (*param_4)[0] = bVar5;
      (*param_4)[1] = bVar5;
      (*param_4)[2] = bVar5;
      (*param_4)[3] = bVar5;
      (*param_4)[4] = bVar5;
      (*param_4)[5] = bVar5;
      (*param_4)[6] = bVar5;
      (*param_4)[7] = bVar5;
      (*param_4)[8] = bVar5;
      (*param_4)[9] = bVar5;
      (*param_4)[10] = bVar5;
      (*param_4)[0xb] = bVar5;
      (*param_4)[0xc] = bVar5;
      (*param_4)[0xd] = bVar5;
      (*param_4)[0xe] = bVar5;
      (*param_4)[0xf] = bVar5;
      (*param_4)[0x10] = bVar5;
      (*param_4)[0x11] = bVar5;
      (*param_4)[0x12] = bVar5;
      (*param_4)[0x13] = bVar5;
      (*param_4)[0x14] = bVar5;
      (*param_4)[0x15] = bVar5;
      (*param_4)[0x16] = bVar5;
      (*param_4)[0x17] = bVar5;
      (*param_4)[0x18] = bVar5;
      (*param_4)[0x19] = bVar5;
      (*param_4)[0x1a] = bVar5;
      (*param_4)[0x1b] = bVar5;
      (*param_4)[0x1c] = bVar5;
      (*param_4)[0x1d] = bVar5;
      (*param_4)[0x1e] = bVar5;
      (*param_4)[0x1f] = bVar5;
      return;
    }
    if ((uint)(param_3 & 0xffff) < 0xc000) {
      psStack_18 = &sStack_1a;
      puStack_10 = PTR_DAT_0415c3f0;
      sStack_1a = sVar7;
      (*(code *)PTR_DAT_0415deb8)(&UNK_003e71a4,&psStack_18);
      return;
    }
    if (*(char *)(param_1 + 0xbd6) == '\0') goto LAB_020621c0;
    uVar6 = *(ulong *)(param_1 + 0xba0);
    if (uVar6 < 0x148) {
LAB_02062357:
      (*(code *)PTR_DAT_0415a6f0)(&UNK_00c7f871,0x2b,&UNK_040187a0);
    }
    else {
      lVar3 = *(long *)(param_1 + 0xb98);
      bVar5 = *(byte *)(lVar3 + 0x147);
      if (0x18 < bVar5 - 3) goto LAB_02062357;
      uVar14 = *(int *)(param_1 + 0xbe8) << 0xe;
      uVar8 = (uint)param_3 & 0x3fff;
      uVar9 = uVar8 | uVar14;
      sVar7 = (short)uVar9;
      auVar15 = in_ZMM0._0_32_;
      sVar13 = (short)uVar14;
      switch((uint)bVar5) {
      case 3:
        if (sVar13 == 0) {
          uVar12 = (ulong)(uVar8 | uVar14 & 0xffff);
        }
        else {
          if (sVar13 < 0) {
            if ((uVar9 & 0xe000) != 0xa000) {
              return;
            }
            if (*(char *)(param_1 + 0xbd7) != '\0') {
              uVar6 = 0;
              if (*(char *)(param_1 + 0xbd8) != '\0') {
                uVar6 = (ulong)*(ushort *)(param_1 + 0xbd4) << 0xd;
              }
              uVar6 = uVar9 + 0x6000 & 0xffff | uVar6;
              lVar3 = *(long *)(param_1 + 0xbb0);
              uVar12 = *(ulong *)(param_1 + 3000);
              if (uVar12 != 0) {
                uVar10 = uVar6;
                if (uVar12 <= uVar6) {
                  uVar10 = uVar6 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 1;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[1] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 2;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[2] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 3;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[3] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 4;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[4] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 5;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[5] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 6;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[6] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 7;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[7] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 8;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[8] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 9;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[9] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 10;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[10] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0xb;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0xb] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0xc;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0xc] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0xd;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0xd] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0xe;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0xe] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0xf;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0xf] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x10;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x10] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x11;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x11] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x12;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x12] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x13;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x13] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x14;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x14] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x15;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x15] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x16;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x16] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x17;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x17] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x18;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x18] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x19;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x19] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x1a;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x1a] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x1b;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x1b] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x1c;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x1c] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x1d;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x1d] = *(undefined1 *)(lVar3 + uVar10);
                uVar10 = uVar6 + 0x1e;
                if (uVar12 <= uVar10) {
                  uVar10 = uVar10 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x1e] = *(undefined1 *)(lVar3 + uVar10);
                uVar6 = uVar6 + 0x1f;
                if (uVar12 <= uVar6) {
                  uVar6 = uVar6 % (uVar12 & 0xffffffff);
                }
                (*param_4)[0x1f] = *(undefined1 *)(lVar3 + uVar6);
                return;
              }
              auVar15 = vpcmpeqd_avx2(auVar15,auVar15);
              *param_4 = auVar15;
              return;
            }
code_r0x02062346:
            auVar15 = vpcmpeqd_avx2(auVar15,auVar15);
            *param_4 = auVar15;
            return;
          }
          uVar12 = (ulong)uVar8 | (ulong)*(uint *)(param_1 + 0xbd0) << 0xe;
        }
        goto code_r0x02099190;
      default:
        goto LAB_02062357;
      case 0x10:
      case 0x13:
        if (sVar13 == 0) goto code_r0x0206225b;
        if (-1 < sVar13) goto code_r0x0206224b;
        sStack_1a = sVar7;
        if ((uVar9 & 0xe000) == 0xa000) {
          if (*(char *)(param_1 + 0xbd7) != '\0') {
            uVar2 = *(ushort *)(param_1 + 0xbd4);
            if ((ulong)uVar2 < 8) {
              uVar8 = (uint)uVar2 * 0x2000 + uVar9 + 0x6000 & 0xffff;
              goto code_r0x02062305;
            }
            if (bVar5 == 0x10 && uVar2 < 0xd) {
              uVar11 = *(undefined1 *)(param_1 + 0xbd6 + (ulong)uVar2);
              (*param_4)[0] = uVar11;
              (*param_4)[1] = uVar11;
              (*param_4)[2] = uVar11;
              (*param_4)[3] = uVar11;
              (*param_4)[4] = uVar11;
              (*param_4)[5] = uVar11;
              (*param_4)[6] = uVar11;
              (*param_4)[7] = uVar11;
              (*param_4)[8] = uVar11;
              (*param_4)[9] = uVar11;
              (*param_4)[10] = uVar11;
              (*param_4)[0xb] = uVar11;
              (*param_4)[0xc] = uVar11;
              (*param_4)[0xd] = uVar11;
              (*param_4)[0xe] = uVar11;
              (*param_4)[0xf] = uVar11;
              (*param_4)[0x10] = uVar11;
              (*param_4)[0x11] = uVar11;
              (*param_4)[0x12] = uVar11;
              (*param_4)[0x13] = uVar11;
              (*param_4)[0x14] = uVar11;
              (*param_4)[0x15] = uVar11;
              (*param_4)[0x16] = uVar11;
              (*param_4)[0x17] = uVar11;
              (*param_4)[0x18] = uVar11;
              (*param_4)[0x19] = uVar11;
              (*param_4)[0x1a] = uVar11;
              (*param_4)[0x1b] = uVar11;
              (*param_4)[0x1c] = uVar11;
              (*param_4)[0x1d] = uVar11;
              (*param_4)[0x1e] = uVar11;
              (*param_4)[0x1f] = uVar11;
              return;
            }
          }
          goto code_r0x02062346;
        }
        break;
      case 0x1b:
        if (sVar13 != 0) {
          if (sVar13 < 0) {
            sStack_1a = sVar7;
            if ((uVar9 & 0xe000) == 0xa000) {
              if (*(char *)(param_1 + 0xbd7) != '\0') {
                uVar8 = uVar9 + 0x6000 & 0xffff | (uint)*(ushort *)(param_1 + 0xbd4) << 0xd;
code_r0x02062305:
                sStack_1a = sVar7;
                func_0x02098e90(param_4,*(undefined8 *)(param_1 + 0xbb0),
                                *(undefined8 *)(param_1 + 3000),uVar8);
                return;
              }
              goto code_r0x02062346;
            }
            goto code_r0x020623b4;
          }
code_r0x0206224b:
          uVar12 = (ulong)uVar8 | (ulong)*(uint *)(param_1 + 0xbd0) << 0xe;
          goto code_r0x02099190;
        }
code_r0x0206225b:
        uVar12 = (ulong)(uVar8 | uVar14 & 0xffff);
code_r0x02099190:
        if ((uVar12 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar12 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar12 % uVar6;
        }
        (*param_4)[0] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 1;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[1] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 2;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[2] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 3;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[3] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 4;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[4] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 5;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[5] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 6;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[6] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 7;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[7] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 8;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[8] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 9;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[9] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 10;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[10] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0xb;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0xb] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0xc;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0xc] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0xd;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0xd] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0xe;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0xe] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0xf;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0xf] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x10;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x10] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x11;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x11] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x12;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x12] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x13;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x13] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x14;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x14] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x15;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x15] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x16;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x16] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x17;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x17] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x18;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x18] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x19;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x19] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x1a;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x1a] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x1b;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x1b] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x1c;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x1c] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x1d;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x1d] = *(undefined1 *)(lVar3 + uVar10);
        uVar10 = uVar12 + 0x1e;
        if ((uVar10 | uVar6) >> 0x20 == 0) {
          uVar10 = (uVar10 & 0xffffffff) % (uVar6 & 0xffffffff);
        }
        else {
          uVar10 = uVar10 % uVar6;
        }
        (*param_4)[0x1e] = *(undefined1 *)(lVar3 + uVar10);
        uVar12 = uVar12 + 0x1f;
        if ((uVar12 | uVar6) >> 0x20 != 0) {
          (*param_4)[0x1f] = *(undefined1 *)(lVar3 + uVar12 % uVar6);
          return;
        }
        (*param_4)[0x1f] = *(undefined1 *)(lVar3 + (uVar12 & 0xffffffff) % (uVar6 & 0xffffffff));
        return;
      }
    }
    psStack_18 = &sStack_1a;
    puStack_10 = PTR_DAT_0415c3f0;
    param_2 = &psStack_18;
    (*(code *)PTR_DAT_0415a6f0)(&UNK_003cba9e,param_2,&UNK_04018920);
  }
  (*(code *)PTR_DAT_0415a238)(param_2,4,&UNK_040184d0);
code_r0x020623b4:
  psStack_18 = &sStack_1a;
  puStack_10 = PTR_DAT_0415c3f0;
  (*(code *)PTR_DAT_0415a6f0)(&UNK_003cba9e,&psStack_18,&UNK_04018938);
  pcVar4 = (code *)swi(3);
  (*pcVar4)();
  return;
}

