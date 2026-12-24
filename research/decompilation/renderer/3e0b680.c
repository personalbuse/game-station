
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0b680(long param_1,ulong param_2)

{
  undefined8 *puVar1;
  long lVar2;
  undefined8 uVar3;
  long lVar4;
  undefined8 in_stack_00000008;
  undefined8 in_stack_00000010;
  undefined8 in_stack_00000018;
  undefined8 in_stack_00000020;
  undefined8 in_stack_00000028;
  undefined8 in_stack_00000030;
  undefined8 in_stack_00000038;
  undefined8 in_stack_00000040;
  undefined8 in_stack_00000048;
  undefined1 auStack_1f8 [16];
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined1 uStack_1b0;
  undefined1 uStack_1af;
  undefined1 auStack_1ac [404];
  
  lVar4 = _DAT_041924c8;
  _DAT_041924b0 = in_stack_00000048;
  _DAT_04192490 = in_stack_00000028;
  uRam0000000004192498 = in_stack_00000030;
  uRam00000000041924a0 = in_stack_00000038;
  _DAT_041924a8 = in_stack_00000040;
  _DAT_04192470 = in_stack_00000008;
  uRam0000000004192478 = in_stack_00000010;
  _DAT_04192480 = in_stack_00000018;
  uRam0000000004192488 = in_stack_00000020;
  if (*(long *)(*(long *)(_DAT_041924c8 + 0x10) + 0x68) + 0x41230U <= param_2) {
    func_0x03fdfba0(0x41924d0,param_1,0x40050);
    if (_DAT_041d2530 != 0) {
      func_0x03fdfba0(_DAT_041d2530,param_1 + 0x40050,0x1000);
    }
    if (_DAT_041d2538 != 0) {
      func_0x03fdfba0(_DAT_041d2538,param_1 + 0x41050,
                      *(undefined8 *)(*(long *)(lVar4 + 0x10) + 0x68));
    }
    lVar2 = *(long *)(*(long *)(lVar4 + 0x10) + 0x68);
    func_0x03fdfba0(auStack_1f8,param_1 + lVar2 + 0x41050,0x1e0);
    puVar1 = (undefined8 *)(param_1 + 0x41050 + lVar2);
    uVar3 = puVar1[1];
    *(undefined8 *)(lVar4 + 0x58070) = *puVar1;
    *(undefined8 *)(lVar4 + 0x58078) = uVar3;
    *(undefined8 *)(lVar4 + 0x58080) = uStack_1e8;
    *(undefined8 *)(lVar4 + 0x58088) = uStack_1e0;
    *(undefined8 *)(lVar4 + 0x58090) = uStack_1d8;
    *(undefined8 *)(lVar4 + 0x58098) = uStack_1d0;
    *(undefined8 *)(lVar4 + 0x580a0) = uStack_1c8;
    *(undefined8 *)(lVar4 + 0x580a8) = uStack_1c0;
    *(undefined8 *)(lVar4 + 0x580b0) = uStack_1b8;
    *(undefined1 *)(lVar4 + 0x580b8) = uStack_1b0;
    *(undefined1 *)(lVar4 + 0x580b9) = uStack_1af;
    func_0x03f9d9c0(lVar4 + 0x40,auStack_1ac);
  }
  return;
}

