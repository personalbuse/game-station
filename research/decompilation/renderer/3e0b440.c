
/* WARNING: Globals starting with '_' overlap smaller symbols at the same address */

void FUN_03f0b440(long param_1)

{
  long lVar1;
  undefined8 uStack_1f8;
  undefined8 uStack_1f0;
  undefined8 uStack_1e8;
  undefined8 uStack_1e0;
  undefined8 uStack_1d8;
  undefined8 uStack_1d0;
  undefined8 uStack_1c8;
  undefined8 uStack_1c0;
  undefined8 uStack_1b8;
  undefined1 uStack_1b0;
  undefined1 uStack_1af;
  undefined1 auStack_1ae [27];
  undefined1 uStack_193;
  undefined2 uStack_192;
  undefined1 auStack_190 [13];
  undefined1 uStack_183;
  undefined1 auStack_182 [15];
  undefined1 uStack_173;
  undefined2 uStack_172;
  undefined1 auStack_170 [13];
  undefined1 uStack_163;
  undefined1 auStack_162 [15];
  undefined1 uStack_153;
  undefined2 uStack_152;
  undefined1 auStack_150 [13];
  undefined1 uStack_143;
  undefined1 auStack_142 [15];
  undefined1 uStack_133;
  undefined2 uStack_132;
  undefined1 auStack_130 [13];
  undefined1 uStack_123;
  undefined1 auStack_122 [15];
  undefined1 uStack_113;
  undefined2 uStack_112;
  undefined1 auStack_110 [13];
  undefined1 uStack_103;
  undefined1 auStack_102 [15];
  undefined1 uStack_f3;
  undefined2 uStack_f2;
  undefined1 auStack_f0 [13];
  undefined1 uStack_e3;
  undefined1 auStack_e2 [15];
  undefined1 uStack_d3;
  undefined2 uStack_d2;
  undefined1 auStack_d0 [13];
  undefined1 uStack_c3;
  undefined1 auStack_c2 [15];
  undefined1 uStack_b3;
  undefined2 uStack_b2;
  undefined2 uStack_b0;
  undefined2 uStack_ae;
  undefined1 auStack_ac [28];
  undefined1 auStack_90 [32];
  undefined1 auStack_70 [32];
  undefined1 auStack_50 [24];
  undefined8 uStack_38;
  undefined1 auStack_30 [24];
  
  func_0x03fdfba0(param_1,0x41924d0,0x40050);
  if (_DAT_041d2530 != 0) {
    func_0x03fdfba0(param_1 + 0x40050,_DAT_041d2530,0x1000);
  }
  lVar1 = _DAT_041924c8;
  if (_DAT_041d2538 != 0) {
    func_0x03fdfba0(param_1 + 0x41050,_DAT_041d2538,
                    *(undefined8 *)(*(long *)(_DAT_041924c8 + 0x10) + 0x68));
  }
  auStack_50._0_12_ = ZEXT812(0);
  auStack_50._12_4_ = 0;
  auStack_1ae = ZEXT1027(auStack_50._2_10_);
  auStack_70 = ZEXT1632(auStack_50._0_16_);
  auStack_30 = ZEXT424(0);
  auStack_50._16_8_ = 0;
  uStack_38 = 0;
  auStack_90 = ZEXT1632(auStack_50._0_16_);
  auStack_ac = ZEXT828(auStack_50._4_8_);
  uStack_193 = 2;
  uStack_192 = 0;
  auStack_190 = SUB1613(ZEXT416(0) << 0x20,2);
  uStack_183 = 0;
  auStack_182 = SUB1615(ZEXT416(0) << 0x20,1);
  uStack_173 = 2;
  uStack_153 = 2;
  uStack_143 = 0;
  uStack_133 = 2;
  uStack_113 = 2;
  uStack_103 = 0;
  uStack_f3 = 2;
  uStack_d3 = 2;
  uStack_b3 = 2;
  uStack_ae = 0;
  uStack_b2 = 0;
  uStack_b0 = 0;
  uStack_1f8 = *(undefined8 *)(lVar1 + 0x58070);
  uStack_1f0 = *(undefined8 *)(lVar1 + 0x58078);
  uStack_1e8 = *(undefined8 *)(lVar1 + 0x58080);
  uStack_1e0 = *(undefined8 *)(lVar1 + 0x58088);
  uStack_1d8 = *(undefined8 *)(lVar1 + 0x58090);
  uStack_1d0 = *(undefined8 *)(lVar1 + 0x58098);
  uStack_1c8 = *(undefined8 *)(lVar1 + 0x580a0);
  uStack_1c0 = *(undefined8 *)(lVar1 + 0x580a8);
  uStack_1b8 = *(undefined8 *)(lVar1 + 0x580b0);
  uStack_1b0 = *(undefined1 *)(lVar1 + 0x580b8);
  uStack_1af = *(undefined1 *)(lVar1 + 0x580b9);
  uStack_172 = uStack_192;
  auStack_170 = auStack_190;
  uStack_163 = uStack_183;
  auStack_162 = auStack_182;
  uStack_152 = uStack_192;
  auStack_150 = auStack_190;
  auStack_142 = auStack_182;
  uStack_132 = uStack_192;
  auStack_130 = auStack_190;
  uStack_123 = uStack_143;
  auStack_122 = auStack_182;
  uStack_112 = uStack_192;
  auStack_110 = auStack_190;
  auStack_102 = auStack_182;
  uStack_f2 = uStack_192;
  auStack_f0 = auStack_190;
  uStack_e3 = uStack_103;
  auStack_e2 = auStack_182;
  uStack_d2 = uStack_192;
  auStack_d0 = auStack_190;
  uStack_c3 = uStack_103;
  auStack_c2 = auStack_182;
  func_0x03f9d810(lVar1 + 0x40,auStack_1ae + 2);
  func_0x03fdfba0(param_1 + *(long *)(*(long *)(_DAT_041924c8 + 0x10) + 0x68) + 0x41050,&uStack_1f8,
                  0x1e0);
  return;
}

