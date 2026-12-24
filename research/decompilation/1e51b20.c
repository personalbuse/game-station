
void FUN_01f51b20(long param_1,uint param_2,uint param_3,uint param_4)

{
  long *plVar1;
  code *pcVar2;
  long lVar3;
  long lVar4;
  ulong uVar5;
  ulong uVar6;
  ulong uVar7;
  undefined8 uVar8;
  long lVar9;
  uint uVar10;
  uint uVar11;
  ulong uVar13;
  ulong uVar14;
  bool bVar15;
  ulong uVar12;
  
  uVar11 = param_2 >> 2 & 0x3fff;
  uVar12 = (ulong)uVar11;
  if (uVar11 == 4) {
    uVar11 = *(uint *)(param_1 + 0x4af38) & 0xfffffff7;
    *(uint *)(param_1 + 0x4af38) = uVar11;
    if ((*(uint *)(param_1 + 0x4af3c) & uVar11) == 0) {
      *(byte *)(param_1 + 0x4a941) = *(byte *)(param_1 + 0x4a941) & 0xfb;
    }
    return;
  }
  if (0xd < uVar11) {
LAB_01f51fa6:
    (*(code *)PTR_DAT_0415a238)(uVar12,0xe,&UNK_0400d170);
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  uVar11 = *(uint *)(param_1 + 0x4af40 + uVar12 * 4);
  uVar10 = param_3 & param_4 | ~param_4 & uVar11;
  *(uint *)(param_1 + 0x4af40 + uVar12 * 4) = uVar10;
  if (6 < uVar12) goto LAB_01f51f81;
  uVar5 = *(ulong *)(param_1 + 0x4a920);
  switch(uVar12) {
  case 0:
  case 6:
    if ((*(long *)(param_1 + 0x4af80) != 0) !=
        ((*(ushort *)(param_1 + 0x4af58) & 0x3ff) != 0 && (*(byte *)(param_1 + 0x4af40) & 3) != 0))
    {
      func_0x01f53930(param_1,uVar5);
    }
    break;
  case 1:
    if (uVar11 != uVar10) {
      if (*(long *)(param_1 + 0xd30) != -1) {
        uVar5 = *(ulong *)(param_1 + 0xf78);
        if (uVar5 == 0) {
          uVar7 = 0;
          uVar13 = 0;
          lVar3 = 0;
        }
        else {
          uVar13 = *(ulong *)(param_1 + 0xf60);
          uVar7 = 0;
          if (uVar13 <= *(ulong *)(param_1 + 0xf70)) {
            uVar7 = uVar13;
          }
          uVar7 = *(ulong *)(param_1 + 0xf70) - uVar7;
          lVar3 = uVar5 - (uVar13 - uVar7);
          if (uVar5 < uVar13 - uVar7 || lVar3 == 0) {
            uVar13 = uVar5 + uVar7;
            lVar3 = 0;
          }
          else {
            lVar3 = lVar3 * 0x18;
          }
        }
        if (uVar7 != uVar13) {
          lVar9 = uVar7 * 0x18;
          do {
            if (-1 < *(long *)(*(long *)(param_1 + 0xf68) + lVar9)) goto LAB_01f51f81;
            lVar9 = lVar9 + 0x18;
          } while (uVar13 * 0x18 != lVar9);
        }
        if (lVar3 != 0) {
          lVar9 = 0;
          do {
            if (-1 < *(long *)(*(long *)(param_1 + 0xf68) + lVar9)) goto LAB_01f51f81;
            lVar9 = lVar9 + 0x18;
          } while (lVar3 != lVar9);
        }
      }
      lVar3 = *(long *)(param_1 + 0x4b488);
      if (lVar3 == 0) {
code_r0x01f51f99:
        (*(code *)PTR_DAT_0415a200)(&UNK_0400d188);
        goto LAB_01f51fa6;
      }
      uVar5 = *(ulong *)(lVar3 + 0x1c0);
      do {
        if ((uVar5 & 1) != 0) goto LAB_01f51f81;
        if (uVar5 == 0xfffffffffffffffe) {
          (*(code *)PTR_DAT_0415ac68)();
          goto code_r0x01f51f99;
        }
        LOCK();
        uVar13 = *(ulong *)(lVar3 + 0x1c0);
        bVar15 = uVar5 == uVar13;
        if (bVar15) {
          *(ulong *)(lVar3 + 0x1c0) = uVar5 + 2;
          uVar13 = uVar5;
        }
        UNLOCK();
        uVar5 = uVar13;
      } while (!bVar15);
      LOCK();
      plVar1 = (long *)(lVar3 + 0x88);
      lVar9 = *plVar1;
      *plVar1 = *plVar1 + 1;
      UNLOCK();
      lVar4 = func_0x0225c770(lVar3 + 0x80,lVar9);
      uVar5 = (ulong)((uint)lVar9 & 0x1f);
      *(undefined1 *)(lVar4 + 0x20 + uVar5) = 1;
      LOCK();
      *(ulong *)(lVar4 + 0x10) = *(ulong *)(lVar4 + 0x10) | 1L << uVar5;
      UNLOCK();
      uVar5 = *(ulong *)(lVar3 + 0x110);
      do {
        LOCK();
        uVar13 = *(ulong *)(lVar3 + 0x110);
        bVar15 = uVar5 == uVar13;
        if (bVar15) {
          *(ulong *)(lVar3 + 0x110) = uVar5 | 2;
          uVar13 = uVar5;
        }
        UNLOCK();
        uVar5 = uVar13;
      } while (!bVar15);
      if (uVar13 == 0) {
        lVar9 = *(long *)(lVar3 + 0x100);
        *(undefined8 *)(lVar3 + 0x100) = 0;
        LOCK();
        uVar8 = *(undefined8 *)(lVar3 + 0x110);
        *(undefined8 *)(lVar3 + 0x110) = 0;
        UNLOCK();
        if (lVar9 != 0) {
          (**(code **)(lVar9 + 8))(*(undefined8 *)(lVar3 + 0x108),uVar12,uVar10,uVar8);
        }
      }
    }
    break;
  case 3:
    if (((uVar11 ^ uVar10) & 0x3ff) == 0) break;
    if ((*(char *)(param_1 + 0x49ac0) == '\x01') && (*(ulong *)(param_1 + 0x49ab8) <= uVar5)) {
      uVar11 = *(uint *)(param_1 + 0x4af38) | 8;
      *(uint *)(param_1 + 0x4af38) = uVar11;
      uVar13 = *(ulong *)(param_1 + 0x4a938);
      if (((uint)uVar13 & 7) == 1) {
        uVar7 = *(ulong *)(param_1 + 0x4a940);
        if ((*(uint *)(param_1 + 0x4af3c) & uVar11) != 0) {
          uVar7 = uVar7 | 0x400;
          *(ulong *)(param_1 + 0x4a940) = uVar7;
        }
        if (((uint)uVar13 & (uint)uVar7 & 0xff00) != 0) {
          if (*(char *)(param_1 + 0x4af20) == '\0') {
            *(ulong *)(param_1 + 0x49a48) = uVar5;
            *(undefined1 *)(param_1 + 0x49a50) = 1;
            func_0x01ec0150();
          }
          else {
            uVar7 = (ulong)((uint)uVar7 & 0xff00);
            *(ulong *)(param_1 + 0x4a940) = uVar7;
            *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90);
            if ((*(byte *)(param_1 + 0x48d88) < 9) &&
               ((0x118U >> (*(byte *)(param_1 + 0x48d88) & 0x1f) & 1) != 0)) {
              *(ulong *)(param_1 + 0x4a940) = uVar7 | 0x80000000;
              *(long *)(param_1 + 0x4a948) = *(long *)(param_1 + 0x48d90) + -4;
            }
            *(ulong *)(param_1 + 0x4a938) = uVar13 + 2;
            uVar8 = 0xffffffffbfc00380;
            if ((uVar13 & 0x400000) == 0) {
              uVar8 = 0xffffffff80000180;
            }
            *(undefined8 *)(param_1 + 0x48d90) = uVar8;
            *(undefined1 *)(param_1 + 0x48d88) = 6;
            *(ulong *)(param_1 + 0x4a920) = uVar5 + 2;
          }
        }
      }
    }
    uVar13 = *(ulong *)(param_1 + 0x4af80);
    uVar14 = *(ulong *)(param_1 + 0x4af90) & uVar13;
    uVar11 = *(uint *)(param_1 + 0x4af4c) & 0x3fe;
    uVar6 = (ulong)uVar11;
    uVar7 = 0;
    if (1 < uVar6) {
      uVar7 = uVar6 - 2;
    }
    if ((*(uint *)(param_1 + 0x4af4c) & 0x3ff) != uVar11 || uVar14 != 1) {
      uVar7 = uVar6;
    }
    if (uVar14 + uVar7 < uVar13) {
      uVar7 = uVar7 * *(long *)(param_1 + 0x4af88);
      if ((uVar7 | uVar13) >> 0x20 == 0) {
        uVar6 = (uVar7 & 0xffffffff) / (uVar13 & 0xffffffff);
        uVar7 = (uVar7 & 0xffffffff) % (uVar13 & 0xffffffff);
      }
      else {
        uVar6 = uVar7 / uVar13;
        uVar7 = uVar7 % uVar13;
      }
      uVar7 = (*(long *)(param_1 + 0x4af88) - uVar6) + -1 + (ulong)(uVar7 == 0);
      uVar13 = 0;
      if (uVar7 <= *(ulong *)(param_1 + 0x49a08)) {
        uVar13 = *(ulong *)(param_1 + 0x49a08) - uVar7;
      }
      if (uVar13 < uVar5 + 1) goto code_r0x01f51f60;
      *(ulong *)(param_1 + 0x49ab8) = uVar13;
      *(undefined1 *)(param_1 + 0x49ac0) = 1;
    }
    else {
code_r0x01f51f60:
      *(undefined1 *)(param_1 + 0x49ac0) = 0;
    }
    func_0x01ec0150();
  }
LAB_01f51f81:
  (*(code *)PTR_DAT_0415f950)(uVar12,uVar10);
  return;
}

