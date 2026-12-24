
void FUN_01e821c0(long param_1,ulong param_2,uint param_3)

{
  long lVar1;
  code *pcVar2;
  uint uVar3;
  ulong uVar4;
  ulong uVar5;
  long lVar6;
  long lVar7;
  uint uVar8;
  
  *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 8;
  if (0x1ff < param_2) {
    (*(code *)PTR_DAT_0415a238)(param_2,0x200,&UNK_04004308);
    pcVar2 = (code *)swi(3);
    (*pcVar2)();
    return;
  }
  lVar6 = param_2 * 0x68;
  lVar1 = param_1 + lVar6;
  *(undefined1 *)(param_1 + 0xb786 + lVar6) = 1;
  *(uint *)(param_1 + 0xb780 + lVar6) = param_3 & 0xfffff000;
  uVar8 = ((uint)*(ushort *)(param_1 + 0xb784 + lVar6) | param_3 & 0xfffff000) & 0x1ffffffc;
  uVar5 = (ulong)(uVar8 >> 0x10);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8,0x20);
  *(uint *)(param_1 + 0xb760 + lVar6) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  lVar7 = 0x48780;
  lVar6 = 0x48780;
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar6 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar6 = 0x48c80;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
    goto LAB_01e822a0;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x498d0;
    break;
  default:
    lVar6 = 0x48780;
    goto LAB_01e822a0;
  }
  uVar4 = (ulong)uVar3;
LAB_01e822a0:
  *(undefined8 *)(lVar1 + 0xb720) = *(undefined8 *)(lVar6 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 4,0x20);
  *(uint *)(lVar1 + 0xb764) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar7 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar7 = 0x48c80;
    break;
  default:
    goto LAB_01e82324;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x498d0;
  }
  uVar4 = (ulong)uVar3;
LAB_01e82324:
  *(undefined8 *)(lVar1 + 0xb728) = *(undefined8 *)(lVar7 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 8,0x20);
  *(uint *)(lVar1 + 0xb768) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  lVar7 = 0x48780;
  lVar6 = 0x48780;
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar6 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar6 = 0x48c80;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
    goto LAB_01e823b4;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x498d0;
    break;
  default:
    lVar6 = 0x48780;
    goto LAB_01e823b4;
  }
  uVar4 = (ulong)uVar3;
LAB_01e823b4:
  *(undefined8 *)(lVar1 + 0xb730) = *(undefined8 *)(lVar6 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 0xc,0x20);
  *(uint *)(lVar1 + 0xb76c) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar7 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar7 = 0x48c80;
    break;
  default:
    goto LAB_01e82439;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x498d0;
  }
  uVar4 = (ulong)uVar3;
LAB_01e82439:
  *(undefined8 *)(lVar1 + 0xb738) = *(undefined8 *)(lVar7 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 0x10,0x20);
  *(uint *)(lVar1 + 0xb770) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  lVar7 = 0x48780;
  lVar6 = 0x48780;
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar6 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar6 = 0x48c80;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
    goto LAB_01e824c9;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x498d0;
    break;
  default:
    lVar6 = 0x48780;
    goto LAB_01e824c9;
  }
  uVar4 = (ulong)uVar3;
LAB_01e824c9:
  *(undefined8 *)(lVar1 + 0xb740) = *(undefined8 *)(lVar6 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 0x14,0x20);
  *(uint *)(lVar1 + 0xb774) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar7 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar7 = 0x48c80;
    break;
  default:
    goto LAB_01e8254e;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x498d0;
  }
  uVar4 = (ulong)uVar3;
LAB_01e8254e:
  *(undefined8 *)(lVar1 + 0xb748) = *(undefined8 *)(lVar7 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 0x18,0x20);
  *(uint *)(lVar1 + 0xb778) = uVar3;
  uVar4 = (ulong)(uVar3 >> 0x1a);
  lVar7 = 0x48780;
  lVar6 = 0x48780;
  switch(uVar4) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar6 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar6 = 0x48c80;
    break;
  case 2:
  case 3:
  case 4:
  case 5:
  case 6:
  case 7:
  case 8:
  case 9:
  case 10:
  case 0xb:
  case 0xc:
  case 0xd:
  case 0xe:
  case 0xf:
    goto LAB_01e825de;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar6 = 0x498d0;
    break;
  default:
    lVar6 = 0x48780;
    goto LAB_01e825de;
  }
  uVar4 = (ulong)uVar3;
LAB_01e825de:
  *(undefined8 *)(lVar1 + 0xb750) = *(undefined8 *)(lVar6 + param_1 + uVar4 * 8);
  uVar3 = (**(code **)(param_1 + 0x28720 + uVar5 * 8))(param_1,uVar8 | 0x1c,0x20);
  *(uint *)(lVar1 + 0xb77c) = uVar3;
  uVar5 = (ulong)(uVar3 >> 0x1a);
  switch(uVar5) {
  case 0:
    uVar3 = uVar3 & 0x3f;
    lVar7 = 0x48980;
    break;
  case 1:
    uVar3 = uVar3 >> 0x10 & 0x1f;
    lVar7 = 0x48c80;
    break;
  default:
    goto LAB_01e82663;
  case 0x10:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x4aad8;
    break;
  case 0x11:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x48dc8;
    break;
  case 0x12:
    uVar3 = uVar3 >> 0x15 & 0x1f;
    lVar7 = 0x498d0;
  }
  uVar5 = (ulong)uVar3;
LAB_01e82663:
  *(undefined8 *)(lVar1 + 0xb758) = *(undefined8 *)(param_1 + lVar7 + uVar5 * 8);
  return;
}

