
void FUN_0212d9d0(long param_1,uint param_2)

{
  char cVar1;
  code *pcVar2;
  uint uVar3;
  uint uVar4;
  uint uVar5;
  char cVar6;
  
  *(long *)(param_1 + 0x46e0) = *(long *)(param_1 + 0x46e0) + 2;
  cVar1 = *(char *)(param_1 + 0x86f9);
  uVar4 = param_2 >> 0xb & 0x1f;
  cVar6 = cVar1;
  if (uVar4 < 8) {
    if (*(char *)(param_1 + 0x86f8) == '\0') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
    }
    if (uVar4 == 7) {
      uVar5 = *(uint *)(param_1 + 0x303c);
      if (uVar5 == 1) {
        *(undefined1 *)(param_1 + 0x86f9) = 1;
        cVar6 = '\x01';
      }
      *(undefined4 *)(param_1 + 0x303c) = 1;
    }
    else if (uVar4 == 4) {
      uVar5 = *(uint *)(param_1 + 0x3030);
      if ((*(int *)(param_1 + 0x870c) == 1) && (*(uint *)(param_1 + 0x8710) == (uVar5 & 0x7f80))) {
        *(undefined1 *)(param_1 + 0x86f9) = 1;
        cVar6 = '\x01';
      }
      *(undefined4 *)(param_1 + 0x870c) = 1;
      *(uint *)(param_1 + 0x8710) = uVar5 & 0x7f80;
    }
    else {
      uVar5 = *(uint *)(param_1 + 0x3020 + (ulong)uVar4 * 4);
    }
  }
  else {
    if (*(char *)(param_1 + 0x86f8) == '\0') {
      *(long *)(param_1 + 0x4a920) = *(long *)(param_1 + 0x4a920) + 0x14;
    }
    uVar3 = uVar4 + 0x3ffffff8 & 0x3fffffff;
    if (uVar3 == 2) {
      if (*(char *)(param_1 + 0x4b5c4) == '\0') {
        uVar5 = *(uint *)(param_1 + 0x4b598);
      }
      else {
        *(undefined1 *)(param_1 + 0x86f9) = 1;
        uVar5 = *(uint *)(param_1 + 0x4b598);
        cVar6 = '\x01';
      }
    }
    else if (uVar3 == 3) {
      uVar5 = *(uint *)(param_1 + 0x4b59c);
      uVar3 = uVar5 & 0x60;
      if (uVar3 == *(uint *)(param_1 + 0x4b5c0) && uVar3 != 0) {
        *(undefined1 *)(param_1 + 0x86f9) = 1;
        *(uint *)(param_1 + 0x4b5c0) = uVar3;
        cVar6 = '\x01';
      }
      else {
        *(uint *)(param_1 + 0x4b5c0) = uVar3;
      }
    }
    else {
      uVar5 = 0xffffff;
      if (uVar3 != 4) {
        if (0xf < uVar4) {
          (*(code *)PTR_DAT_0415a238)((ulong)uVar3,8,&UNK_0401e4e0);
          pcVar2 = (code *)swi(3);
          (*pcVar2)();
          return;
        }
        uVar5 = *(uint *)(param_1 + 0x4b590 + (ulong)uVar3 * 4);
      }
    }
  }
  *(uint *)(param_1 + 0x4560 + (ulong)(param_2 >> 0xe & 0x7c)) = uVar5;
  if ((((uVar4 != 7) && (cVar1 == '\0')) && (cVar6 != '\0')) &&
     (*(char *)(param_1 + 0x46ec) == '\0')) {
    *(uint *)(param_1 + 0x8700) = *(int *)(param_1 + 0x8700) + 0xffcU & 0xffc;
  }
  return;
}

