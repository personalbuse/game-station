
void FUN_01e81420(long param_1,uint param_2,uint param_3,undefined8 param_4,undefined8 param_5,
                 undefined8 param_6)

{
  code *pcVar1;
  ulong uVar2;
  undefined1 uVar3;
  ulong uVar4;
  long lVar5;
  
  uVar2 = (ulong)(param_2 & 0x1fff);
  if (0x1ffc < uVar2) {
    (*(code *)PTR_DAT_0415a1e0)(uVar2,uVar2 + 4,0x2000,&UNK_04004218,param_5,param_6,uVar2);
    pcVar1 = (code *)swi(3);
    (*pcVar1)();
    return;
  }
  *(uint *)(param_1 + 0x1020 + uVar2) =
       CONCAT13((char)param_3,
                CONCAT12((char)(param_3 >> 8),
                         CONCAT11((char)(param_3 >> 0x10),(char)(param_3 >> 0x18))));
  if ((param_2 & 0x1000) == 0) {
    return;
  }
  if ((param_3 & 0xfe000000) == 0x4a000000) {
    uVar2 = (ulong)(param_3 & 0x3f);
    uVar3 = 1;
    lVar5 = 0x3e60;
  }
  else {
    uVar2 = (ulong)(param_3 >> 0x1a);
    lVar5 = 0x3c60;
    uVar3 = 0;
    switch(uVar2) {
    case 0:
      uVar2 = (ulong)(param_3 & 0x3f);
      lVar5 = 0x3a60;
      break;
    case 1:
      uVar2 = (ulong)(param_3 >> 0x10 & 0x1f);
      lVar5 = 0x4160;
      break;
    default:
      goto LAB_01e814e8;
    case 0x10:
      uVar2 = (ulong)(param_3 >> 0x15 & 0x1f);
      lVar5 = 0x4260;
      break;
    case 0x12:
      uVar2 = (ulong)(param_3 >> 0x15 & 0xf);
      lVar5 = 0x45e0;
      break;
    case 0x32:
      uVar2 = (ulong)(param_3 >> 0xb & 0x1f);
      lVar5 = 0x4360;
      break;
    case 0x3a:
      uVar2 = (ulong)(param_3 >> 0xb & 0x1f);
      lVar5 = 0x4460;
    }
    uVar3 = 0;
  }
LAB_01e814e8:
  uVar4 = (ulong)(param_2 & 0xffc);
  *(undefined8 *)(param_1 + 0x46f0 + uVar4 * 4) = *(undefined8 *)(lVar5 + param_1 + uVar2 * 8);
  *(uint *)(param_1 + 0x46f8 + uVar4 * 4) = param_3;
  *(undefined1 *)(param_1 + 0x46fc + uVar4 * 4) = uVar3;
  return;
}

