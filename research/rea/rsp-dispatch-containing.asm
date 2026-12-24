
/var/lib/flatpak/app/io.github.gopher64.gopher64/x86_64/stable/c4b0905eca3ba4e065a7ddf2ad32535377f06fe1d0ae89f0d8327259561074ee/files/bin/gopher64:     file format elf64-x86-64


Disassembly of section .text:

00000000021d2aa0 <_ZSt15get_new_handlerv@@Base-0x1c1e468>:
 21d2aa0:	41 57                	push   %r15
 21d2aa2:	41 56                	push   %r14
 21d2aa4:	41 54                	push   %r12
 21d2aa6:	53                   	push   %rbx
 21d2aa7:	49 89 e3             	mov    %rsp,%r11
 21d2aaa:	49 81 eb 00 00 0c 00 	sub    $0xc0000,%r11
 21d2ab1:	48 81 ec 00 10 00 00 	sub    $0x1000,%rsp
 21d2ab8:	48 c7 04 24 00 00 00 00 	movq   $0x0,(%rsp)
 21d2ac0:	4c 39 dc             	cmp    %r11,%rsp
 21d2ac3:	75 ec                	jne    21d2ab1 <_ZSt15get_new_handlerv@@Base-0x1c1e457>
 21d2ac5:	48 81 ec 98 04 00 00 	sub    $0x498,%rsp
 21d2acc:	48 c7 84 24 08 2e 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x2e08(%rsp)
 21d2ad8:	85 ff                	test   %edi,%edi
 21d2ada:	74 0f                	je     21d2aeb <_ZSt15get_new_handlerv@@Base-0x1c1e41d>
 21d2adc:	48 8d bc 24 f8 30 00 00 	lea    0x30f8(%rsp),%rdi
 21d2ae4:	e8 67 3d af ff       	call   1cc6850 <_ZSt15get_new_handlerv@@Base-0x212a6b8>
 21d2ae9:	eb 0d                	jmp    21d2af8 <_ZSt15get_new_handlerv@@Base-0x1c1e410>
 21d2aeb:	48 8d bc 24 f8 30 00 00 	lea    0x30f8(%rsp),%rdi
 21d2af3:	e8 58 c6 02 00       	call   21ff150 <_ZSt15get_new_handlerv@@Base-0x1bf1db8>
 21d2af8:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d2afc:	c5 fe 7f 84 24 70 03 00 00 	vmovdqu %ymm0,0x370(%rsp)
 21d2b05:	c5 fe 7f 84 24 90 03 00 00 	vmovdqu %ymm0,0x390(%rsp)
 21d2b0e:	c5 fe 7f 84 24 b0 03 00 00 	vmovdqu %ymm0,0x3b0(%rsp)
 21d2b17:	c5 fe 7f 84 24 d0 03 00 00 	vmovdqu %ymm0,0x3d0(%rsp)
 21d2b20:	c5 fe 7f 84 24 f0 03 00 00 	vmovdqu %ymm0,0x3f0(%rsp)
 21d2b29:	c5 fe 7f 84 24 10 04 00 00 	vmovdqu %ymm0,0x410(%rsp)
 21d2b32:	c5 fe 7f 84 24 30 04 00 00 	vmovdqu %ymm0,0x430(%rsp)
 21d2b3b:	c5 fe 7f 84 24 50 04 00 00 	vmovdqu %ymm0,0x450(%rsp)
 21d2b44:	c5 fe 7f 84 24 d9 36 00 00 	vmovdqu %ymm0,0x36d9(%rsp)
 21d2b4d:	c5 fe 7f 84 24 c0 36 00 00 	vmovdqu %ymm0,0x36c0(%rsp)
 21d2b56:	c5 fe 7f 84 24 a0 36 00 00 	vmovdqu %ymm0,0x36a0(%rsp)
 21d2b5f:	c5 fe 7f 84 24 00 37 00 00 	vmovdqu %ymm0,0x3700(%rsp)
 21d2b68:	c5 fe 7f 84 24 20 37 00 00 	vmovdqu %ymm0,0x3720(%rsp)
 21d2b71:	c5 fe 7f 84 24 39 37 00 00 	vmovdqu %ymm0,0x3739(%rsp)
 21d2b7a:	c5 fe 7f 84 24 60 37 00 00 	vmovdqu %ymm0,0x3760(%rsp)
 21d2b83:	c5 fe 7f 84 24 80 37 00 00 	vmovdqu %ymm0,0x3780(%rsp)
 21d2b8c:	c5 fe 7f 84 24 99 37 00 00 	vmovdqu %ymm0,0x3799(%rsp)
 21d2b95:	c5 fe 7f 84 24 c0 37 00 00 	vmovdqu %ymm0,0x37c0(%rsp)
 21d2b9e:	c5 fe 7f 84 24 e0 37 00 00 	vmovdqu %ymm0,0x37e0(%rsp)
 21d2ba7:	c5 fe 7f 84 24 f9 37 00 00 	vmovdqu %ymm0,0x37f9(%rsp)
 21d2bb0:	c5 fe 7f 84 24 20 38 00 00 	vmovdqu %ymm0,0x3820(%rsp)
 21d2bb9:	c5 fe 7f 84 24 40 38 00 00 	vmovdqu %ymm0,0x3840(%rsp)
 21d2bc2:	c5 fe 7f 84 24 59 38 00 00 	vmovdqu %ymm0,0x3859(%rsp)
 21d2bcb:	c5 fe 7f 84 24 80 38 00 00 	vmovdqu %ymm0,0x3880(%rsp)
 21d2bd4:	c5 fe 7f 84 24 a0 38 00 00 	vmovdqu %ymm0,0x38a0(%rsp)
 21d2bdd:	c5 fe 7f 84 24 b9 38 00 00 	vmovdqu %ymm0,0x38b9(%rsp)
 21d2be6:	c5 fe 7f 84 24 19 39 00 00 	vmovdqu %ymm0,0x3919(%rsp)
 21d2bef:	c5 fe 7f 84 24 00 39 00 00 	vmovdqu %ymm0,0x3900(%rsp)
 21d2bf8:	c5 fe 7f 84 24 e0 38 00 00 	vmovdqu %ymm0,0x38e0(%rsp)
 21d2c01:	c5 fe 7f 84 24 40 39 00 00 	vmovdqu %ymm0,0x3940(%rsp)
 21d2c0a:	c5 fe 7f 84 24 60 39 00 00 	vmovdqu %ymm0,0x3960(%rsp)
 21d2c13:	c5 fe 7f 84 24 79 39 00 00 	vmovdqu %ymm0,0x3979(%rsp)
 21d2c1c:	c5 fe 7f 84 24 a0 39 00 00 	vmovdqu %ymm0,0x39a0(%rsp)
 21d2c25:	c5 fe 7f 84 24 c0 39 00 00 	vmovdqu %ymm0,0x39c0(%rsp)
 21d2c2e:	c5 fe 7f 84 24 d9 39 00 00 	vmovdqu %ymm0,0x39d9(%rsp)
 21d2c37:	c5 fe 7f 84 24 00 3a 00 00 	vmovdqu %ymm0,0x3a00(%rsp)
 21d2c40:	c5 fe 7f 84 24 20 3a 00 00 	vmovdqu %ymm0,0x3a20(%rsp)
 21d2c49:	c5 fe 7f 84 24 39 3a 00 00 	vmovdqu %ymm0,0x3a39(%rsp)
 21d2c52:	c5 fe 7f 84 24 60 3a 00 00 	vmovdqu %ymm0,0x3a60(%rsp)
 21d2c5b:	c5 fe 7f 84 24 80 3a 00 00 	vmovdqu %ymm0,0x3a80(%rsp)
 21d2c64:	c5 fe 7f 84 24 99 3a 00 00 	vmovdqu %ymm0,0x3a99(%rsp)
 21d2c6d:	c5 fe 7f 84 24 c0 3a 00 00 	vmovdqu %ymm0,0x3ac0(%rsp)
 21d2c76:	c5 fe 7f 84 24 e0 3a 00 00 	vmovdqu %ymm0,0x3ae0(%rsp)
 21d2c7f:	c5 fe 7f 84 24 f9 3a 00 00 	vmovdqu %ymm0,0x3af9(%rsp)
 21d2c88:	c5 fe 7f 84 24 59 3b 00 00 	vmovdqu %ymm0,0x3b59(%rsp)
 21d2c91:	c5 fe 7f 84 24 40 3b 00 00 	vmovdqu %ymm0,0x3b40(%rsp)
 21d2c9a:	c5 fe 7f 84 24 20 3b 00 00 	vmovdqu %ymm0,0x3b20(%rsp)
 21d2ca3:	c5 fe 7f 84 24 b9 3b 00 00 	vmovdqu %ymm0,0x3bb9(%rsp)
 21d2cac:	c5 fe 7f 84 24 a0 3b 00 00 	vmovdqu %ymm0,0x3ba0(%rsp)
 21d2cb5:	c5 fe 7f 84 24 80 3b 00 00 	vmovdqu %ymm0,0x3b80(%rsp)
 21d2cbe:	c5 fe 7f 84 24 19 3c 00 00 	vmovdqu %ymm0,0x3c19(%rsp)
 21d2cc7:	c5 fe 7f 84 24 00 3c 00 00 	vmovdqu %ymm0,0x3c00(%rsp)
 21d2cd0:	c5 fe 7f 84 24 e0 3b 00 00 	vmovdqu %ymm0,0x3be0(%rsp)
 21d2cd9:	c5 fe 7f 84 24 79 3c 00 00 	vmovdqu %ymm0,0x3c79(%rsp)
 21d2ce2:	c5 fe 7f 84 24 60 3c 00 00 	vmovdqu %ymm0,0x3c60(%rsp)
 21d2ceb:	c5 fe 7f 84 24 40 3c 00 00 	vmovdqu %ymm0,0x3c40(%rsp)
 21d2cf4:	c5 fe 7f 84 24 d9 3c 00 00 	vmovdqu %ymm0,0x3cd9(%rsp)
 21d2cfd:	c5 fe 7f 84 24 c0 3c 00 00 	vmovdqu %ymm0,0x3cc0(%rsp)
 21d2d06:	c5 fe 7f 84 24 a0 3c 00 00 	vmovdqu %ymm0,0x3ca0(%rsp)
 21d2d0f:	c5 fe 7f 84 24 00 3d 00 00 	vmovdqu %ymm0,0x3d00(%rsp)
 21d2d18:	c5 fe 7f 84 24 20 3d 00 00 	vmovdqu %ymm0,0x3d20(%rsp)
 21d2d21:	c5 fe 7f 84 24 39 3d 00 00 	vmovdqu %ymm0,0x3d39(%rsp)
 21d2d2a:	c5 fe 7f 84 24 99 3d 00 00 	vmovdqu %ymm0,0x3d99(%rsp)
 21d2d33:	c5 fe 7f 84 24 80 3d 00 00 	vmovdqu %ymm0,0x3d80(%rsp)
 21d2d3c:	c5 fe 7f 84 24 60 3d 00 00 	vmovdqu %ymm0,0x3d60(%rsp)
 21d2d45:	c5 fe 7f 84 24 f9 3d 00 00 	vmovdqu %ymm0,0x3df9(%rsp)
 21d2d4e:	c5 fe 7f 84 24 e0 3d 00 00 	vmovdqu %ymm0,0x3de0(%rsp)
 21d2d57:	c5 fe 7f 84 24 c0 3d 00 00 	vmovdqu %ymm0,0x3dc0(%rsp)
 21d2d60:	c5 fe 7f 84 24 59 3e 00 00 	vmovdqu %ymm0,0x3e59(%rsp)
 21d2d69:	c5 fe 7f 84 24 40 3e 00 00 	vmovdqu %ymm0,0x3e40(%rsp)
 21d2d72:	c5 fe 7f 84 24 20 3e 00 00 	vmovdqu %ymm0,0x3e20(%rsp)
 21d2d7b:	c5 fe 7f 84 24 b9 3e 00 00 	vmovdqu %ymm0,0x3eb9(%rsp)
 21d2d84:	c5 fe 7f 84 24 a0 3e 00 00 	vmovdqu %ymm0,0x3ea0(%rsp)
 21d2d8d:	c5 fe 7f 84 24 80 3e 00 00 	vmovdqu %ymm0,0x3e80(%rsp)
 21d2d96:	c5 fe 7f 84 24 19 3f 00 00 	vmovdqu %ymm0,0x3f19(%rsp)
 21d2d9f:	c5 fe 7f 84 24 00 3f 00 00 	vmovdqu %ymm0,0x3f00(%rsp)
 21d2da8:	c5 fe 7f 84 24 e0 3e 00 00 	vmovdqu %ymm0,0x3ee0(%rsp)
 21d2db1:	c5 fe 7f 84 24 79 3f 00 00 	vmovdqu %ymm0,0x3f79(%rsp)
 21d2dba:	c5 fe 7f 84 24 60 3f 00 00 	vmovdqu %ymm0,0x3f60(%rsp)
 21d2dc3:	c5 fe 7f 84 24 40 3f 00 00 	vmovdqu %ymm0,0x3f40(%rsp)
 21d2dcc:	c5 fe 7f 84 24 d9 3f 00 00 	vmovdqu %ymm0,0x3fd9(%rsp)
 21d2dd5:	c5 fe 7f 84 24 c0 3f 00 00 	vmovdqu %ymm0,0x3fc0(%rsp)
 21d2dde:	c5 fe 7f 84 24 a0 3f 00 00 	vmovdqu %ymm0,0x3fa0(%rsp)
 21d2de7:	c5 fe 7f 84 24 39 40 00 00 	vmovdqu %ymm0,0x4039(%rsp)
 21d2df0:	c5 fe 7f 84 24 20 40 00 00 	vmovdqu %ymm0,0x4020(%rsp)
 21d2df9:	c5 fe 7f 84 24 00 40 00 00 	vmovdqu %ymm0,0x4000(%rsp)
 21d2e02:	c5 fe 7f 84 24 99 40 00 00 	vmovdqu %ymm0,0x4099(%rsp)
 21d2e0b:	c5 fe 7f 84 24 80 40 00 00 	vmovdqu %ymm0,0x4080(%rsp)
 21d2e14:	c5 fe 7f 84 24 60 40 00 00 	vmovdqu %ymm0,0x4060(%rsp)
 21d2e1d:	c5 fe 7f 84 24 f9 40 00 00 	vmovdqu %ymm0,0x40f9(%rsp)
 21d2e26:	c5 fe 7f 84 24 e0 40 00 00 	vmovdqu %ymm0,0x40e0(%rsp)
 21d2e2f:	c5 fe 7f 84 24 c0 40 00 00 	vmovdqu %ymm0,0x40c0(%rsp)
 21d2e38:	c5 fe 7f 84 24 59 41 00 00 	vmovdqu %ymm0,0x4159(%rsp)
 21d2e41:	c5 fe 7f 84 24 40 41 00 00 	vmovdqu %ymm0,0x4140(%rsp)
 21d2e4a:	c5 fe 7f 84 24 20 41 00 00 	vmovdqu %ymm0,0x4120(%rsp)
 21d2e53:	c5 fe 7f 84 24 b9 41 00 00 	vmovdqu %ymm0,0x41b9(%rsp)
 21d2e5c:	c5 fe 7f 84 24 a0 41 00 00 	vmovdqu %ymm0,0x41a0(%rsp)
 21d2e65:	c5 fe 7f 84 24 80 41 00 00 	vmovdqu %ymm0,0x4180(%rsp)
 21d2e6e:	c5 fe 7f 84 24 19 42 00 00 	vmovdqu %ymm0,0x4219(%rsp)
 21d2e77:	c5 fe 7f 84 24 00 42 00 00 	vmovdqu %ymm0,0x4200(%rsp)
 21d2e80:	c5 fe 7f 84 24 e0 41 00 00 	vmovdqu %ymm0,0x41e0(%rsp)
 21d2e89:	c5 fe 7f 84 24 79 42 00 00 	vmovdqu %ymm0,0x4279(%rsp)
 21d2e92:	c5 fe 7f 84 24 60 42 00 00 	vmovdqu %ymm0,0x4260(%rsp)
 21d2e9b:	c5 fe 7f 84 24 40 42 00 00 	vmovdqu %ymm0,0x4240(%rsp)
 21d2ea4:	c5 fe 7f 84 24 90 29 00 00 	vmovdqu %ymm0,0x2990(%rsp)
 21d2ead:	c5 fe 7f 84 24 70 29 00 00 	vmovdqu %ymm0,0x2970(%rsp)
 21d2eb6:	c5 fe 7f 84 24 50 29 00 00 	vmovdqu %ymm0,0x2950(%rsp)
 21d2ebf:	c5 fe 7f 84 24 30 29 00 00 	vmovdqu %ymm0,0x2930(%rsp)
 21d2ec8:	c5 fe 7f 84 24 10 29 00 00 	vmovdqu %ymm0,0x2910(%rsp)
 21d2ed1:	c5 fe 7f 84 24 f0 28 00 00 	vmovdqu %ymm0,0x28f0(%rsp)
 21d2eda:	c5 fe 7f 84 24 d0 28 00 00 	vmovdqu %ymm0,0x28d0(%rsp)
 21d2ee3:	c5 fe 7f 84 24 b0 28 00 00 	vmovdqu %ymm0,0x28b0(%rsp)
 21d2eec:	c5 fe 7f 84 24 90 28 00 00 	vmovdqu %ymm0,0x2890(%rsp)
 21d2ef5:	c5 fe 7f 84 24 70 28 00 00 	vmovdqu %ymm0,0x2870(%rsp)
 21d2efe:	c5 fe 7f 84 24 50 28 00 00 	vmovdqu %ymm0,0x2850(%rsp)
 21d2f07:	c5 fe 7f 84 24 30 28 00 00 	vmovdqu %ymm0,0x2830(%rsp)
 21d2f10:	c5 fe 7f 84 24 10 28 00 00 	vmovdqu %ymm0,0x2810(%rsp)
 21d2f19:	c5 fe 7f 84 24 f0 27 00 00 	vmovdqu %ymm0,0x27f0(%rsp)
 21d2f22:	c5 fe 7f 84 24 d0 27 00 00 	vmovdqu %ymm0,0x27d0(%rsp)
 21d2f2b:	c5 fe 7f 84 24 b0 27 00 00 	vmovdqu %ymm0,0x27b0(%rsp)
 21d2f34:	c5 fd 76 c0          	vpcmpeqd %ymm0,%ymm0,%ymm0
 21d2f38:	c5 fe 7f 84 24 ff 04 08 00 	vmovdqu %ymm0,0x804ff(%rsp)
 21d2f41:	c5 fe 7f 84 24 df 04 08 00 	vmovdqu %ymm0,0x804df(%rsp)
 21d2f4a:	c5 fe 7f 84 24 bf 04 08 00 	vmovdqu %ymm0,0x804bf(%rsp)
 21d2f53:	c5 fe 7f 84 24 9f 04 08 00 	vmovdqu %ymm0,0x8049f(%rsp)
 21d2f5c:	c5 fe 7f 84 24 f7 c4 06 00 	vmovdqu %ymm0,0x6c4f7(%rsp)
 21d2f65:	c5 fe 7f 84 24 d7 c4 06 00 	vmovdqu %ymm0,0x6c4d7(%rsp)
 21d2f6e:	c5 fe 7f 84 24 b7 c4 06 00 	vmovdqu %ymm0,0x6c4b7(%rsp)
 21d2f77:	c5 fe 7f 84 24 97 c4 06 00 	vmovdqu %ymm0,0x6c497(%rsp)
 21d2f80:	48 8d bc 24 b0 19 00 00 	lea    0x19b0(%rsp),%rdi
 21d2f88:	48 8d b4 24 a0 36 00 00 	lea    0x36a0(%rsp),%rsi
 21d2f90:	ba 00 0c 00 00       	mov    $0xc00,%edx
 21d2f95:	c5 f8 77             	vzeroupper
 21d2f98:	ff 15 c2 72 e8 01    	call   *0x1e872c2(%rip)        # 405a260 <__register_atfork@plt+0x179130>
 21d2f9e:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d2fa2:	c5 fe 7f 84 24 80 37 00 00 	vmovdqu %ymm0,0x3780(%rsp)
 21d2fab:	c5 fe 7f 84 24 60 37 00 00 	vmovdqu %ymm0,0x3760(%rsp)
 21d2fb4:	c5 fe 7f 84 24 40 37 00 00 	vmovdqu %ymm0,0x3740(%rsp)
 21d2fbd:	c5 fe 7f 84 24 20 37 00 00 	vmovdqu %ymm0,0x3720(%rsp)
 21d2fc6:	c5 fe 7f 84 24 00 37 00 00 	vmovdqu %ymm0,0x3700(%rsp)
 21d2fcf:	c5 fe 7f 84 24 e0 36 00 00 	vmovdqu %ymm0,0x36e0(%rsp)
 21d2fd8:	c5 fe 7f 84 24 c0 36 00 00 	vmovdqu %ymm0,0x36c0(%rsp)
 21d2fe1:	c5 fe 7f 84 24 a0 36 00 00 	vmovdqu %ymm0,0x36a0(%rsp)
 21d2fea:	c5 d0 57 ed          	vxorps %xmm5,%xmm5,%xmm5
 21d2fee:	c4 e2 7d 19 25 d9 ad e8 01 	vbroadcastsd 0x1e8add9(%rip),%ymm4        # 405ddd0 <__register_atfork@plt+0x17cca0>
 21d2ff7:	c5 fc 11 a4 24 b0 25 00 00 	vmovups %ymm4,0x25b0(%rsp)
 21d3000:	c5 fc 11 a4 24 d0 25 00 00 	vmovups %ymm4,0x25d0(%rsp)
 21d3009:	c5 fc 11 a4 24 f0 25 00 00 	vmovups %ymm4,0x25f0(%rsp)
 21d3012:	c5 fc 11 a4 24 10 26 00 00 	vmovups %ymm4,0x2610(%rsp)
 21d301b:	c5 fc 11 a4 24 30 26 00 00 	vmovups %ymm4,0x2630(%rsp)
 21d3024:	c5 fc 11 a4 24 50 26 00 00 	vmovups %ymm4,0x2650(%rsp)
 21d302d:	c5 fc 11 a4 24 70 26 00 00 	vmovups %ymm4,0x2670(%rsp)
 21d3036:	c5 fc 11 a4 24 90 26 00 00 	vmovups %ymm4,0x2690(%rsp)
 21d303f:	c5 fc 11 a4 24 b0 26 00 00 	vmovups %ymm4,0x26b0(%rsp)
 21d3048:	c5 fc 11 a4 24 d0 26 00 00 	vmovups %ymm4,0x26d0(%rsp)
 21d3051:	c5 fc 11 a4 24 f0 26 00 00 	vmovups %ymm4,0x26f0(%rsp)
 21d305a:	c5 fc 11 a4 24 10 27 00 00 	vmovups %ymm4,0x2710(%rsp)
 21d3063:	c5 fc 11 a4 24 30 27 00 00 	vmovups %ymm4,0x2730(%rsp)
 21d306c:	c5 fc 11 a4 24 50 27 00 00 	vmovups %ymm4,0x2750(%rsp)
 21d3075:	c5 fc 11 a4 24 70 27 00 00 	vmovups %ymm4,0x2770(%rsp)
 21d307e:	c5 fc 11 a4 24 90 27 00 00 	vmovups %ymm4,0x2790(%rsp)
 21d3087:	c5 fc 11 a4 24 b0 29 00 00 	vmovups %ymm4,0x29b0(%rsp)
 21d3090:	c5 fc 11 a4 24 d0 29 00 00 	vmovups %ymm4,0x29d0(%rsp)
 21d3099:	c5 fc 11 a4 24 f0 29 00 00 	vmovups %ymm4,0x29f0(%rsp)
 21d30a2:	c5 fc 11 a4 24 10 2a 00 00 	vmovups %ymm4,0x2a10(%rsp)
 21d30ab:	c5 fc 11 a4 24 30 2a 00 00 	vmovups %ymm4,0x2a30(%rsp)
 21d30b4:	c5 fc 11 a4 24 50 2a 00 00 	vmovups %ymm4,0x2a50(%rsp)
 21d30bd:	c5 fc 11 a4 24 70 2a 00 00 	vmovups %ymm4,0x2a70(%rsp)
 21d30c6:	c5 fc 11 a4 24 90 2a 00 00 	vmovups %ymm4,0x2a90(%rsp)
 21d30cf:	c5 fc 10 05 49 7e d5 01 	vmovups 0x1d57e49(%rip),%ymm0        # 3f2af20 <__register_atfork@plt+0x49df0>
 21d30d7:	c5 fc 11 84 24 b0 2a 00 00 	vmovups %ymm0,0x2ab0(%rsp)
 21d30e0:	c5 fc 11 84 24 d0 2a 00 00 	vmovups %ymm0,0x2ad0(%rsp)
 21d30e9:	48 c7 84 24 08 2b 00 00 00 00 00 00 	movq   $0x0,0x2b08(%rsp)
 21d30f5:	c6 84 24 10 2b 00 00 00 	movb   $0x0,0x2b10(%rsp)
 21d30fd:	48 c7 84 24 18 2b 00 00 00 00 00 00 	movq   $0x0,0x2b18(%rsp)
 21d3109:	c6 84 24 20 2b 00 00 00 	movb   $0x0,0x2b20(%rsp)
 21d3111:	48 c7 84 24 28 2b 00 00 00 00 00 00 	movq   $0x0,0x2b28(%rsp)
 21d311d:	c6 84 24 30 2b 00 00 00 	movb   $0x0,0x2b30(%rsp)
 21d3125:	48 c7 84 24 38 2b 00 00 00 00 00 00 	movq   $0x0,0x2b38(%rsp)
 21d3131:	c6 84 24 40 2b 00 00 00 	movb   $0x0,0x2b40(%rsp)
 21d3139:	48 c7 84 24 48 2b 00 00 00 00 00 00 	movq   $0x0,0x2b48(%rsp)
 21d3145:	c6 84 24 50 2b 00 00 00 	movb   $0x0,0x2b50(%rsp)
 21d314d:	48 c7 84 24 58 2b 00 00 00 00 00 00 	movq   $0x0,0x2b58(%rsp)
 21d3159:	c6 84 24 60 2b 00 00 00 	movb   $0x0,0x2b60(%rsp)
 21d3161:	48 c7 84 24 68 2b 00 00 00 00 00 00 	movq   $0x0,0x2b68(%rsp)
 21d316d:	c6 84 24 70 2b 00 00 00 	movb   $0x0,0x2b70(%rsp)
 21d3175:	48 c7 84 24 78 2b 00 00 00 00 00 00 	movq   $0x0,0x2b78(%rsp)
 21d3181:	c6 84 24 80 2b 00 00 00 	movb   $0x0,0x2b80(%rsp)
 21d3189:	48 c7 84 24 88 2b 00 00 00 00 00 00 	movq   $0x0,0x2b88(%rsp)
 21d3195:	c6 84 24 90 2b 00 00 00 	movb   $0x0,0x2b90(%rsp)
 21d319d:	48 c7 84 24 98 2b 00 00 00 00 00 00 	movq   $0x0,0x2b98(%rsp)
 21d31a9:	c6 84 24 a0 2b 00 00 00 	movb   $0x0,0x2ba0(%rsp)
 21d31b1:	48 c7 84 24 a8 2b 00 00 00 00 00 00 	movq   $0x0,0x2ba8(%rsp)
 21d31bd:	c6 84 24 b0 2b 00 00 00 	movb   $0x0,0x2bb0(%rsp)
 21d31c5:	48 c7 84 24 b8 2b 00 00 00 00 00 00 	movq   $0x0,0x2bb8(%rsp)
 21d31d1:	c6 84 24 c0 2b 00 00 00 	movb   $0x0,0x2bc0(%rsp)
 21d31d9:	48 c7 84 24 c8 2b 00 00 00 00 00 00 	movq   $0x0,0x2bc8(%rsp)
 21d31e5:	c6 84 24 d0 2b 00 00 00 	movb   $0x0,0x2bd0(%rsp)
 21d31ed:	48 c7 84 24 d8 2b 00 00 00 00 00 00 	movq   $0x0,0x2bd8(%rsp)
 21d31f9:	c6 84 24 e0 2b 00 00 00 	movb   $0x0,0x2be0(%rsp)
 21d3201:	48 c7 84 24 e8 2b 00 00 00 00 00 00 	movq   $0x0,0x2be8(%rsp)
 21d320d:	c6 84 24 f0 2b 00 00 00 	movb   $0x0,0x2bf0(%rsp)
 21d3215:	c5 f8 57 c0          	vxorps %xmm0,%xmm0,%xmm0
 21d3219:	c5 f8 11 84 24 f0 2a 00 00 	vmovups %xmm0,0x2af0(%rsp)
 21d3222:	c6 84 24 00 2b 00 00 00 	movb   $0x0,0x2b00(%rsp)
 21d322a:	c5 fc 10 84 24 98 04 08 00 	vmovups 0x80498(%rsp),%ymm0
 21d3233:	c5 fc 10 8c 24 b8 04 08 00 	vmovups 0x804b8(%rsp),%ymm1
 21d323c:	c5 fc 10 94 24 d8 04 08 00 	vmovups 0x804d8(%rsp),%ymm2
 21d3245:	c5 fc 10 9c 24 f8 04 08 00 	vmovups 0x804f8(%rsp),%ymm3
 21d324e:	c5 fc 11 84 24 f1 2b 00 00 	vmovups %ymm0,0x2bf1(%rsp)
 21d3257:	c5 fc 11 8c 24 11 2c 00 00 	vmovups %ymm1,0x2c11(%rsp)
 21d3260:	c5 fc 11 94 24 31 2c 00 00 	vmovups %ymm2,0x2c31(%rsp)
 21d3269:	c5 fc 11 9c 24 51 2c 00 00 	vmovups %ymm3,0x2c51(%rsp)
 21d3272:	48 8b 84 24 17 05 08 00 	mov    0x80517(%rsp),%rax
 21d327a:	48 89 84 24 70 2c 00 00 	mov    %rax,0x2c70(%rsp)
 21d3282:	48 c7 84 24 78 2c 00 00 00 00 00 00 	movq   $0x0,0x2c78(%rsp)
 21d328e:	c6 84 24 80 2c 00 00 00 	movb   $0x0,0x2c80(%rsp)
 21d3296:	48 c7 84 24 88 2c 00 00 00 00 00 00 	movq   $0x0,0x2c88(%rsp)
 21d32a2:	c6 84 24 90 2c 00 00 00 	movb   $0x0,0x2c90(%rsp)
 21d32aa:	48 c7 84 24 98 2c 00 00 00 00 00 00 	movq   $0x0,0x2c98(%rsp)
 21d32b6:	c6 84 24 a0 2c 00 00 00 	movb   $0x0,0x2ca0(%rsp)
 21d32be:	48 c7 84 24 a8 2c 00 00 00 00 00 00 	movq   $0x0,0x2ca8(%rsp)
 21d32ca:	c6 84 24 b0 2c 00 00 00 	movb   $0x0,0x2cb0(%rsp)
 21d32d2:	48 c7 84 24 b8 2c 00 00 00 00 00 00 	movq   $0x0,0x2cb8(%rsp)
 21d32de:	c6 84 24 c0 2c 00 00 00 	movb   $0x0,0x2cc0(%rsp)
 21d32e6:	48 c7 84 24 c8 2c 00 00 00 00 00 00 	movq   $0x0,0x2cc8(%rsp)
 21d32f2:	c6 84 24 d0 2c 00 00 00 	movb   $0x0,0x2cd0(%rsp)
 21d32fa:	48 c7 84 24 d8 2c 00 00 00 00 00 00 	movq   $0x0,0x2cd8(%rsp)
 21d3306:	c6 84 24 e0 2c 00 00 00 	movb   $0x0,0x2ce0(%rsp)
 21d330e:	48 c7 84 24 e8 2c 00 00 00 00 00 00 	movq   $0x0,0x2ce8(%rsp)
 21d331a:	c6 84 24 f0 2c 00 00 00 	movb   $0x0,0x2cf0(%rsp)
 21d3322:	48 c7 84 24 f8 2c 00 00 00 00 00 00 	movq   $0x0,0x2cf8(%rsp)
 21d332e:	c6 84 24 00 2d 00 00 00 	movb   $0x0,0x2d00(%rsp)
 21d3336:	48 c7 84 24 08 2d 00 00 00 00 00 00 	movq   $0x0,0x2d08(%rsp)
 21d3342:	c6 84 24 10 2d 00 00 00 	movb   $0x0,0x2d10(%rsp)
 21d334a:	48 c7 84 24 18 2d 00 00 00 00 00 00 	movq   $0x0,0x2d18(%rsp)
 21d3356:	c6 84 24 20 2d 00 00 00 	movb   $0x0,0x2d20(%rsp)
 21d335e:	48 c7 84 24 28 2d 00 00 00 00 00 00 	movq   $0x0,0x2d28(%rsp)
 21d336a:	c6 84 24 30 2d 00 00 00 	movb   $0x0,0x2d30(%rsp)
 21d3372:	48 c7 84 24 38 2d 00 00 00 00 00 00 	movq   $0x0,0x2d38(%rsp)
 21d337e:	c6 84 24 40 2d 00 00 00 	movb   $0x0,0x2d40(%rsp)
 21d3386:	48 c7 84 24 48 2d 00 00 00 00 00 00 	movq   $0x0,0x2d48(%rsp)
 21d3392:	c6 84 24 50 2d 00 00 00 	movb   $0x0,0x2d50(%rsp)
 21d339a:	48 c7 84 24 58 2d 00 00 00 00 00 00 	movq   $0x0,0x2d58(%rsp)
 21d33a6:	c6 84 24 60 2d 00 00 00 	movb   $0x0,0x2d60(%rsp)
 21d33ae:	48 c7 84 24 68 2d 00 00 00 00 00 00 	movq   $0x0,0x2d68(%rsp)
 21d33ba:	c6 84 24 70 2d 00 00 00 	movb   $0x0,0x2d70(%rsp)
 21d33c2:	48 8b 84 24 0f c5 06 00 	mov    0x6c50f(%rsp),%rax
 21d33ca:	48 89 84 24 f0 2d 00 00 	mov    %rax,0x2df0(%rsp)
 21d33d2:	c5 fc 10 84 24 90 c4 06 00 	vmovups 0x6c490(%rsp),%ymm0
 21d33db:	c5 fc 10 8c 24 b0 c4 06 00 	vmovups 0x6c4b0(%rsp),%ymm1
 21d33e4:	c5 fc 10 94 24 d0 c4 06 00 	vmovups 0x6c4d0(%rsp),%ymm2
 21d33ed:	c5 fc 10 9c 24 f0 c4 06 00 	vmovups 0x6c4f0(%rsp),%ymm3
 21d33f6:	c5 fc 11 9c 24 d1 2d 00 00 	vmovups %ymm3,0x2dd1(%rsp)
 21d33ff:	c5 fc 11 94 24 b1 2d 00 00 	vmovups %ymm2,0x2db1(%rsp)
 21d3408:	c5 fc 11 8c 24 91 2d 00 00 	vmovups %ymm1,0x2d91(%rsp)
 21d3411:	c5 fc 11 84 24 71 2d 00 00 	vmovups %ymm0,0x2d71(%rsp)
 21d341a:	c6 84 24 f8 2d 00 00 00 	movb   $0x0,0x2df8(%rsp)
 21d3422:	48 8d 05 07 b3 be ff 	lea    -0x414cf9(%rip),%rax        # 1dbe730 <_ZSt15get_new_handlerv@@Base-0x20327d8>
 21d3429:	c4 e1 f9 6e c0       	vmovq  %rax,%xmm0
 21d342e:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 21d3433:	c5 fe 7f 84 24 a0 0c 00 00 	vmovdqu %ymm0,0xca0(%rsp)
 21d343c:	c5 fe 7f 84 24 c0 0c 00 00 	vmovdqu %ymm0,0xcc0(%rsp)
 21d3445:	c5 fe 7f 84 24 e0 0c 00 00 	vmovdqu %ymm0,0xce0(%rsp)
 21d344e:	c5 fe 7f 84 24 00 0d 00 00 	vmovdqu %ymm0,0xd00(%rsp)
 21d3457:	c5 fe 7f 84 24 20 0d 00 00 	vmovdqu %ymm0,0xd20(%rsp)
 21d3460:	c5 fe 7f 84 24 40 0d 00 00 	vmovdqu %ymm0,0xd40(%rsp)
 21d3469:	c5 fe 7f 84 24 60 0d 00 00 	vmovdqu %ymm0,0xd60(%rsp)
 21d3472:	c5 fe 7f 84 24 80 0d 00 00 	vmovdqu %ymm0,0xd80(%rsp)
 21d347b:	c5 fe 7f 84 24 a0 0d 00 00 	vmovdqu %ymm0,0xda0(%rsp)
 21d3484:	c5 fe 7f 84 24 c0 0d 00 00 	vmovdqu %ymm0,0xdc0(%rsp)
 21d348d:	c5 fe 7f 84 24 e0 0d 00 00 	vmovdqu %ymm0,0xde0(%rsp)
 21d3496:	c5 fe 7f 84 24 00 0e 00 00 	vmovdqu %ymm0,0xe00(%rsp)
 21d349f:	c5 fe 7f 84 24 20 0e 00 00 	vmovdqu %ymm0,0xe20(%rsp)
 21d34a8:	c5 fe 7f 84 24 40 0e 00 00 	vmovdqu %ymm0,0xe40(%rsp)
 21d34b1:	c5 fe 7f 84 24 60 0e 00 00 	vmovdqu %ymm0,0xe60(%rsp)
 21d34ba:	c5 fe 7f 84 24 80 0e 00 00 	vmovdqu %ymm0,0xe80(%rsp)
 21d34c3:	c5 fe 7f 84 24 a0 0e 00 00 	vmovdqu %ymm0,0xea0(%rsp)
 21d34cc:	c5 fe 7f 84 24 c0 0e 00 00 	vmovdqu %ymm0,0xec0(%rsp)
 21d34d5:	c5 fe 7f 84 24 e0 0e 00 00 	vmovdqu %ymm0,0xee0(%rsp)
 21d34de:	c5 fe 7f 84 24 00 0f 00 00 	vmovdqu %ymm0,0xf00(%rsp)
 21d34e7:	c5 fe 7f 84 24 20 0f 00 00 	vmovdqu %ymm0,0xf20(%rsp)
 21d34f0:	c5 fe 7f 84 24 40 0f 00 00 	vmovdqu %ymm0,0xf40(%rsp)
 21d34f9:	c5 fe 7f 84 24 60 0f 00 00 	vmovdqu %ymm0,0xf60(%rsp)
 21d3502:	c5 fe 7f 84 24 80 0f 00 00 	vmovdqu %ymm0,0xf80(%rsp)
 21d350b:	c5 fe 7f 84 24 a0 0f 00 00 	vmovdqu %ymm0,0xfa0(%rsp)
 21d3514:	c5 fe 7f 84 24 c0 0f 00 00 	vmovdqu %ymm0,0xfc0(%rsp)
 21d351d:	c5 fe 7f 84 24 e0 0f 00 00 	vmovdqu %ymm0,0xfe0(%rsp)
 21d3526:	c5 fe 7f 84 24 00 10 00 00 	vmovdqu %ymm0,0x1000(%rsp)
 21d352f:	c5 fe 7f 84 24 20 10 00 00 	vmovdqu %ymm0,0x1020(%rsp)
 21d3538:	c5 fe 7f 84 24 40 10 00 00 	vmovdqu %ymm0,0x1040(%rsp)
 21d3541:	c5 fe 7f 84 24 60 10 00 00 	vmovdqu %ymm0,0x1060(%rsp)
 21d354a:	c5 fe 7f 84 24 80 10 00 00 	vmovdqu %ymm0,0x1080(%rsp)
 21d3553:	c5 fe 7f 84 24 a0 10 00 00 	vmovdqu %ymm0,0x10a0(%rsp)
 21d355c:	c5 fe 7f 84 24 c0 10 00 00 	vmovdqu %ymm0,0x10c0(%rsp)
 21d3565:	c5 fe 7f 84 24 e0 10 00 00 	vmovdqu %ymm0,0x10e0(%rsp)
 21d356e:	c5 fe 7f 84 24 00 11 00 00 	vmovdqu %ymm0,0x1100(%rsp)
 21d3577:	c5 fe 7f 84 24 20 11 00 00 	vmovdqu %ymm0,0x1120(%rsp)
 21d3580:	c5 fe 7f 84 24 40 11 00 00 	vmovdqu %ymm0,0x1140(%rsp)
 21d3589:	c5 fe 7f 84 24 60 11 00 00 	vmovdqu %ymm0,0x1160(%rsp)
 21d3592:	c5 fe 7f 84 24 80 11 00 00 	vmovdqu %ymm0,0x1180(%rsp)
 21d359b:	c5 fe 7f 84 24 a0 11 00 00 	vmovdqu %ymm0,0x11a0(%rsp)
 21d35a4:	c5 fe 7f 84 24 c0 11 00 00 	vmovdqu %ymm0,0x11c0(%rsp)
 21d35ad:	c5 fe 7f 84 24 e0 11 00 00 	vmovdqu %ymm0,0x11e0(%rsp)
 21d35b6:	c5 fe 7f 84 24 00 12 00 00 	vmovdqu %ymm0,0x1200(%rsp)
 21d35bf:	c5 fe 7f 84 24 20 12 00 00 	vmovdqu %ymm0,0x1220(%rsp)
 21d35c8:	c5 fe 7f 84 24 40 12 00 00 	vmovdqu %ymm0,0x1240(%rsp)
 21d35d1:	c5 fe 7f 84 24 60 12 00 00 	vmovdqu %ymm0,0x1260(%rsp)
 21d35da:	c5 fe 7f 84 24 80 12 00 00 	vmovdqu %ymm0,0x1280(%rsp)
 21d35e3:	c5 fe 7f 84 24 a0 12 00 00 	vmovdqu %ymm0,0x12a0(%rsp)
 21d35ec:	c5 fe 7f 84 24 c0 12 00 00 	vmovdqu %ymm0,0x12c0(%rsp)
 21d35f5:	c5 fe 7f 84 24 e0 12 00 00 	vmovdqu %ymm0,0x12e0(%rsp)
 21d35fe:	c5 fe 7f 84 24 00 13 00 00 	vmovdqu %ymm0,0x1300(%rsp)
 21d3607:	c5 fe 7f 84 24 20 13 00 00 	vmovdqu %ymm0,0x1320(%rsp)
 21d3610:	c5 fe 7f 84 24 40 13 00 00 	vmovdqu %ymm0,0x1340(%rsp)
 21d3619:	c5 fe 7f 84 24 60 13 00 00 	vmovdqu %ymm0,0x1360(%rsp)
 21d3622:	c5 fe 7f 84 24 80 13 00 00 	vmovdqu %ymm0,0x1380(%rsp)
 21d362b:	c5 fe 7f 84 24 a0 13 00 00 	vmovdqu %ymm0,0x13a0(%rsp)
 21d3634:	c5 fe 7f 84 24 c0 13 00 00 	vmovdqu %ymm0,0x13c0(%rsp)
 21d363d:	c5 fe 7f 84 24 e0 13 00 00 	vmovdqu %ymm0,0x13e0(%rsp)
 21d3646:	c5 fe 7f 84 24 00 14 00 00 	vmovdqu %ymm0,0x1400(%rsp)
 21d364f:	c5 fe 7f 84 24 20 14 00 00 	vmovdqu %ymm0,0x1420(%rsp)
 21d3658:	c5 fe 7f 84 24 40 14 00 00 	vmovdqu %ymm0,0x1440(%rsp)
 21d3661:	c5 fe 7f 84 24 60 14 00 00 	vmovdqu %ymm0,0x1460(%rsp)
 21d366a:	c5 fe 7f 84 24 80 14 00 00 	vmovdqu %ymm0,0x1480(%rsp)
 21d3673:	c5 fe 7f 84 24 a0 14 00 00 	vmovdqu %ymm0,0x14a0(%rsp)
 21d367c:	c5 fe 7f 84 24 c0 14 00 00 	vmovdqu %ymm0,0x14c0(%rsp)
 21d3685:	c5 fe 7f 84 24 e0 14 00 00 	vmovdqu %ymm0,0x14e0(%rsp)
 21d368e:	c5 fe 7f 84 24 00 15 00 00 	vmovdqu %ymm0,0x1500(%rsp)
 21d3697:	c5 fe 7f 84 24 20 15 00 00 	vmovdqu %ymm0,0x1520(%rsp)
 21d36a0:	c5 fe 7f 84 24 40 15 00 00 	vmovdqu %ymm0,0x1540(%rsp)
 21d36a9:	c5 fe 7f 84 24 60 15 00 00 	vmovdqu %ymm0,0x1560(%rsp)
 21d36b2:	c5 fe 7f 84 24 80 15 00 00 	vmovdqu %ymm0,0x1580(%rsp)
 21d36bb:	c5 fe 7f 84 24 a0 15 00 00 	vmovdqu %ymm0,0x15a0(%rsp)
 21d36c4:	c5 fe 7f 84 24 c0 15 00 00 	vmovdqu %ymm0,0x15c0(%rsp)
 21d36cd:	c5 fe 7f 84 24 e0 15 00 00 	vmovdqu %ymm0,0x15e0(%rsp)
 21d36d6:	c5 fe 7f 84 24 00 16 00 00 	vmovdqu %ymm0,0x1600(%rsp)
 21d36df:	c5 fe 7f 84 24 20 16 00 00 	vmovdqu %ymm0,0x1620(%rsp)
 21d36e8:	c5 fe 7f 84 24 40 16 00 00 	vmovdqu %ymm0,0x1640(%rsp)
 21d36f1:	c5 fe 7f 84 24 60 16 00 00 	vmovdqu %ymm0,0x1660(%rsp)
 21d36fa:	c5 fe 7f 84 24 80 16 00 00 	vmovdqu %ymm0,0x1680(%rsp)
 21d3703:	c5 fc 10 84 24 80 37 00 00 	vmovups 0x3780(%rsp),%ymm0
 21d370c:	c5 fc 11 84 24 80 17 00 00 	vmovups %ymm0,0x1780(%rsp)
 21d3715:	c5 fc 10 84 24 60 37 00 00 	vmovups 0x3760(%rsp),%ymm0
 21d371e:	c5 fc 11 84 24 60 17 00 00 	vmovups %ymm0,0x1760(%rsp)
 21d3727:	c5 fc 10 84 24 40 37 00 00 	vmovups 0x3740(%rsp),%ymm0
 21d3730:	c5 fc 11 84 24 40 17 00 00 	vmovups %ymm0,0x1740(%rsp)
 21d3739:	c5 fc 10 84 24 20 37 00 00 	vmovups 0x3720(%rsp),%ymm0
 21d3742:	c5 fc 11 84 24 20 17 00 00 	vmovups %ymm0,0x1720(%rsp)
 21d374b:	c5 fc 10 84 24 a0 36 00 00 	vmovups 0x36a0(%rsp),%ymm0
 21d3754:	c5 fc 10 8c 24 c0 36 00 00 	vmovups 0x36c0(%rsp),%ymm1
 21d375d:	c5 fc 10 94 24 e0 36 00 00 	vmovups 0x36e0(%rsp),%ymm2
 21d3766:	c5 fc 10 9c 24 00 37 00 00 	vmovups 0x3700(%rsp),%ymm3
 21d376f:	c5 fc 11 9c 24 00 17 00 00 	vmovups %ymm3,0x1700(%rsp)
 21d3778:	c5 fc 11 94 24 e0 16 00 00 	vmovups %ymm2,0x16e0(%rsp)
 21d3781:	c5 fc 11 8c 24 c0 16 00 00 	vmovups %ymm1,0x16c0(%rsp)
 21d378a:	c5 fc 11 84 24 a0 16 00 00 	vmovups %ymm0,0x16a0(%rsp)
 21d3793:	48 c7 84 24 a0 17 00 00 00 00 00 00 	movq   $0x0,0x17a0(%rsp)
 21d379f:	48 8d 05 2a c4 ec ff 	lea    -0x133bd6(%rip),%rax        # 209fbd0 <_ZSt15get_new_handlerv@@Base-0x1d51338>
 21d37a6:	c4 e1 f9 6e c0       	vmovq  %rax,%xmm0
 21d37ab:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 21d37b0:	c5 fe 7f 84 24 a8 17 00 00 	vmovdqu %ymm0,0x17a8(%rsp)
 21d37b9:	c5 fe 7f 84 24 c8 17 00 00 	vmovdqu %ymm0,0x17c8(%rsp)
 21d37c2:	c5 fe 7f 84 24 e8 17 00 00 	vmovdqu %ymm0,0x17e8(%rsp)
 21d37cb:	c5 fe 7f 84 24 08 18 00 00 	vmovdqu %ymm0,0x1808(%rsp)
 21d37d4:	c5 fe 7f 84 24 28 18 00 00 	vmovdqu %ymm0,0x1828(%rsp)
 21d37dd:	c5 fe 7f 84 24 48 18 00 00 	vmovdqu %ymm0,0x1848(%rsp)
 21d37e6:	c5 fe 7f 84 24 68 18 00 00 	vmovdqu %ymm0,0x1868(%rsp)
 21d37ef:	c5 fe 7f 84 24 88 18 00 00 	vmovdqu %ymm0,0x1888(%rsp)
 21d37f8:	48 c7 84 24 a8 18 00 00 00 00 00 00 	movq   $0x0,0x18a8(%rsp)
 21d3804:	48 c7 84 24 58 0c 00 00 00 00 00 00 	movq   $0x0,0xc58(%rsp)
 21d3810:	c6 84 24 60 0c 00 00 00 	movb   $0x0,0xc60(%rsp)
 21d3818:	c5 fc 10 84 24 70 03 00 00 	vmovups 0x370(%rsp),%ymm0
 21d3821:	c5 fc 10 8c 24 90 03 00 00 	vmovups 0x390(%rsp),%ymm1
 21d382a:	c5 fc 10 94 24 b0 03 00 00 	vmovups 0x3b0(%rsp),%ymm2
 21d3833:	c5 fc 10 9c 24 d0 03 00 00 	vmovups 0x3d0(%rsp),%ymm3
 21d383c:	c5 fc 11 84 24 58 0a 00 00 	vmovups %ymm0,0xa58(%rsp)
 21d3845:	c5 fc 11 8c 24 78 0a 00 00 	vmovups %ymm1,0xa78(%rsp)
 21d384e:	c5 fc 11 94 24 98 0a 00 00 	vmovups %ymm2,0xa98(%rsp)
 21d3857:	c5 fc 11 9c 24 b8 0a 00 00 	vmovups %ymm3,0xab8(%rsp)
 21d3860:	c5 fc 10 84 24 f0 03 00 00 	vmovups 0x3f0(%rsp),%ymm0
 21d3869:	c5 fc 11 84 24 d8 0a 00 00 	vmovups %ymm0,0xad8(%rsp)
 21d3872:	c5 fc 10 84 24 10 04 00 00 	vmovups 0x410(%rsp),%ymm0
 21d387b:	c5 fc 11 84 24 f8 0a 00 00 	vmovups %ymm0,0xaf8(%rsp)
 21d3884:	c5 fc 10 84 24 30 04 00 00 	vmovups 0x430(%rsp),%ymm0
 21d388d:	c5 fc 11 84 24 18 0b 00 00 	vmovups %ymm0,0xb18(%rsp)
 21d3896:	c5 fe 6f 84 24 50 04 00 00 	vmovdqu 0x450(%rsp),%ymm0
 21d389f:	c5 fe 7f 84 24 38 0b 00 00 	vmovdqu %ymm0,0xb38(%rsp)
 21d38a8:	b8 00 00 c0 bf       	mov    $0xbfc00000,%eax
 21d38ad:	48 89 84 24 68 0c 00 00 	mov    %rax,0xc68(%rsp)
 21d38b5:	66 c7 84 24 00 2e 00 00 00 00 	movw   $0x0,0x2e00(%rsp)
 21d38bf:	c6 84 24 02 2e 00 00 00 	movb   $0x0,0x2e02(%rsp)
 21d38c7:	c5 fc 11 ac 24 70 0c 00 00 	vmovups %ymm5,0xc70(%rsp)
 21d38d0:	c5 fc 11 a4 24 58 06 00 00 	vmovups %ymm4,0x658(%rsp)
 21d38d9:	c5 fc 11 a4 24 78 06 00 00 	vmovups %ymm4,0x678(%rsp)
 21d38e2:	c5 fc 11 a4 24 98 06 00 00 	vmovups %ymm4,0x698(%rsp)
 21d38eb:	c5 fc 11 a4 24 b8 06 00 00 	vmovups %ymm4,0x6b8(%rsp)
 21d38f4:	c5 fc 11 a4 24 d8 06 00 00 	vmovups %ymm4,0x6d8(%rsp)
 21d38fd:	c5 fc 11 a4 24 f8 06 00 00 	vmovups %ymm4,0x6f8(%rsp)
 21d3906:	c5 fc 11 a4 24 18 07 00 00 	vmovups %ymm4,0x718(%rsp)
 21d390f:	c5 fc 11 a4 24 38 07 00 00 	vmovups %ymm4,0x738(%rsp)
 21d3918:	c5 fc 11 a4 24 58 07 00 00 	vmovups %ymm4,0x758(%rsp)
 21d3921:	c5 fc 11 a4 24 78 07 00 00 	vmovups %ymm4,0x778(%rsp)
 21d392a:	c5 fc 11 a4 24 98 07 00 00 	vmovups %ymm4,0x798(%rsp)
 21d3933:	c5 fc 11 a4 24 b8 07 00 00 	vmovups %ymm4,0x7b8(%rsp)
 21d393c:	c5 fc 11 a4 24 d8 07 00 00 	vmovups %ymm4,0x7d8(%rsp)
 21d3945:	c5 fc 11 a4 24 f8 07 00 00 	vmovups %ymm4,0x7f8(%rsp)
 21d394e:	c5 fc 11 a4 24 18 08 00 00 	vmovups %ymm4,0x818(%rsp)
 21d3957:	c5 fc 11 a4 24 38 08 00 00 	vmovups %ymm4,0x838(%rsp)
 21d3960:	c5 fc 11 a4 24 58 08 00 00 	vmovups %ymm4,0x858(%rsp)
 21d3969:	c5 fc 11 a4 24 78 08 00 00 	vmovups %ymm4,0x878(%rsp)
 21d3972:	c5 fc 11 a4 24 98 08 00 00 	vmovups %ymm4,0x898(%rsp)
 21d397b:	c5 fc 11 a4 24 b8 08 00 00 	vmovups %ymm4,0x8b8(%rsp)
 21d3984:	c5 fc 11 a4 24 d8 08 00 00 	vmovups %ymm4,0x8d8(%rsp)
 21d398d:	c5 fc 11 a4 24 f8 08 00 00 	vmovups %ymm4,0x8f8(%rsp)
 21d3996:	c5 fc 11 a4 24 18 09 00 00 	vmovups %ymm4,0x918(%rsp)
 21d399f:	c5 fc 11 a4 24 38 09 00 00 	vmovups %ymm4,0x938(%rsp)
 21d39a8:	c5 fc 11 a4 24 58 09 00 00 	vmovups %ymm4,0x958(%rsp)
 21d39b1:	c5 fc 11 a4 24 78 09 00 00 	vmovups %ymm4,0x978(%rsp)
 21d39ba:	c5 fc 11 a4 24 98 09 00 00 	vmovups %ymm4,0x998(%rsp)
 21d39c3:	c5 fc 11 a4 24 b8 09 00 00 	vmovups %ymm4,0x9b8(%rsp)
 21d39cc:	c5 fc 11 a4 24 d8 09 00 00 	vmovups %ymm4,0x9d8(%rsp)
 21d39d5:	c5 fc 11 a4 24 f8 09 00 00 	vmovups %ymm4,0x9f8(%rsp)
 21d39de:	c5 fc 11 a4 24 18 0a 00 00 	vmovups %ymm4,0xa18(%rsp)
 21d39e7:	c5 fc 11 a4 24 38 0a 00 00 	vmovups %ymm4,0xa38(%rsp)
 21d39f0:	c5 fc 11 a4 24 58 0b 00 00 	vmovups %ymm4,0xb58(%rsp)
 21d39f9:	c5 fc 11 a4 24 78 0b 00 00 	vmovups %ymm4,0xb78(%rsp)
 21d3a02:	c5 fc 11 a4 24 98 0b 00 00 	vmovups %ymm4,0xb98(%rsp)
 21d3a0b:	c5 fc 11 a4 24 b8 0b 00 00 	vmovups %ymm4,0xbb8(%rsp)
 21d3a14:	c5 fc 11 a4 24 d8 0b 00 00 	vmovups %ymm4,0xbd8(%rsp)
 21d3a1d:	c5 fc 11 a4 24 f8 0b 00 00 	vmovups %ymm4,0xbf8(%rsp)
 21d3a26:	c5 fc 11 a4 24 18 0c 00 00 	vmovups %ymm4,0xc18(%rsp)
 21d3a2f:	c5 fc 11 a4 24 50 03 00 00 	vmovups %ymm4,0x350(%rsp)
 21d3a38:	c5 fc 11 a4 24 38 0c 00 00 	vmovups %ymm4,0xc38(%rsp)
 21d3a41:	48 c7 84 24 b0 18 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x18b0(%rsp)
 21d3a4d:	c6 84 24 b8 18 00 00 00 	movb   $0x0,0x18b8(%rsp)
 21d3a55:	48 c7 84 24 c0 18 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x18c0(%rsp)
 21d3a61:	c6 84 24 c8 18 00 00 00 	movb   $0x0,0x18c8(%rsp)
 21d3a69:	48 c7 84 24 d0 18 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x18d0(%rsp)
 21d3a75:	c6 84 24 d8 18 00 00 00 	movb   $0x0,0x18d8(%rsp)
 21d3a7d:	48 c7 84 24 e0 18 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x18e0(%rsp)
 21d3a89:	c6 84 24 e8 18 00 00 00 	movb   $0x0,0x18e8(%rsp)
 21d3a91:	48 c7 84 24 f0 18 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x18f0(%rsp)
 21d3a9d:	c6 84 24 f8 18 00 00 00 	movb   $0x0,0x18f8(%rsp)
 21d3aa5:	48 c7 84 24 00 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1900(%rsp)
 21d3ab1:	c6 84 24 08 19 00 00 00 	movb   $0x0,0x1908(%rsp)
 21d3ab9:	48 c7 84 24 10 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1910(%rsp)
 21d3ac5:	c6 84 24 18 19 00 00 00 	movb   $0x0,0x1918(%rsp)
 21d3acd:	48 c7 84 24 20 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1920(%rsp)
 21d3ad9:	c6 84 24 28 19 00 00 00 	movb   $0x0,0x1928(%rsp)
 21d3ae1:	48 c7 84 24 30 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1930(%rsp)
 21d3aed:	c6 84 24 38 19 00 00 00 	movb   $0x0,0x1938(%rsp)
 21d3af5:	48 c7 84 24 40 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1940(%rsp)
 21d3b01:	c6 84 24 48 19 00 00 00 	movb   $0x0,0x1948(%rsp)
 21d3b09:	48 c7 84 24 50 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1950(%rsp)
 21d3b15:	c6 84 24 58 19 00 00 00 	movb   $0x0,0x1958(%rsp)
 21d3b1d:	48 c7 84 24 60 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1960(%rsp)
 21d3b29:	c6 84 24 68 19 00 00 00 	movb   $0x0,0x1968(%rsp)
 21d3b31:	48 c7 84 24 70 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1970(%rsp)
 21d3b3d:	c6 84 24 78 19 00 00 00 	movb   $0x0,0x1978(%rsp)
 21d3b45:	48 c7 84 24 80 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1980(%rsp)
 21d3b51:	c6 84 24 88 19 00 00 00 	movb   $0x0,0x1988(%rsp)
 21d3b59:	48 c7 84 24 90 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x1990(%rsp)
 21d3b65:	c6 84 24 98 19 00 00 00 	movb   $0x0,0x1998(%rsp)
 21d3b6d:	48 c7 84 24 a0 19 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x19a0(%rsp)
 21d3b79:	c6 84 24 a8 19 00 00 00 	movb   $0x0,0x19a8(%rsp)
 21d3b81:	48 c7 84 24 90 0c 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0xc90(%rsp)
 21d3b8d:	48 c7 84 24 98 0c 00 00 00 00 00 00 	movq   $0x0,0xc98(%rsp)
 21d3b99:	48 8d bc 24 d0 ec 04 00 	lea    0x4ecd0(%rsp),%rdi
 21d3ba1:	ba c0 07 00 00       	mov    $0x7c0,%edx
 21d3ba6:	31 f6                	xor    %esi,%esi
 21d3ba8:	c5 f8 77             	vzeroupper
 21d3bab:	ff 15 4f 6b e8 01    	call   *0x1e86b4f(%rip)        # 405a700 <__register_atfork@plt+0x1795d0>
 21d3bb1:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d3bb5:	c5 fe 7f 84 24 70 04 00 00 	vmovdqu %ymm0,0x470(%rsp)
 21d3bbe:	c5 fe 7f 84 24 90 04 00 00 	vmovdqu %ymm0,0x490(%rsp)
 21d3bc7:	bf ff ff 00 00       	mov    $0xffff,%edi
 21d3bcc:	be 01 00 00 00       	mov    $0x1,%esi
 21d3bd1:	c5 f8 77             	vzeroupper
 21d3bd4:	ff 15 2e 66 e8 01    	call   *0x1e8662e(%rip)        # 405a208 <__register_atfork@plt+0x1790d8>
 21d3bda:	48 85 c0             	test   %rax,%rax
 21d3bdd:	0f 84 08 16 00 00    	je     21d51eb <_ZSt15get_new_handlerv@@Base-0x1c1bd1d>
 21d3be3:	49 89 c6             	mov    %rax,%r14
 21d3be6:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d3bea:	c5 fa 7f 44 24 5c    	vmovdqu %xmm0,0x5c(%rsp)
 21d3bf0:	c5 f9 7f 44 24 50    	vmovdqa %xmm0,0x50(%rsp)
 21d3bf6:	bf 00 20 00 00       	mov    $0x2000,%edi
 21d3bfb:	be 01 00 00 00       	mov    $0x1,%esi
 21d3c00:	ff 15 02 66 e8 01    	call   *0x1e86602(%rip)        # 405a208 <__register_atfork@plt+0x1790d8>
 21d3c06:	48 85 c0             	test   %rax,%rax
 21d3c09:	0f 84 ee 15 00 00    	je     21d51fd <_ZSt15get_new_handlerv@@Base-0x1c1bd0b>
 21d3c0f:	49 89 c7             	mov    %rax,%r15
 21d3c12:	bf 00 04 00 00       	mov    $0x400,%edi
 21d3c17:	be 04 00 00 00       	mov    $0x4,%esi
 21d3c1c:	ff 15 e6 65 e8 01    	call   *0x1e865e6(%rip)        # 405a208 <__register_atfork@plt+0x1790d8>
 21d3c22:	48 85 c0             	test   %rax,%rax
 21d3c25:	0f 84 e4 15 00 00    	je     21d520f <_ZSt15get_new_handlerv@@Base-0x1c1bcf9>
 21d3c2b:	48 c7 84 24 88 02 00 00 00 20 00 00 	movq   $0x2000,0x288(%rsp)
 21d3c37:	4c 89 bc 24 90 02 00 00 	mov    %r15,0x290(%rsp)
 21d3c3f:	48 c7 84 24 98 02 00 00 00 20 00 00 	movq   $0x2000,0x298(%rsp)
 21d3c4b:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d3c4f:	c5 fe 7f 84 24 d8 02 00 00 	vmovdqu %ymm0,0x2d8(%rsp)
 21d3c58:	c5 fe 7f 84 24 f8 02 00 00 	vmovdqu %ymm0,0x2f8(%rsp)
 21d3c61:	c5 fe 7f 84 24 10 03 00 00 	vmovdqu %ymm0,0x310(%rsp)
 21d3c6a:	c5 fd 76 c0          	vpcmpeqd %ymm0,%ymm0,%ymm0
 21d3c6e:	c5 fe 7f 84 24 d0 01 00 00 	vmovdqu %ymm0,0x1d0(%rsp)
 21d3c77:	c5 fe 7f 84 24 f0 01 00 00 	vmovdqu %ymm0,0x1f0(%rsp)
 21d3c80:	c5 fe 7f 84 24 10 02 00 00 	vmovdqu %ymm0,0x210(%rsp)
 21d3c89:	c5 fe 7f 84 24 30 02 00 00 	vmovdqu %ymm0,0x230(%rsp)
 21d3c92:	c5 fc 28 05 66 70 06 fe 	vmovaps -0x1f98f9a(%rip),%ymm0        # 23ad00 <_ZSt15get_new_handlerv@@Base-0x3bb6208>
 21d3c9a:	c5 fc 11 84 24 58 02 00 00 	vmovups %ymm0,0x258(%rsp)
 21d3ca3:	4c 89 b4 24 78 02 00 00 	mov    %r14,0x278(%rsp)
 21d3cab:	48 c7 84 24 80 02 00 00 ff ff 00 00 	movq   $0xffff,0x280(%rsp)
 21d3cb7:	48 b9 00 00 00 00 00 02 00 00 	movabs $0x20000000000,%rcx
 21d3cc1:	48 89 8c 24 48 03 00 00 	mov    %rcx,0x348(%rsp)
 21d3cc9:	48 c7 84 24 a0 02 00 00 00 01 00 00 	movq   $0x100,0x2a0(%rsp)
 21d3cd5:	48 89 84 24 a8 02 00 00 	mov    %rax,0x2a8(%rsp)
 21d3cdd:	48 c7 84 24 b0 02 00 00 00 01 00 00 	movq   $0x100,0x2b0(%rsp)
 21d3ce9:	48 c7 84 24 b8 02 00 00 00 00 00 00 	movq   $0x0,0x2b8(%rsp)
 21d3cf5:	48 c7 84 24 c0 02 00 00 01 00 00 00 	movq   $0x1,0x2c0(%rsp)
 21d3d01:	c5 f8 57 c0          	vxorps %xmm0,%xmm0,%xmm0
 21d3d05:	c5 f8 11 84 24 c8 02 00 00 	vmovups %xmm0,0x2c8(%rsp)
 21d3d0e:	48 c7 84 24 30 03 00 00 00 00 00 00 	movq   $0x0,0x330(%rsp)
 21d3d1a:	c7 84 24 38 03 00 00 00 00 00 00 	movl   $0x0,0x338(%rsp)
 21d3d25:	c6 84 24 3c 03 00 00 01 	movb   $0x1,0x33c(%rsp)
 21d3d2d:	48 c7 84 24 c0 01 00 00 00 00 00 00 	movq   $0x0,0x1c0(%rsp)
 21d3d39:	c6 84 24 50 02 00 00 00 	movb   $0x0,0x250(%rsp)
 21d3d41:	48 c7 84 24 40 03 00 00 00 00 00 00 	movq   $0x0,0x340(%rsp)
 21d3d4d:	b8 7c 00 00 00       	mov    $0x7c,%eax
 21d3d52:	48 8d 0d 47 4a 01 00 	lea    0x14a47(%rip),%rcx        # 21e87a0 <_ZSt15get_new_handlerv@@Base-0x1c08768>
 21d3d59:	c4 e1 f9 6e c1       	vmovq  %rcx,%xmm0
 21d3d5e:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 21d3d63:	c5 fc 10 8c 24 50 03 00 00 	vmovups 0x350(%rsp),%ymm1
 21d3d6c:	0f 1f 40 00          	nopl   0x0(%rax)
 21d3d70:	c5 fe 7f 84 c4 b0 c0 05 00 	vmovdqu %ymm0,0x5c0b0(%rsp,%rax,8)
 21d3d79:	c5 fe 7f 84 c4 d0 c0 05 00 	vmovdqu %ymm0,0x5c0d0(%rsp,%rax,8)
 21d3d82:	c5 fe 7f 84 c4 f0 c0 05 00 	vmovdqu %ymm0,0x5c0f0(%rsp,%rax,8)
 21d3d8b:	c5 fe 7f 84 c4 10 c1 05 00 	vmovdqu %ymm0,0x5c110(%rsp,%rax,8)
 21d3d94:	c5 fe 7f 84 c4 30 c1 05 00 	vmovdqu %ymm0,0x5c130(%rsp,%rax,8)
 21d3d9d:	c5 fe 7f 84 c4 50 c1 05 00 	vmovdqu %ymm0,0x5c150(%rsp,%rax,8)
 21d3da6:	c5 fe 7f 84 c4 70 c1 05 00 	vmovdqu %ymm0,0x5c170(%rsp,%rax,8)
 21d3daf:	c5 fe 7f 84 c4 90 c1 05 00 	vmovdqu %ymm0,0x5c190(%rsp,%rax,8)
 21d3db8:	c5 fe 7f 84 c4 b0 c1 05 00 	vmovdqu %ymm0,0x5c1b0(%rsp,%rax,8)
 21d3dc1:	c5 fe 7f 84 c4 d0 c1 05 00 	vmovdqu %ymm0,0x5c1d0(%rsp,%rax,8)
 21d3dca:	c5 fe 7f 84 c4 f0 c1 05 00 	vmovdqu %ymm0,0x5c1f0(%rsp,%rax,8)
 21d3dd3:	c5 fe 7f 84 c4 10 c2 05 00 	vmovdqu %ymm0,0x5c210(%rsp,%rax,8)
 21d3ddc:	c5 fe 7f 84 c4 30 c2 05 00 	vmovdqu %ymm0,0x5c230(%rsp,%rax,8)
 21d3de5:	c5 fe 7f 84 c4 50 c2 05 00 	vmovdqu %ymm0,0x5c250(%rsp,%rax,8)
 21d3dee:	c5 fe 7f 84 c4 70 c2 05 00 	vmovdqu %ymm0,0x5c270(%rsp,%rax,8)
 21d3df7:	c5 fe 7f 84 c4 90 c2 05 00 	vmovdqu %ymm0,0x5c290(%rsp,%rax,8)
 21d3e00:	c5 fe 7f 84 c4 b0 c2 05 00 	vmovdqu %ymm0,0x5c2b0(%rsp,%rax,8)
 21d3e09:	c5 fe 7f 84 c4 d0 c2 05 00 	vmovdqu %ymm0,0x5c2d0(%rsp,%rax,8)
 21d3e12:	c5 fe 7f 84 c4 f0 c2 05 00 	vmovdqu %ymm0,0x5c2f0(%rsp,%rax,8)
 21d3e1b:	c5 fe 7f 84 c4 10 c3 05 00 	vmovdqu %ymm0,0x5c310(%rsp,%rax,8)
 21d3e24:	c5 fe 7f 84 c4 30 c3 05 00 	vmovdqu %ymm0,0x5c330(%rsp,%rax,8)
 21d3e2d:	c5 fe 7f 84 c4 50 c3 05 00 	vmovdqu %ymm0,0x5c350(%rsp,%rax,8)
 21d3e36:	c5 fe 7f 84 c4 70 c3 05 00 	vmovdqu %ymm0,0x5c370(%rsp,%rax,8)
 21d3e3f:	c5 fe 7f 84 c4 90 c3 05 00 	vmovdqu %ymm0,0x5c390(%rsp,%rax,8)
 21d3e48:	c5 fe 7f 84 c4 b0 c3 05 00 	vmovdqu %ymm0,0x5c3b0(%rsp,%rax,8)
 21d3e51:	c5 fe 7f 84 c4 d0 c3 05 00 	vmovdqu %ymm0,0x5c3d0(%rsp,%rax,8)
 21d3e5a:	c5 fe 7f 84 c4 f0 c3 05 00 	vmovdqu %ymm0,0x5c3f0(%rsp,%rax,8)
 21d3e63:	c5 fe 7f 84 c4 10 c4 05 00 	vmovdqu %ymm0,0x5c410(%rsp,%rax,8)
 21d3e6c:	c5 fe 7f 84 c4 30 c4 05 00 	vmovdqu %ymm0,0x5c430(%rsp,%rax,8)
 21d3e75:	c5 fe 7f 84 c4 50 c4 05 00 	vmovdqu %ymm0,0x5c450(%rsp,%rax,8)
 21d3e7e:	c5 fe 7f 84 c4 70 c4 05 00 	vmovdqu %ymm0,0x5c470(%rsp,%rax,8)
 21d3e87:	c5 fe 7f 84 c4 90 c4 05 00 	vmovdqu %ymm0,0x5c490(%rsp,%rax,8)
 21d3e90:	48 83 e8 80          	sub    $0xffffffffffffff80,%rax
 21d3e94:	48 3d 7c 20 00 00    	cmp    $0x207c,%rax
 21d3e9a:	0f 85 d0 fe ff ff    	jne    21d3d70 <_ZSt15get_new_handlerv@@Base-0x1c1d198>
 21d3ea0:	b8 7c 00 00 00       	mov    $0x7c,%eax
 21d3ea5:	48 8d 0d 04 49 01 00 	lea    0x14904(%rip),%rcx        # 21e87b0 <_ZSt15get_new_handlerv@@Base-0x1c08758>
 21d3eac:	c4 e1 f9 6e c1       	vmovq  %rcx,%xmm0
 21d3eb1:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 21d3eb6:	66 2e 0f 1f 84 00 00 00 00 00 	cs nopw 0x0(%rax,%rax,1)
 21d3ec0:	c5 fe 7f 84 c4 b0 c0 06 00 	vmovdqu %ymm0,0x6c0b0(%rsp,%rax,8)
 21d3ec9:	c5 fe 7f 84 c4 d0 c0 06 00 	vmovdqu %ymm0,0x6c0d0(%rsp,%rax,8)
 21d3ed2:	c5 fe 7f 84 c4 f0 c0 06 00 	vmovdqu %ymm0,0x6c0f0(%rsp,%rax,8)
 21d3edb:	c5 fe 7f 84 c4 10 c1 06 00 	vmovdqu %ymm0,0x6c110(%rsp,%rax,8)
 21d3ee4:	c5 fe 7f 84 c4 30 c1 06 00 	vmovdqu %ymm0,0x6c130(%rsp,%rax,8)
 21d3eed:	c5 fe 7f 84 c4 50 c1 06 00 	vmovdqu %ymm0,0x6c150(%rsp,%rax,8)
 21d3ef6:	c5 fe 7f 84 c4 70 c1 06 00 	vmovdqu %ymm0,0x6c170(%rsp,%rax,8)
 21d3eff:	c5 fe 7f 84 c4 90 c1 06 00 	vmovdqu %ymm0,0x6c190(%rsp,%rax,8)
 21d3f08:	c5 fe 7f 84 c4 b0 c1 06 00 	vmovdqu %ymm0,0x6c1b0(%rsp,%rax,8)
 21d3f11:	c5 fe 7f 84 c4 d0 c1 06 00 	vmovdqu %ymm0,0x6c1d0(%rsp,%rax,8)
 21d3f1a:	c5 fe 7f 84 c4 f0 c1 06 00 	vmovdqu %ymm0,0x6c1f0(%rsp,%rax,8)
 21d3f23:	c5 fe 7f 84 c4 10 c2 06 00 	vmovdqu %ymm0,0x6c210(%rsp,%rax,8)
 21d3f2c:	c5 fe 7f 84 c4 30 c2 06 00 	vmovdqu %ymm0,0x6c230(%rsp,%rax,8)
 21d3f35:	c5 fe 7f 84 c4 50 c2 06 00 	vmovdqu %ymm0,0x6c250(%rsp,%rax,8)
 21d3f3e:	c5 fe 7f 84 c4 70 c2 06 00 	vmovdqu %ymm0,0x6c270(%rsp,%rax,8)
 21d3f47:	c5 fe 7f 84 c4 90 c2 06 00 	vmovdqu %ymm0,0x6c290(%rsp,%rax,8)
 21d3f50:	c5 fe 7f 84 c4 b0 c2 06 00 	vmovdqu %ymm0,0x6c2b0(%rsp,%rax,8)
 21d3f59:	c5 fe 7f 84 c4 d0 c2 06 00 	vmovdqu %ymm0,0x6c2d0(%rsp,%rax,8)
 21d3f62:	c5 fe 7f 84 c4 f0 c2 06 00 	vmovdqu %ymm0,0x6c2f0(%rsp,%rax,8)
 21d3f6b:	c5 fe 7f 84 c4 10 c3 06 00 	vmovdqu %ymm0,0x6c310(%rsp,%rax,8)
 21d3f74:	c5 fe 7f 84 c4 30 c3 06 00 	vmovdqu %ymm0,0x6c330(%rsp,%rax,8)
 21d3f7d:	c5 fe 7f 84 c4 50 c3 06 00 	vmovdqu %ymm0,0x6c350(%rsp,%rax,8)
 21d3f86:	c5 fe 7f 84 c4 70 c3 06 00 	vmovdqu %ymm0,0x6c370(%rsp,%rax,8)
 21d3f8f:	c5 fe 7f 84 c4 90 c3 06 00 	vmovdqu %ymm0,0x6c390(%rsp,%rax,8)
 21d3f98:	c5 fe 7f 84 c4 b0 c3 06 00 	vmovdqu %ymm0,0x6c3b0(%rsp,%rax,8)
 21d3fa1:	c5 fe 7f 84 c4 d0 c3 06 00 	vmovdqu %ymm0,0x6c3d0(%rsp,%rax,8)
 21d3faa:	c5 fe 7f 84 c4 f0 c3 06 00 	vmovdqu %ymm0,0x6c3f0(%rsp,%rax,8)
 21d3fb3:	c5 fe 7f 84 c4 10 c4 06 00 	vmovdqu %ymm0,0x6c410(%rsp,%rax,8)
 21d3fbc:	c5 fe 7f 84 c4 30 c4 06 00 	vmovdqu %ymm0,0x6c430(%rsp,%rax,8)
 21d3fc5:	c5 fe 7f 84 c4 50 c4 06 00 	vmovdqu %ymm0,0x6c450(%rsp,%rax,8)
 21d3fce:	c5 fe 7f 84 c4 70 c4 06 00 	vmovdqu %ymm0,0x6c470(%rsp,%rax,8)
 21d3fd7:	c5 fe 7f 84 c4 90 c4 06 00 	vmovdqu %ymm0,0x6c490(%rsp,%rax,8)
 21d3fe0:	48 83 e8 80          	sub    $0xffffffffffffff80,%rax
 21d3fe4:	48 3d 7c 20 00 00    	cmp    $0x207c,%rax
 21d3fea:	0f 85 d0 fe ff ff    	jne    21d3ec0 <_ZSt15get_new_handlerv@@Base-0x1c1d048>
 21d3ff0:	b8 7c 00 00 00       	mov    $0x7c,%eax
 21d3ff5:	48 8d 0d c0 47 01 00 	lea    0x147c0(%rip),%rcx        # 21e87bc <_ZSt15get_new_handlerv@@Base-0x1c0874c>
 21d3ffc:	c4 e1 f9 6e c1       	vmovq  %rcx,%xmm0
 21d4001:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 21d4006:	66 2e 0f 1f 84 00 00 00 00 00 	cs nopw 0x0(%rax,%rax,1)
 21d4010:	c5 fe 7f 84 c4 c0 32 00 00 	vmovdqu %ymm0,0x32c0(%rsp,%rax,8)
 21d4019:	c5 fe 7f 84 c4 e0 32 00 00 	vmovdqu %ymm0,0x32e0(%rsp,%rax,8)
 21d4022:	c5 fe 7f 84 c4 00 33 00 00 	vmovdqu %ymm0,0x3300(%rsp,%rax,8)
 21d402b:	c5 fe 7f 84 c4 20 33 00 00 	vmovdqu %ymm0,0x3320(%rsp,%rax,8)
 21d4034:	c5 fe 7f 84 c4 40 33 00 00 	vmovdqu %ymm0,0x3340(%rsp,%rax,8)
 21d403d:	c5 fe 7f 84 c4 60 33 00 00 	vmovdqu %ymm0,0x3360(%rsp,%rax,8)
 21d4046:	c5 fe 7f 84 c4 80 33 00 00 	vmovdqu %ymm0,0x3380(%rsp,%rax,8)
 21d404f:	c5 fe 7f 84 c4 a0 33 00 00 	vmovdqu %ymm0,0x33a0(%rsp,%rax,8)
 21d4058:	c5 fe 7f 84 c4 c0 33 00 00 	vmovdqu %ymm0,0x33c0(%rsp,%rax,8)
 21d4061:	c5 fe 7f 84 c4 e0 33 00 00 	vmovdqu %ymm0,0x33e0(%rsp,%rax,8)
 21d406a:	c5 fe 7f 84 c4 00 34 00 00 	vmovdqu %ymm0,0x3400(%rsp,%rax,8)
 21d4073:	c5 fe 7f 84 c4 20 34 00 00 	vmovdqu %ymm0,0x3420(%rsp,%rax,8)
 21d407c:	c5 fe 7f 84 c4 40 34 00 00 	vmovdqu %ymm0,0x3440(%rsp,%rax,8)
 21d4085:	c5 fe 7f 84 c4 60 34 00 00 	vmovdqu %ymm0,0x3460(%rsp,%rax,8)
 21d408e:	c5 fe 7f 84 c4 80 34 00 00 	vmovdqu %ymm0,0x3480(%rsp,%rax,8)
 21d4097:	c5 fe 7f 84 c4 a0 34 00 00 	vmovdqu %ymm0,0x34a0(%rsp,%rax,8)
 21d40a0:	c5 fe 7f 84 c4 c0 34 00 00 	vmovdqu %ymm0,0x34c0(%rsp,%rax,8)
 21d40a9:	c5 fe 7f 84 c4 e0 34 00 00 	vmovdqu %ymm0,0x34e0(%rsp,%rax,8)
 21d40b2:	c5 fe 7f 84 c4 00 35 00 00 	vmovdqu %ymm0,0x3500(%rsp,%rax,8)
 21d40bb:	c5 fe 7f 84 c4 20 35 00 00 	vmovdqu %ymm0,0x3520(%rsp,%rax,8)
 21d40c4:	c5 fe 7f 84 c4 40 35 00 00 	vmovdqu %ymm0,0x3540(%rsp,%rax,8)
 21d40cd:	c5 fe 7f 84 c4 60 35 00 00 	vmovdqu %ymm0,0x3560(%rsp,%rax,8)
 21d40d6:	c5 fe 7f 84 c4 80 35 00 00 	vmovdqu %ymm0,0x3580(%rsp,%rax,8)
 21d40df:	c5 fe 7f 84 c4 a0 35 00 00 	vmovdqu %ymm0,0x35a0(%rsp,%rax,8)
 21d40e8:	c5 fe 7f 84 c4 c0 35 00 00 	vmovdqu %ymm0,0x35c0(%rsp,%rax,8)
 21d40f1:	c5 fe 7f 84 c4 e0 35 00 00 	vmovdqu %ymm0,0x35e0(%rsp,%rax,8)
 21d40fa:	c5 fe 7f 84 c4 00 36 00 00 	vmovdqu %ymm0,0x3600(%rsp,%rax,8)
 21d4103:	c5 fe 7f 84 c4 20 36 00 00 	vmovdqu %ymm0,0x3620(%rsp,%rax,8)
 21d410c:	c5 fe 7f 84 c4 40 36 00 00 	vmovdqu %ymm0,0x3640(%rsp,%rax,8)
 21d4115:	c5 fe 7f 84 c4 60 36 00 00 	vmovdqu %ymm0,0x3660(%rsp,%rax,8)
 21d411e:	c5 fe 7f 84 c4 80 36 00 00 	vmovdqu %ymm0,0x3680(%rsp,%rax,8)
 21d4127:	c5 fe 7f 84 c4 a0 36 00 00 	vmovdqu %ymm0,0x36a0(%rsp,%rax,8)
 21d4130:	48 83 e8 80          	sub    $0xffffffffffffff80,%rax
 21d4134:	48 3d 7c 20 00 00    	cmp    $0x207c,%rax
 21d413a:	0f 85 d0 fe ff ff    	jne    21d4010 <_ZSt15get_new_handlerv@@Base-0x1c1cef8>
 21d4140:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d4144:	c5 fe 7f 84 24 d0 05 00 00 	vmovdqu %ymm0,0x5d0(%rsp)
 21d414d:	b8 18 03 00 00       	mov    $0x318,%eax
 21d4152:	66 66 66 66 66 2e 0f 1f 84 00 00 00 00 00 	data16 data16 data16 data16 cs nopw 0x0(%rax,%rax,1)
 21d4160:	c5 fc 11 8c 04 78 f1 04 00 	vmovups %ymm1,0x4f178(%rsp,%rax,1)
 21d4169:	c5 fc 11 8c 04 98 f1 04 00 	vmovups %ymm1,0x4f198(%rsp,%rax,1)
 21d4172:	c5 fe 7f 84 04 b8 f1 04 00 	vmovdqu %ymm0,0x4f1b8(%rsp,%rax,1)
 21d417b:	48 c7 84 04 d7 f1 04 00 00 00 00 00 	movq   $0x0,0x4f1d7(%rsp,%rax,1)
 21d4187:	c5 fc 11 8c 04 e0 f1 04 00 	vmovups %ymm1,0x4f1e0(%rsp,%rax,1)
 21d4190:	c5 fc 11 8c 04 00 f2 04 00 	vmovups %ymm1,0x4f200(%rsp,%rax,1)
 21d4199:	c5 fe 7f 84 04 20 f2 04 00 	vmovdqu %ymm0,0x4f220(%rsp,%rax,1)
 21d41a2:	48 c7 84 04 3f f2 04 00 00 00 00 00 	movq   $0x0,0x4f23f(%rsp,%rax,1)
 21d41ae:	c5 fc 11 8c 04 48 f2 04 00 	vmovups %ymm1,0x4f248(%rsp,%rax,1)
 21d41b7:	c5 fc 11 8c 04 68 f2 04 00 	vmovups %ymm1,0x4f268(%rsp,%rax,1)
 21d41c0:	c5 fe 7f 84 04 88 f2 04 00 	vmovdqu %ymm0,0x4f288(%rsp,%rax,1)
 21d41c9:	48 c7 84 04 a7 f2 04 00 00 00 00 00 	movq   $0x0,0x4f2a7(%rsp,%rax,1)
 21d41d5:	c5 fc 11 8c 04 b0 f2 04 00 	vmovups %ymm1,0x4f2b0(%rsp,%rax,1)
 21d41de:	c5 fc 11 8c 04 d0 f2 04 00 	vmovups %ymm1,0x4f2d0(%rsp,%rax,1)
 21d41e7:	c5 fe 7f 84 04 f0 f2 04 00 	vmovdqu %ymm0,0x4f2f0(%rsp,%rax,1)
 21d41f0:	48 c7 84 04 0f f3 04 00 00 00 00 00 	movq   $0x0,0x4f30f(%rsp,%rax,1)
 21d41fc:	c5 fc 11 8c 04 18 f3 04 00 	vmovups %ymm1,0x4f318(%rsp,%rax,1)
 21d4205:	c5 fc 11 8c 04 38 f3 04 00 	vmovups %ymm1,0x4f338(%rsp,%rax,1)
 21d420e:	c5 fe 7f 84 04 58 f3 04 00 	vmovdqu %ymm0,0x4f358(%rsp,%rax,1)
 21d4217:	48 c7 84 04 77 f3 04 00 00 00 00 00 	movq   $0x0,0x4f377(%rsp,%rax,1)
 21d4223:	c5 fc 11 8c 04 80 f3 04 00 	vmovups %ymm1,0x4f380(%rsp,%rax,1)
 21d422c:	c5 fc 11 8c 04 a0 f3 04 00 	vmovups %ymm1,0x4f3a0(%rsp,%rax,1)
 21d4235:	c5 fe 7f 84 04 c0 f3 04 00 	vmovdqu %ymm0,0x4f3c0(%rsp,%rax,1)
 21d423e:	48 c7 84 04 df f3 04 00 00 00 00 00 	movq   $0x0,0x4f3df(%rsp,%rax,1)
 21d424a:	c5 fc 11 8c 04 e8 f3 04 00 	vmovups %ymm1,0x4f3e8(%rsp,%rax,1)
 21d4253:	c5 fc 11 8c 04 08 f4 04 00 	vmovups %ymm1,0x4f408(%rsp,%rax,1)
 21d425c:	c5 fe 7f 84 04 28 f4 04 00 	vmovdqu %ymm0,0x4f428(%rsp,%rax,1)
 21d4265:	48 c7 84 04 47 f4 04 00 00 00 00 00 	movq   $0x0,0x4f447(%rsp,%rax,1)
 21d4271:	c5 fc 11 8c 04 50 f4 04 00 	vmovups %ymm1,0x4f450(%rsp,%rax,1)
 21d427a:	c5 fc 11 8c 04 70 f4 04 00 	vmovups %ymm1,0x4f470(%rsp,%rax,1)
 21d4283:	c5 fe 7f 84 04 90 f4 04 00 	vmovdqu %ymm0,0x4f490(%rsp,%rax,1)
 21d428c:	48 c7 84 04 af f4 04 00 00 00 00 00 	movq   $0x0,0x4f4af(%rsp,%rax,1)
 21d4298:	48 05 40 03 00 00    	add    $0x340,%rax
 21d429e:	48 3d 18 d3 00 00    	cmp    $0xd318,%rax
 21d42a4:	0f 85 b6 fe ff ff    	jne    21d4160 <_ZSt15get_new_handlerv@@Base-0x1c1cda8>
 21d42aa:	48 8d bc 24 98 04 08 00 	lea    0x80498(%rsp),%rdi
 21d42b2:	ba 00 30 00 00       	mov    $0x3000,%edx
 21d42b7:	31 f6                	xor    %esi,%esi
 21d42b9:	c5 f8 77             	vzeroupper
 21d42bc:	ff 15 3e 64 e8 01    	call   *0x1e8643e(%rip)        # 405a700 <__register_atfork@plt+0x1795d0>
 21d42c2:	48 8d bc 24 98 04 09 00 	lea    0x90498(%rsp),%rdi
 21d42ca:	48 8d b4 24 90 c4 05 00 	lea    0x5c490(%rsp),%rsi
 21d42d2:	4c 8b 35 87 5f e8 01 	mov    0x1e85f87(%rip),%r14        # 405a260 <__register_atfork@plt+0x179130>
 21d42d9:	ba 00 00 01 00       	mov    $0x10000,%edx
 21d42de:	41 ff d6             	call   *%r14
 21d42e1:	48 8d bc 24 98 04 0a 00 	lea    0xa0498(%rsp),%rdi
 21d42e9:	48 8d b4 24 90 c4 06 00 	lea    0x6c490(%rsp),%rsi
 21d42f1:	ba 00 00 01 00       	mov    $0x10000,%edx
 21d42f6:	41 ff d6             	call   *%r14
 21d42f9:	48 8d bc 24 98 04 0b 00 	lea    0xb0498(%rsp),%rdi
 21d4301:	48 8d b4 24 a0 36 00 00 	lea    0x36a0(%rsp),%rsi
 21d4309:	ba 00 00 01 00       	mov    $0x10000,%edx
 21d430e:	41 ff d6             	call   *%r14
 21d4311:	48 8d bc 24 98 34 08 00 	lea    0x83498(%rsp),%rdi
 21d4319:	48 8d b4 24 90 f4 04 00 	lea    0x4f490(%rsp),%rsi
 21d4321:	ba 00 d0 00 00       	mov    $0xd000,%edx
 21d4326:	41 ff d6             	call   *%r14
 21d4329:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d432d:	c5 fe 7f 84 24 30 05 00 00 	vmovdqu %ymm0,0x530(%rsp)
 21d4336:	c5 fe 7f 84 24 10 05 00 00 	vmovdqu %ymm0,0x510(%rsp)
 21d433f:	c5 fe 7f 84 24 f0 04 00 00 	vmovdqu %ymm0,0x4f0(%rsp)
 21d4348:	c5 fe 7f 84 24 d0 04 00 00 	vmovdqu %ymm0,0x4d0(%rsp)
 21d4351:	c5 fe 7f 84 24 b0 04 00 00 	vmovdqu %ymm0,0x4b0(%rsp)
 21d435a:	b8 7c 00 00 00       	mov    $0x7c,%eax
 21d435f:	4c 8d 3d 32 44 01 00 	lea    0x14432(%rip),%r15        # 21e8798 <_ZSt15get_new_handlerv@@Base-0x1c08770>
 21d4366:	66 2e 0f 1f 84 00 00 00 00 00 	cs nopw 0x0(%rax,%rax,1)
 21d4370:	4c 89 bc 04 24 36 00 00 	mov    %r15,0x3624(%rsp,%rax,1)
 21d4378:	c7 84 04 2c 36 00 00 00 00 00 00 	movl   $0x0,0x362c(%rsp,%rax,1)
 21d4383:	c6 84 04 30 36 00 00 00 	movb   $0x0,0x3630(%rsp,%rax,1)
 21d438b:	4c 89 bc 04 34 36 00 00 	mov    %r15,0x3634(%rsp,%rax,1)
 21d4393:	c7 84 04 3c 36 00 00 00 00 00 00 	movl   $0x0,0x363c(%rsp,%rax,1)
 21d439e:	c6 84 04 40 36 00 00 00 	movb   $0x0,0x3640(%rsp,%rax,1)
 21d43a6:	4c 89 bc 04 44 36 00 00 	mov    %r15,0x3644(%rsp,%rax,1)
 21d43ae:	c7 84 04 4c 36 00 00 00 00 00 00 	movl   $0x0,0x364c(%rsp,%rax,1)
 21d43b9:	c6 84 04 50 36 00 00 00 	movb   $0x0,0x3650(%rsp,%rax,1)
 21d43c1:	4c 89 bc 04 54 36 00 00 	mov    %r15,0x3654(%rsp,%rax,1)
 21d43c9:	c7 84 04 5c 36 00 00 00 00 00 00 	movl   $0x0,0x365c(%rsp,%rax,1)
 21d43d4:	c6 84 04 60 36 00 00 00 	movb   $0x0,0x3660(%rsp,%rax,1)
 21d43dc:	4c 89 bc 04 64 36 00 00 	mov    %r15,0x3664(%rsp,%rax,1)
 21d43e4:	c7 84 04 6c 36 00 00 00 00 00 00 	movl   $0x0,0x366c(%rsp,%rax,1)
 21d43ef:	c6 84 04 70 36 00 00 00 	movb   $0x0,0x3670(%rsp,%rax,1)
 21d43f7:	4c 89 bc 04 74 36 00 00 	mov    %r15,0x3674(%rsp,%rax,1)
 21d43ff:	c7 84 04 7c 36 00 00 00 00 00 00 	movl   $0x0,0x367c(%rsp,%rax,1)
 21d440a:	c6 84 04 80 36 00 00 00 	movb   $0x0,0x3680(%rsp,%rax,1)
 21d4412:	4c 89 bc 04 84 36 00 00 	mov    %r15,0x3684(%rsp,%rax,1)
 21d441a:	c7 84 04 8c 36 00 00 00 00 00 00 	movl   $0x0,0x368c(%rsp,%rax,1)
 21d4425:	c6 84 04 90 36 00 00 00 	movb   $0x0,0x3690(%rsp,%rax,1)
 21d442d:	4c 89 bc 04 94 36 00 00 	mov    %r15,0x3694(%rsp,%rax,1)
 21d4435:	c7 84 04 9c 36 00 00 00 00 00 00 	movl   $0x0,0x369c(%rsp,%rax,1)
 21d4440:	c6 84 04 a0 36 00 00 00 	movb   $0x0,0x36a0(%rsp,%rax,1)
 21d4448:	48 83 e8 80          	sub    $0xffffffffffffff80,%rax
 21d444c:	48 3d 7c 40 00 00    	cmp    $0x407c,%rax
 21d4452:	0f 85 18 ff ff ff    	jne    21d4370 <_ZSt15get_new_handlerv@@Base-0x1c1cb98>
 21d4458:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d445c:	c5 fe 7f 84 24 b0 05 00 00 	vmovdqu %ymm0,0x5b0(%rsp)
 21d4465:	c5 fe 7f 84 24 90 05 00 00 	vmovdqu %ymm0,0x590(%rsp)
 21d446e:	c5 fe 7f 84 24 70 05 00 00 	vmovdqu %ymm0,0x570(%rsp)
 21d4477:	c5 fe 7f 84 24 50 05 00 00 	vmovdqu %ymm0,0x550(%rsp)
 21d4480:	48 8d bc 24 90 c8 05 00 	lea    0x5c890(%rsp),%rdi
 21d4488:	4c 8b 25 71 62 e8 01 	mov    0x1e86271(%rip),%r12        # 405a700 <__register_atfork@plt+0x1795d0>
 21d448f:	ba 00 06 00 00       	mov    $0x600,%edx
 21d4494:	31 f6                	xor    %esi,%esi
 21d4496:	c5 f8 77             	vzeroupper
 21d4499:	41 ff d4             	call   *%r12
 21d449c:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d44a0:	c5 fe 7f 84 24 90 f4 04 00 	vmovdqu %ymm0,0x4f490(%rsp)
 21d44a9:	c5 fe 7f 84 24 b0 f4 04 00 	vmovdqu %ymm0,0x4f4b0(%rsp)
 21d44b2:	c5 fe 7f 84 24 d0 f4 04 00 	vmovdqu %ymm0,0x4f4d0(%rsp)
 21d44bb:	c5 fe 7f 84 24 f0 f4 04 00 	vmovdqu %ymm0,0x4f4f0(%rsp)
 21d44c4:	c5 fe 7f 84 24 10 f5 04 00 	vmovdqu %ymm0,0x4f510(%rsp)
 21d44cd:	c5 fe 7f 84 24 30 f5 04 00 	vmovdqu %ymm0,0x4f530(%rsp)
 21d44d6:	c5 fe 7f 84 24 50 f5 04 00 	vmovdqu %ymm0,0x4f550(%rsp)
 21d44df:	c5 fe 7f 84 24 70 f5 04 00 	vmovdqu %ymm0,0x4f570(%rsp)
 21d44e8:	48 8d bc 24 98 c4 07 00 	lea    0x7c498(%rsp),%rdi
 21d44f0:	48 8d b4 24 a0 36 00 00 	lea    0x36a0(%rsp),%rsi
 21d44f8:	ba 00 40 00 00       	mov    $0x4000,%edx
 21d44fd:	c5 f8 77             	vzeroupper
 21d4500:	41 ff d6             	call   *%r14
 21d4503:	48 8d 9c 24 90 c4 05 00 	lea    0x5c490(%rsp),%rbx
 21d450b:	ba 00 04 00 00       	mov    $0x400,%edx
 21d4510:	48 89 df             	mov    %rbx,%rdi
 21d4513:	31 f6                	xor    %esi,%esi
 21d4515:	41 ff d4             	call   *%r12
 21d4518:	48 8d bc 24 90 c4 06 00 	lea    0x6c490(%rsp),%rdi
 21d4520:	ba 00 20 00 00       	mov    $0x2000,%edx
 21d4525:	31 f6                	xor    %esi,%esi
 21d4527:	41 ff d4             	call   *%r12
 21d452a:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d452e:	c5 fe 7f 84 24 b0 e4 06 00 	vmovdqu %ymm0,0x6e4b0(%rsp)
 21d4537:	48 8d bc 24 d0 e4 06 00 	lea    0x6e4d0(%rsp),%rdi
 21d453f:	ba 00 0a 00 00       	mov    $0xa00,%edx
 21d4544:	48 89 de             	mov    %rbx,%rsi
 21d4547:	c5 f8 77             	vzeroupper
 21d454a:	41 ff d6             	call   *%r14
 21d454d:	c5 f0 57 c9          	vxorps %xmm1,%xmm1,%xmm1
 21d4551:	c5 fc 11 8c 24 90 e4 06 00 	vmovups %ymm1,0x6e490(%rsp)
 21d455a:	c5 fc 11 8c 24 10 01 00 00 	vmovups %ymm1,0x110(%rsp)
 21d4563:	c5 fc 11 8c 24 00 01 00 00 	vmovups %ymm1,0x100(%rsp)
 21d456c:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d4570:	c5 f9 7f 84 24 90 00 00 00 	vmovdqa %xmm0,0x90(%rsp)
 21d4579:	c5 fc 11 8c 24 98 01 00 00 	vmovups %ymm1,0x198(%rsp)
 21d4582:	c5 fc 11 8c 24 80 01 00 00 	vmovups %ymm1,0x180(%rsp)
 21d458b:	c5 fc 11 8c 24 50 01 00 00 	vmovups %ymm1,0x150(%rsp)
 21d4594:	c5 fc 11 8c 24 30 01 00 00 	vmovups %ymm1,0x130(%rsp)
 21d459d:	c5 f8 10 44 24 5c    	vmovups 0x5c(%rsp),%xmm0
 21d45a3:	c5 f8 11 44 24 7c    	vmovups %xmm0,0x7c(%rsp)
 21d45a9:	c5 f9 6f 44 24 50    	vmovdqa 0x50(%rsp),%xmm0
 21d45af:	c5 f9 7f 44 24 70    	vmovdqa %xmm0,0x70(%rsp)
 21d45b5:	c5 fc 11 8c 24 30 06 00 00 	vmovups %ymm1,0x630(%rsp)
 21d45be:	c5 fc 11 8c 24 10 06 00 00 	vmovups %ymm1,0x610(%rsp)
 21d45c7:	c5 fc 11 8c 24 f0 05 00 00 	vmovups %ymm1,0x5f0(%rsp)
 21d45d0:	c5 fc 11 8c 24 d8 c4 05 00 	vmovups %ymm1,0x5c4d8(%rsp)
 21d45d9:	c5 fc 11 8c 24 c8 c4 05 00 	vmovups %ymm1,0x5c4c8(%rsp)
 21d45e2:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d45e6:	48 c7 84 24 70 01 00 00 00 00 00 00 	movq   $0x0,0x170(%rsp)
 21d45f2:	c5 fe 7f 84 24 a8 c4 05 00 	vmovdqu %ymm0,0x5c4a8(%rsp)
 21d45fb:	c7 84 24 f9 c4 05 00 00 00 00 00 	movl   $0x0,0x5c4f9(%rsp)
 21d4606:	48 c7 84 24 90 c4 05 00 00 00 00 00 	movq   $0x0,0x5c490(%rsp)
 21d4612:	48 c7 84 24 98 c4 05 00 08 00 00 00 	movq   $0x8,0x5c498(%rsp)
 21d461e:	48 c7 84 24 a0 c4 05 00 00 00 00 00 	movq   $0x0,0x5c4a0(%rsp)
 21d462a:	c6 84 24 f8 c4 05 00 00 	movb   $0x0,0x5c4f8(%rsp)
 21d4632:	48 8d bc 24 a0 36 00 00 	lea    0x36a0(%rsp),%rdi
 21d463a:	48 8d 74 24 0f       	lea    0xf(%rsp),%rsi
 21d463f:	c5 f8 77             	vzeroupper
 21d4642:	e8 19 94 e3 ff       	call   200da60 <_ZSt15get_new_handlerv@@Base-0x1de34a8>
 21d4647:	83 bc 24 a0 36 00 00 01 	cmpl   $0x1,0x36a0(%rsp)
 21d464f:	0f 84 5e 0b 00 00    	je     21d51b3 <_ZSt15get_new_handlerv@@Base-0x1c1bd55>
 21d4655:	c5 fc 10 84 24 a8 36 00 00 	vmovups 0x36a8(%rsp),%ymm0
 21d465e:	c5 fc 11 84 24 a0 00 00 00 	vmovups %ymm0,0xa0(%rsp)
 21d4667:	c5 f8 57 c0          	vxorps %xmm0,%xmm0,%xmm0
 21d466b:	c5 f8 29 84 24 f0 00 00 00 	vmovaps %xmm0,0xf0(%rsp)
 21d4674:	48 c7 44 24 40 00 00 00 00 	movq   $0x0,0x40(%rsp)
 21d467d:	c5 f8 29 84 24 e0 00 00 00 	vmovaps %xmm0,0xe0(%rsp)
 21d4686:	c6 44 24 48 00       	movb   $0x0,0x48(%rsp)
 21d468b:	48 c7 44 24 30 00 00 00 00 	movq   $0x0,0x30(%rsp)
 21d4694:	c5 f8 29 84 24 d0 00 00 00 	vmovaps %xmm0,0xd0(%rsp)
 21d469d:	c6 44 24 38 00       	movb   $0x0,0x38(%rsp)
 21d46a2:	48 c7 44 24 20 00 00 00 00 	movq   $0x0,0x20(%rsp)
 21d46ab:	c5 f8 29 84 24 c0 00 00 00 	vmovaps %xmm0,0xc0(%rsp)
 21d46b4:	c6 44 24 28 00       	movb   $0x0,0x28(%rsp)
 21d46b9:	48 c7 44 24 10 00 00 00 00 	movq   $0x0,0x10(%rsp)
 21d46c2:	c6 44 24 18 00       	movb   $0x0,0x18(%rsp)
 21d46c7:	48 8d bc 24 d0 43 00 00 	lea    0x43d0(%rsp),%rdi
 21d46cf:	48 8d b4 24 08 2e 00 00 	lea    0x2e08(%rsp),%rsi
 21d46d7:	ba f0 02 00 00       	mov    $0x2f0,%edx
 21d46dc:	c5 f8 77             	vzeroupper
 21d46df:	41 ff d6             	call   *%r14
 21d46e2:	48 c7 84 24 08 ec 04 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x4ec08(%rsp)
 21d46ee:	48 8d bc 24 60 e6 04 00 	lea    0x4e660(%rsp),%rdi
 21d46f6:	48 8d b4 24 f8 30 00 00 	lea    0x30f8(%rsp),%rsi
 21d46fe:	ba a8 05 00 00       	mov    $0x5a8,%edx
 21d4703:	41 ff d6             	call   *%r14
 21d4706:	48 c7 84 24 68 ec 04 00 03 00 00 00 	movq   $0x3,0x4ec68(%rsp)
 21d4712:	48 8d bc 24 20 be 04 00 	lea    0x4be20(%rsp),%rdi
 21d471a:	48 8d b4 24 58 06 00 00 	lea    0x658(%rsp),%rsi
 21d4722:	ba b0 27 00 00       	mov    $0x27b0,%edx
 21d4727:	41 ff d6             	call   *%r14
 21d472a:	48 c7 84 24 a0 36 00 00 00 00 00 00 	movq   $0x0,0x36a0(%rsp)
 21d4736:	48 c7 84 24 b0 36 00 00 00 00 00 00 	movq   $0x0,0x36b0(%rsp)
 21d4742:	66 c7 84 24 b8 36 00 00 00 00 	movw   $0x0,0x36b8(%rsp)
 21d474c:	48 c7 84 24 c0 36 00 00 00 00 00 00 	movq   $0x0,0x36c0(%rsp)
 21d4758:	48 c7 84 24 d0 36 00 00 00 00 00 00 	movq   $0x0,0x36d0(%rsp)
 21d4764:	66 c7 84 24 d8 36 00 00 00 00 	movw   $0x0,0x36d8(%rsp)
 21d476e:	48 c7 84 24 e0 36 00 00 00 00 00 00 	movq   $0x0,0x36e0(%rsp)
 21d477a:	48 c7 84 24 f0 36 00 00 00 00 00 00 	movq   $0x0,0x36f0(%rsp)
 21d4786:	66 c7 84 24 f8 36 00 00 00 00 	movw   $0x0,0x36f8(%rsp)
 21d4790:	48 c7 84 24 00 37 00 00 00 00 00 00 	movq   $0x0,0x3700(%rsp)
 21d479c:	48 c7 84 24 10 37 00 00 00 00 00 00 	movq   $0x0,0x3710(%rsp)
 21d47a8:	66 c7 84 24 18 37 00 00 00 00 	movw   $0x0,0x3718(%rsp)
 21d47b2:	48 c7 84 24 20 37 00 00 00 00 00 00 	movq   $0x0,0x3720(%rsp)
 21d47be:	48 c7 84 24 30 37 00 00 00 00 00 00 	movq   $0x0,0x3730(%rsp)
 21d47ca:	66 c7 84 24 38 37 00 00 00 00 	movw   $0x0,0x3738(%rsp)
 21d47d4:	48 8d bc 24 40 37 00 00 	lea    0x3740(%rsp),%rdi
 21d47dc:	48 8d b4 24 d0 ec 04 00 	lea    0x4ecd0(%rsp),%rsi
 21d47e4:	ba c0 07 00 00       	mov    $0x7c0,%edx
 21d47e9:	41 ff d6             	call   *%r14
 21d47ec:	c5 fc 10 84 24 70 04 00 00 	vmovups 0x470(%rsp),%ymm0
 21d47f5:	c5 fc 11 84 24 00 3f 00 00 	vmovups %ymm0,0x3f00(%rsp)
 21d47fe:	c5 fc 10 84 24 90 04 00 00 	vmovups 0x490(%rsp),%ymm0
 21d4807:	c5 fc 11 84 24 20 3f 00 00 	vmovups %ymm0,0x3f20(%rsp)
 21d4810:	48 8d bc 24 40 3f 00 00 	lea    0x3f40(%rsp),%rdi
 21d4818:	48 8d b4 24 c0 01 00 00 	lea    0x1c0(%rsp),%rsi
 21d4820:	ba 90 01 00 00       	mov    $0x190,%edx
 21d4825:	c5 f8 77             	vzeroupper
 21d4828:	41 ff d6             	call   *%r14
 21d482b:	48 8d bc 24 c0 bd 00 00 	lea    0xbdc0(%rsp),%rdi
 21d4833:	48 8d b4 24 98 04 08 00 	lea    0x80498(%rsp),%rsi
 21d483b:	ba 00 00 04 00       	mov    $0x40000,%edx
 21d4840:	41 ff d6             	call   *%r14
 21d4843:	48 8d bc 24 c0 46 00 00 	lea    0x46c0(%rsp),%rdi
 21d484b:	48 8d b4 24 90 c4 06 00 	lea    0x6c490(%rsp),%rsi
 21d4853:	ba 40 2a 00 00       	mov    $0x2a40,%edx
 21d4858:	41 ff d6             	call   *%r14
 21d485b:	c4 c1 f9 6e c7       	vmovq  %r15,%xmm0
 21d4860:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 21d4865:	c5 fe 7f 84 24 00 71 00 00 	vmovdqu %ymm0,0x7100(%rsp)
 21d486e:	c5 fe 7f 84 24 20 71 00 00 	vmovdqu %ymm0,0x7120(%rsp)
 21d4877:	c5 fe 7f 84 24 40 71 00 00 	vmovdqu %ymm0,0x7140(%rsp)
 21d4880:	c5 fe 7f 84 24 60 71 00 00 	vmovdqu %ymm0,0x7160(%rsp)
 21d4889:	c5 fe 7f 84 24 80 71 00 00 	vmovdqu %ymm0,0x7180(%rsp)
 21d4892:	c5 fe 7f 84 24 a0 71 00 00 	vmovdqu %ymm0,0x71a0(%rsp)
 21d489b:	c5 fe 7f 84 24 c0 71 00 00 	vmovdqu %ymm0,0x71c0(%rsp)
 21d48a4:	c5 fe 7f 84 24 e0 71 00 00 	vmovdqu %ymm0,0x71e0(%rsp)
 21d48ad:	c5 fe 7f 84 24 00 72 00 00 	vmovdqu %ymm0,0x7200(%rsp)
 21d48b6:	c5 fe 7f 84 24 20 72 00 00 	vmovdqu %ymm0,0x7220(%rsp)
 21d48bf:	c5 fe 7f 84 24 40 72 00 00 	vmovdqu %ymm0,0x7240(%rsp)
 21d48c8:	c5 fe 7f 84 24 60 72 00 00 	vmovdqu %ymm0,0x7260(%rsp)
 21d48d1:	c5 fe 7f 84 24 80 72 00 00 	vmovdqu %ymm0,0x7280(%rsp)
 21d48da:	c5 fe 7f 84 24 a0 72 00 00 	vmovdqu %ymm0,0x72a0(%rsp)
 21d48e3:	c5 fe 7f 84 24 c0 72 00 00 	vmovdqu %ymm0,0x72c0(%rsp)
 21d48ec:	c5 fe 7f 84 24 e0 72 00 00 	vmovdqu %ymm0,0x72e0(%rsp)
 21d48f5:	c5 fe 7f 84 24 00 73 00 00 	vmovdqu %ymm0,0x7300(%rsp)
 21d48fe:	c5 fe 7f 84 24 20 73 00 00 	vmovdqu %ymm0,0x7320(%rsp)
 21d4907:	c5 fe 7f 84 24 40 73 00 00 	vmovdqu %ymm0,0x7340(%rsp)
 21d4910:	c5 fe 7f 84 24 60 73 00 00 	vmovdqu %ymm0,0x7360(%rsp)
 21d4919:	c5 fe 7f 84 24 80 73 00 00 	vmovdqu %ymm0,0x7380(%rsp)
 21d4922:	c5 fe 7f 84 24 a0 73 00 00 	vmovdqu %ymm0,0x73a0(%rsp)
 21d492b:	c5 fe 7f 84 24 c0 73 00 00 	vmovdqu %ymm0,0x73c0(%rsp)
 21d4934:	c5 fe 7f 84 24 e0 73 00 00 	vmovdqu %ymm0,0x73e0(%rsp)
 21d493d:	c5 fe 7f 84 24 00 74 00 00 	vmovdqu %ymm0,0x7400(%rsp)
 21d4946:	c5 fe 7f 84 24 20 74 00 00 	vmovdqu %ymm0,0x7420(%rsp)
 21d494f:	c5 fe 7f 84 24 40 74 00 00 	vmovdqu %ymm0,0x7440(%rsp)
 21d4958:	c5 fe 7f 84 24 60 74 00 00 	vmovdqu %ymm0,0x7460(%rsp)
 21d4961:	c5 fe 7f 84 24 80 74 00 00 	vmovdqu %ymm0,0x7480(%rsp)
 21d496a:	c5 fe 7f 84 24 a0 74 00 00 	vmovdqu %ymm0,0x74a0(%rsp)
 21d4973:	c5 fe 7f 84 24 c0 74 00 00 	vmovdqu %ymm0,0x74c0(%rsp)
 21d497c:	c5 fe 7f 84 24 e0 74 00 00 	vmovdqu %ymm0,0x74e0(%rsp)
 21d4985:	48 8d 05 b4 af ec ff 	lea    -0x13504c(%rip),%rax        # 209f940 <_ZSt15get_new_handlerv@@Base-0x1d515c8>
 21d498c:	c4 e1 f9 6e c8       	vmovq  %rax,%xmm1
 21d4991:	c4 e2 7d 59 c9       	vpbroadcastq %xmm1,%ymm1
 21d4996:	c5 fe 7f 8c 24 00 75 00 00 	vmovdqu %ymm1,0x7500(%rsp)
 21d499f:	c5 fe 7f 8c 24 20 75 00 00 	vmovdqu %ymm1,0x7520(%rsp)
 21d49a8:	c5 fe 7f 8c 24 40 75 00 00 	vmovdqu %ymm1,0x7540(%rsp)
 21d49b1:	c5 fe 7f 8c 24 60 75 00 00 	vmovdqu %ymm1,0x7560(%rsp)
 21d49ba:	c5 fe 7f 8c 24 80 75 00 00 	vmovdqu %ymm1,0x7580(%rsp)
 21d49c3:	c5 fe 7f 8c 24 a0 75 00 00 	vmovdqu %ymm1,0x75a0(%rsp)
 21d49cc:	c5 fe 7f 8c 24 c0 75 00 00 	vmovdqu %ymm1,0x75c0(%rsp)
 21d49d5:	c5 fe 7f 8c 24 e0 75 00 00 	vmovdqu %ymm1,0x75e0(%rsp)
 21d49de:	c5 fe 7f 8c 24 00 76 00 00 	vmovdqu %ymm1,0x7600(%rsp)
 21d49e7:	c5 fe 7f 8c 24 20 76 00 00 	vmovdqu %ymm1,0x7620(%rsp)
 21d49f0:	c5 fe 7f 8c 24 40 76 00 00 	vmovdqu %ymm1,0x7640(%rsp)
 21d49f9:	c5 fe 7f 8c 24 60 76 00 00 	vmovdqu %ymm1,0x7660(%rsp)
 21d4a02:	c5 fe 7f 8c 24 80 76 00 00 	vmovdqu %ymm1,0x7680(%rsp)
 21d4a0b:	c5 fe 7f 8c 24 a0 76 00 00 	vmovdqu %ymm1,0x76a0(%rsp)
 21d4a14:	c5 fe 7f 8c 24 c0 76 00 00 	vmovdqu %ymm1,0x76c0(%rsp)
 21d4a1d:	c5 fe 7f 8c 24 e0 76 00 00 	vmovdqu %ymm1,0x76e0(%rsp)
 21d4a26:	c5 fc 10 8c 24 70 f5 04 00 	vmovups 0x4f570(%rsp),%ymm1
 21d4a2f:	c5 fc 11 8c 24 e0 77 00 00 	vmovups %ymm1,0x77e0(%rsp)
 21d4a38:	c5 fc 10 8c 24 50 f5 04 00 	vmovups 0x4f550(%rsp),%ymm1
 21d4a41:	c5 fc 11 8c 24 c0 77 00 00 	vmovups %ymm1,0x77c0(%rsp)
 21d4a4a:	c5 fc 10 8c 24 30 f5 04 00 	vmovups 0x4f530(%rsp),%ymm1
 21d4a53:	c5 fc 11 8c 24 a0 77 00 00 	vmovups %ymm1,0x77a0(%rsp)
 21d4a5c:	c5 fc 10 8c 24 10 f5 04 00 	vmovups 0x4f510(%rsp),%ymm1
 21d4a65:	c5 fc 11 8c 24 80 77 00 00 	vmovups %ymm1,0x7780(%rsp)
 21d4a6e:	c5 fc 10 8c 24 90 f4 04 00 	vmovups 0x4f490(%rsp),%ymm1
 21d4a77:	c5 fc 10 94 24 b0 f4 04 00 	vmovups 0x4f4b0(%rsp),%ymm2
 21d4a80:	c5 fc 10 9c 24 d0 f4 04 00 	vmovups 0x4f4d0(%rsp),%ymm3
 21d4a89:	c5 fc 10 a4 24 f0 f4 04 00 	vmovups 0x4f4f0(%rsp),%ymm4
 21d4a92:	c5 fc 11 a4 24 60 77 00 00 	vmovups %ymm4,0x7760(%rsp)
 21d4a9b:	c5 fc 11 9c 24 40 77 00 00 	vmovups %ymm3,0x7740(%rsp)
 21d4aa4:	c5 fc 11 94 24 20 77 00 00 	vmovups %ymm2,0x7720(%rsp)
 21d4aad:	c5 fc 11 8c 24 00 77 00 00 	vmovups %ymm1,0x7700(%rsp)
 21d4ab6:	c5 fe 7f 84 24 00 78 00 00 	vmovdqu %ymm0,0x7800(%rsp)
 21d4abf:	c5 fe 7f 84 24 20 78 00 00 	vmovdqu %ymm0,0x7820(%rsp)
 21d4ac8:	c5 fe 7f 84 24 40 78 00 00 	vmovdqu %ymm0,0x7840(%rsp)
 21d4ad1:	c5 fe 7f 84 24 60 78 00 00 	vmovdqu %ymm0,0x7860(%rsp)
 21d4ada:	c5 fe 7f 84 24 80 78 00 00 	vmovdqu %ymm0,0x7880(%rsp)
 21d4ae3:	c5 fe 7f 84 24 a0 78 00 00 	vmovdqu %ymm0,0x78a0(%rsp)
 21d4aec:	c5 fe 7f 84 24 c0 78 00 00 	vmovdqu %ymm0,0x78c0(%rsp)
 21d4af5:	c5 fe 7f 84 24 e0 78 00 00 	vmovdqu %ymm0,0x78e0(%rsp)
 21d4afe:	c5 fe 7f 84 24 00 79 00 00 	vmovdqu %ymm0,0x7900(%rsp)
 21d4b07:	c5 fe 7f 84 24 20 79 00 00 	vmovdqu %ymm0,0x7920(%rsp)
 21d4b10:	c5 fe 7f 84 24 40 79 00 00 	vmovdqu %ymm0,0x7940(%rsp)
 21d4b19:	c5 fe 7f 84 24 60 79 00 00 	vmovdqu %ymm0,0x7960(%rsp)
 21d4b22:	c5 fe 7f 84 24 80 79 00 00 	vmovdqu %ymm0,0x7980(%rsp)
 21d4b2b:	c5 fe 7f 84 24 a0 79 00 00 	vmovdqu %ymm0,0x79a0(%rsp)
 21d4b34:	c5 fe 7f 84 24 c0 79 00 00 	vmovdqu %ymm0,0x79c0(%rsp)
 21d4b3d:	c5 fe 7f 84 24 e0 79 00 00 	vmovdqu %ymm0,0x79e0(%rsp)
 21d4b46:	c5 fe 7f 84 24 00 7a 00 00 	vmovdqu %ymm0,0x7a00(%rsp)
 21d4b4f:	c5 fe 7f 84 24 20 7a 00 00 	vmovdqu %ymm0,0x7a20(%rsp)
 21d4b58:	c5 fe 7f 84 24 40 7a 00 00 	vmovdqu %ymm0,0x7a40(%rsp)
 21d4b61:	c5 fe 7f 84 24 60 7a 00 00 	vmovdqu %ymm0,0x7a60(%rsp)
 21d4b6a:	c5 fe 7f 84 24 80 7a 00 00 	vmovdqu %ymm0,0x7a80(%rsp)
 21d4b73:	c5 fe 7f 84 24 a0 7a 00 00 	vmovdqu %ymm0,0x7aa0(%rsp)
 21d4b7c:	c5 fe 7f 84 24 c0 7a 00 00 	vmovdqu %ymm0,0x7ac0(%rsp)
 21d4b85:	c5 fe 7f 84 24 e0 7a 00 00 	vmovdqu %ymm0,0x7ae0(%rsp)
 21d4b8e:	c5 fe 7f 84 24 00 7b 00 00 	vmovdqu %ymm0,0x7b00(%rsp)
 21d4b97:	c5 fe 7f 84 24 20 7b 00 00 	vmovdqu %ymm0,0x7b20(%rsp)
 21d4ba0:	c5 fe 7f 84 24 40 7b 00 00 	vmovdqu %ymm0,0x7b40(%rsp)
 21d4ba9:	c5 fe 7f 84 24 60 7b 00 00 	vmovdqu %ymm0,0x7b60(%rsp)
 21d4bb2:	c5 fe 7f 84 24 80 7b 00 00 	vmovdqu %ymm0,0x7b80(%rsp)
 21d4bbb:	c5 fe 7f 84 24 a0 7b 00 00 	vmovdqu %ymm0,0x7ba0(%rsp)
 21d4bc4:	c5 fe 7f 84 24 c0 7b 00 00 	vmovdqu %ymm0,0x7bc0(%rsp)
 21d4bcd:	c5 fe 7f 84 24 e0 7b 00 00 	vmovdqu %ymm0,0x7be0(%rsp)
 21d4bd6:	c5 fc 10 8c 24 50 05 00 00 	vmovups 0x550(%rsp),%ymm1
 21d4bdf:	c5 fc 10 94 24 70 05 00 00 	vmovups 0x570(%rsp),%ymm2
 21d4be8:	c5 fc 10 9c 24 90 05 00 00 	vmovups 0x590(%rsp),%ymm3
 21d4bf1:	c5 fc 10 a4 24 b0 05 00 00 	vmovups 0x5b0(%rsp),%ymm4
 21d4bfa:	c5 fc 11 a4 24 60 7c 00 00 	vmovups %ymm4,0x7c60(%rsp)
 21d4c03:	c5 fc 11 9c 24 40 7c 00 00 	vmovups %ymm3,0x7c40(%rsp)
 21d4c0c:	c5 fc 11 94 24 20 7c 00 00 	vmovups %ymm2,0x7c20(%rsp)
 21d4c15:	c5 fc 11 8c 24 00 7c 00 00 	vmovups %ymm1,0x7c00(%rsp)
 21d4c1e:	c5 fe 7f 84 24 80 7c 00 00 	vmovdqu %ymm0,0x7c80(%rsp)
 21d4c27:	c5 fe 7f 84 24 a0 7c 00 00 	vmovdqu %ymm0,0x7ca0(%rsp)
 21d4c30:	c5 fe 7f 84 24 c0 7c 00 00 	vmovdqu %ymm0,0x7cc0(%rsp)
 21d4c39:	c5 fe 7f 84 24 e0 7c 00 00 	vmovdqu %ymm0,0x7ce0(%rsp)
 21d4c42:	48 8d bc 24 8d 7d 00 00 	lea    0x7d8d(%rsp),%rdi
 21d4c4a:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d4c4e:	c5 fe 7f 84 24 00 7d 00 00 	vmovdqu %ymm0,0x7d00(%rsp)
 21d4c57:	c5 fe 7f 84 24 20 7d 00 00 	vmovdqu %ymm0,0x7d20(%rsp)
 21d4c60:	c5 fe 7f 84 24 40 7d 00 00 	vmovdqu %ymm0,0x7d40(%rsp)
 21d4c69:	c5 fe 7f 84 24 60 7d 00 00 	vmovdqu %ymm0,0x7d60(%rsp)
 21d4c72:	c5 fe 7f 84 24 6d 7d 00 00 	vmovdqu %ymm0,0x7d6d(%rsp)
 21d4c7b:	48 8d b4 24 95 c4 07 00 	lea    0x7c495(%rsp),%rsi
 21d4c83:	ba 03 40 00 00       	mov    $0x4003,%edx
 21d4c88:	c5 f8 77             	vzeroupper
 21d4c8b:	41 ff d6             	call   *%r14
 21d4c8e:	c6 84 24 b4 bd 00 00 00 	movb   $0x0,0xbdb4(%rsp)
 21d4c96:	48 c7 84 24 90 bd 00 00 00 00 00 00 	movq   $0x0,0xbd90(%rsp)
 21d4ca2:	c7 84 24 97 bd 00 00 00 00 00 00 	movl   $0x0,0xbd97(%rsp)
 21d4cad:	c5 f9 ef c0          	vpxor  %xmm0,%xmm0,%xmm0
 21d4cb1:	c5 f9 7f 84 24 a0 bd 00 00 	vmovdqa %xmm0,0xbda0(%rsp)
 21d4cba:	c5 fc 10 84 24 00 01 00 00 	vmovups 0x100(%rsp),%ymm0
 21d4cc3:	c5 fc 11 84 24 30 ec 04 00 	vmovups %ymm0,0x4ec30(%rsp)
 21d4ccc:	c5 fc 10 84 24 10 01 00 00 	vmovups 0x110(%rsp),%ymm0
 21d4cd5:	c5 fc 11 84 24 40 ec 04 00 	vmovups %ymm0,0x4ec40(%rsp)
 21d4cde:	c7 84 24 60 ec 04 00 00 00 00 00 	movl   $0x0,0x4ec60(%rsp)
 21d4ce9:	c6 84 24 64 ec 04 00 00 	movb   $0x0,0x4ec64(%rsp)
 21d4cf1:	48 c7 84 24 00 41 00 00 00 00 00 00 	movq   $0x0,0x4100(%rsp)
 21d4cfd:	48 c7 84 24 08 41 00 00 01 00 00 00 	movq   $0x1,0x4108(%rsp)
 21d4d09:	48 c7 84 24 10 41 00 00 00 00 00 00 	movq   $0x0,0x4110(%rsp)
 21d4d15:	c5 fc 10 84 24 b0 04 00 00 	vmovups 0x4b0(%rsp),%ymm0
 21d4d1e:	c5 fc 10 8c 24 d0 04 00 00 	vmovups 0x4d0(%rsp),%ymm1
 21d4d27:	c5 fc 10 94 24 f0 04 00 00 	vmovups 0x4f0(%rsp),%ymm2
 21d4d30:	c5 fc 10 9c 24 10 05 00 00 	vmovups 0x510(%rsp),%ymm3
 21d4d39:	c5 fc 11 84 24 18 41 00 00 	vmovups %ymm0,0x4118(%rsp)
 21d4d42:	c5 fc 11 8c 24 38 41 00 00 	vmovups %ymm1,0x4138(%rsp)
 21d4d4b:	c5 fc 11 94 24 58 41 00 00 	vmovups %ymm2,0x4158(%rsp)
 21d4d54:	c5 fc 11 9c 24 78 41 00 00 	vmovups %ymm3,0x4178(%rsp)
 21d4d5d:	c5 fc 10 84 24 30 05 00 00 	vmovups 0x530(%rsp),%ymm0
 21d4d66:	c5 fc 11 84 24 98 41 00 00 	vmovups %ymm0,0x4198(%rsp)
 21d4d6f:	c7 84 24 b8 41 00 00 00 00 80 00 	movl   $0x800000,0x41b8(%rsp)
 21d4d7a:	c5 f8 28 84 24 90 00 00 00 	vmovaps 0x90(%rsp),%xmm0
 21d4d83:	c5 f8 29 84 24 d0 e5 04 00 	vmovaps %xmm0,0x4e5d0(%rsp)
 21d4d8c:	c5 fc 10 84 24 80 01 00 00 	vmovups 0x180(%rsp),%ymm0
 21d4d95:	c5 fc 11 84 24 70 ec 04 00 	vmovups %ymm0,0x4ec70(%rsp)
 21d4d9e:	c5 fc 10 84 24 98 01 00 00 	vmovups 0x198(%rsp),%ymm0
 21d4da7:	c5 fc 11 84 24 88 ec 04 00 	vmovups %ymm0,0x4ec88(%rsp)
 21d4db0:	c5 fc 10 84 24 f0 05 00 00 	vmovups 0x5f0(%rsp),%ymm0
 21d4db9:	c5 fc 10 8c 24 10 06 00 00 	vmovups 0x610(%rsp),%ymm1
 21d4dc2:	c5 fc 10 94 24 30 06 00 00 	vmovups 0x630(%rsp),%ymm2
 21d4dcb:	c5 fc 11 84 24 e0 e5 04 00 	vmovups %ymm0,0x4e5e0(%rsp)
 21d4dd4:	c5 fc 11 8c 24 00 e6 04 00 	vmovups %ymm1,0x4e600(%rsp)
 21d4ddd:	c5 fc 11 94 24 20 e6 04 00 	vmovups %ymm2,0x4e620(%rsp)
 21d4de6:	c5 fc 10 84 24 30 01 00 00 	vmovups 0x130(%rsp),%ymm0
 21d4def:	c5 fc 11 84 24 c0 bd 04 00 	vmovups %ymm0,0x4bdc0(%rsp)
 21d4df8:	c5 fc 10 84 24 50 01 00 00 	vmovups 0x150(%rsp),%ymm0
 21d4e01:	c5 fc 11 84 24 e0 bd 04 00 	vmovups %ymm0,0x4bde0(%rsp)
 21d4e0a:	48 8b 84 24 70 01 00 00 	mov    0x170(%rsp),%rax
 21d4e12:	48 89 84 24 00 be 04 00 	mov    %rax,0x4be00(%rsp)
 21d4e1a:	48 c7 84 24 08 be 04 00 00 00 00 00 	movq   $0x0,0x4be08(%rsp)
 21d4e26:	48 c7 84 24 10 be 04 00 40 83 00 00 	movq   $0x8340,0x4be10(%rsp)
 21d4e32:	c6 84 24 18 be 04 00 00 	movb   $0x0,0x4be18(%rsp)
 21d4e3a:	48 c7 84 24 d0 40 00 00 ff ff ff ff 	movq   $0xffffffffffffffff,0x40d0(%rsp)
 21d4e46:	c5 f8 10 44 24 7c    	vmovups 0x7c(%rsp),%xmm0
 21d4e4c:	c5 f8 11 84 24 ec 40 00 00 	vmovups %xmm0,0x40ec(%rsp)
 21d4e55:	c5 f8 28 44 24 70    	vmovaps 0x70(%rsp),%xmm0
 21d4e5b:	c5 f8 29 84 24 e0 40 00 00 	vmovaps %xmm0,0x40e0(%rsp)
 21d4e64:	c5 fc 10 84 24 d0 05 00 00 	vmovups 0x5d0(%rsp),%ymm0
 21d4e6d:	c5 fc 11 84 24 a8 ec 04 00 	vmovups %ymm0,0x4eca8(%rsp)
 21d4e76:	c6 84 24 c8 ec 04 00 00 	movb   $0x0,0x4ecc8(%rsp)
 21d4e7e:	c5 fc 10 84 24 a0 00 00 00 	vmovups 0xa0(%rsp),%ymm0
 21d4e87:	c5 fc 11 84 24 40 e6 04 00 	vmovups %ymm0,0x4e640(%rsp)
 21d4e90:	c5 fc 10 84 24 90 c4 05 00 	vmovups 0x5c490(%rsp),%ymm0
 21d4e99:	c5 fc 10 8c 24 b0 c4 05 00 	vmovups 0x5c4b0(%rsp),%ymm1
 21d4ea2:	c5 fc 10 94 24 d0 c4 05 00 	vmovups 0x5c4d0(%rsp),%ymm2
 21d4eab:	c5 fc 10 9c 24 e0 c4 05 00 	vmovups 0x5c4e0(%rsp),%ymm3
 21d4eb4:	c5 fc 11 9c 24 10 42 00 00 	vmovups %ymm3,0x4210(%rsp)
 21d4ebd:	c5 fc 11 94 24 00 42 00 00 	vmovups %ymm2,0x4200(%rsp)
 21d4ec6:	c5 fc 11 8c 24 e0 41 00 00 	vmovups %ymm1,0x41e0(%rsp)
 21d4ecf:	c5 fc 11 84 24 c0 41 00 00 	vmovups %ymm0,0x41c0(%rsp)
 21d4ed8:	48 c7 84 24 30 42 00 00 00 00 00 00 	movq   $0x0,0x4230(%rsp)
 21d4ee4:	48 c7 84 24 38 42 00 00 01 00 00 00 	movq   $0x1,0x4238(%rsp)
 21d4ef0:	c5 f0 57 c9          	vxorps %xmm1,%xmm1,%xmm1
 21d4ef4:	c5 f8 29 8c 24 40 42 00 00 	vmovaps %xmm1,0x4240(%rsp)
 21d4efd:	48 c7 84 24 50 42 00 00 01 00 00 00 	movq   $0x1,0x4250(%rsp)
 21d4f09:	48 c7 84 24 58 42 00 00 00 00 00 00 	movq   $0x0,0x4258(%rsp)
 21d4f15:	c5 f8 28 84 24 f0 00 00 00 	vmovaps 0xf0(%rsp),%xmm0
 21d4f1e:	c5 f8 29 84 24 60 42 00 00 	vmovaps %xmm0,0x4260(%rsp)
 21d4f27:	0f b6 44 24 48       	movzbl 0x48(%rsp),%eax
 21d4f2c:	88 84 24 78 42 00 00 	mov    %al,0x4278(%rsp)
 21d4f33:	48 8b 44 24 40       	mov    0x40(%rsp),%rax
 21d4f38:	48 89 84 24 70 42 00 00 	mov    %rax,0x4270(%rsp)
 21d4f40:	c6 84 24 7d 42 00 00 00 	movb   $0x0,0x427d(%rsp)
 21d4f48:	c7 84 24 79 42 00 00 00 00 00 00 	movl   $0x0,0x4279(%rsp)
 21d4f53:	c6 84 24 82 42 00 00 00 	movb   $0x0,0x4282(%rsp)
 21d4f5b:	c7 84 24 7e 42 00 00 00 00 00 00 	movl   $0x0,0x427e(%rsp)
 21d4f66:	c7 84 24 88 42 00 00 00 00 00 00 	movl   $0x0,0x4288(%rsp)
 21d4f71:	48 c7 84 24 90 42 00 00 00 00 00 00 	movq   $0x0,0x4290(%rsp)
 21d4f7d:	48 c7 84 24 98 42 00 00 01 00 00 00 	movq   $0x1,0x4298(%rsp)
 21d4f89:	c5 f8 29 8c 24 a0 42 00 00 	vmovaps %xmm1,0x42a0(%rsp)
 21d4f92:	48 c7 84 24 b0 42 00 00 01 00 00 00 	movq   $0x1,0x42b0(%rsp)
 21d4f9e:	48 c7 84 24 b8 42 00 00 00 00 00 00 	movq   $0x0,0x42b8(%rsp)
 21d4faa:	c5 f8 28 84 24 e0 00 00 00 	vmovaps 0xe0(%rsp),%xmm0
 21d4fb3:	c5 f8 29 84 24 c0 42 00 00 	vmovaps %xmm0,0x42c0(%rsp)
 21d4fbc:	0f b6 44 24 38       	movzbl 0x38(%rsp),%eax
 21d4fc1:	88 84 24 d8 42 00 00 	mov    %al,0x42d8(%rsp)
 21d4fc8:	48 8b 44 24 30       	mov    0x30(%rsp),%rax
 21d4fcd:	48 89 84 24 d0 42 00 00 	mov    %rax,0x42d0(%rsp)
 21d4fd5:	c6 84 24 dd 42 00 00 00 	movb   $0x0,0x42dd(%rsp)
 21d4fdd:	c7 84 24 d9 42 00 00 00 00 00 00 	movl   $0x0,0x42d9(%rsp)
 21d4fe8:	c6 84 24 e2 42 00 00 00 	movb   $0x0,0x42e2(%rsp)
 21d4ff0:	c7 84 24 de 42 00 00 00 00 00 00 	movl   $0x0,0x42de(%rsp)
 21d4ffb:	c7 84 24 e8 42 00 00 00 00 00 00 	movl   $0x0,0x42e8(%rsp)
 21d5006:	48 c7 84 24 f0 42 00 00 00 00 00 00 	movq   $0x0,0x42f0(%rsp)
 21d5012:	48 c7 84 24 f8 42 00 00 01 00 00 00 	movq   $0x1,0x42f8(%rsp)
 21d501e:	c5 f8 29 8c 24 00 43 00 00 	vmovaps %xmm1,0x4300(%rsp)
 21d5027:	48 c7 84 24 10 43 00 00 01 00 00 00 	movq   $0x1,0x4310(%rsp)
 21d5033:	48 c7 84 24 18 43 00 00 00 00 00 00 	movq   $0x0,0x4318(%rsp)
 21d503f:	c5 f8 28 84 24 d0 00 00 00 	vmovaps 0xd0(%rsp),%xmm0
 21d5048:	c5 f8 29 84 24 20 43 00 00 	vmovaps %xmm0,0x4320(%rsp)
 21d5051:	0f b6 44 24 28       	movzbl 0x28(%rsp),%eax
 21d5056:	88 84 24 38 43 00 00 	mov    %al,0x4338(%rsp)
 21d505d:	48 8b 44 24 20       	mov    0x20(%rsp),%rax
 21d5062:	48 89 84 24 30 43 00 00 	mov    %rax,0x4330(%rsp)
 21d506a:	c6 84 24 3d 43 00 00 00 	movb   $0x0,0x433d(%rsp)
 21d5072:	c7 84 24 39 43 00 00 00 00 00 00 	movl   $0x0,0x4339(%rsp)
 21d507d:	c6 84 24 42 43 00 00 00 	movb   $0x0,0x4342(%rsp)
 21d5085:	c7 84 24 3e 43 00 00 00 00 00 00 	movl   $0x0,0x433e(%rsp)
 21d5090:	c7 84 24 48 43 00 00 00 00 00 00 	movl   $0x0,0x4348(%rsp)
 21d509b:	48 c7 84 24 50 43 00 00 00 00 00 00 	movq   $0x0,0x4350(%rsp)
 21d50a7:	48 c7 84 24 58 43 00 00 01 00 00 00 	movq   $0x1,0x4358(%rsp)
 21d50b3:	c5 f8 29 8c 24 60 43 00 00 	vmovaps %xmm1,0x4360(%rsp)
 21d50bc:	48 c7 84 24 70 43 00 00 01 00 00 00 	movq   $0x1,0x4370(%rsp)
 21d50c8:	48 c7 84 24 78 43 00 00 00 00 00 00 	movq   $0x0,0x4378(%rsp)
 21d50d4:	c5 f9 6f 84 24 c0 00 00 00 	vmovdqa 0xc0(%rsp),%xmm0
 21d50dd:	c5 f9 7f 84 24 80 43 00 00 	vmovdqa %xmm0,0x4380(%rsp)
 21d50e6:	0f b6 44 24 18       	movzbl 0x18(%rsp),%eax
 21d50eb:	88 84 24 98 43 00 00 	mov    %al,0x4398(%rsp)
 21d50f2:	48 8b 44 24 10       	mov    0x10(%rsp),%rax
 21d50f7:	48 89 84 24 90 43 00 00 	mov    %rax,0x4390(%rsp)
 21d50ff:	c6 84 24 9d 43 00 00 00 	movb   $0x0,0x439d(%rsp)
 21d5107:	c7 84 24 99 43 00 00 00 00 00 00 	movl   $0x0,0x4399(%rsp)
 21d5112:	c6 84 24 a2 43 00 00 00 	movb   $0x0,0x43a2(%rsp)
 21d511a:	c7 84 24 9e 43 00 00 00 00 00 00 	movl   $0x0,0x439e(%rsp)
 21d5125:	c7 84 24 a8 43 00 00 00 00 00 00 	movl   $0x0,0x43a8(%rsp)
 21d5130:	48 c7 84 24 b0 43 00 00 00 00 00 00 	movq   $0x0,0x43b0(%rsp)
 21d513c:	48 c7 84 24 b8 43 00 00 08 00 00 00 	movq   $0x8,0x43b8(%rsp)
 21d5148:	48 c7 84 24 c0 43 00 00 00 00 00 00 	movq   $0x0,0x43c0(%rsp)
 21d5154:	66 c7 84 24 c8 43 00 00 01 00 	movw   $0x1,0x43c8(%rsp)
 21d515e:	bf 30 b6 04 00       	mov    $0x4b630,%edi
 21d5163:	be 10 00 00 00       	mov    $0x10,%esi
 21d5168:	c5 f8 77             	vzeroupper
 21d516b:	ff 15 87 50 e8 01    	call   *0x1e85087(%rip)        # 405a1f8 <__register_atfork@plt+0x1790c8>
 21d5171:	48 85 c0             	test   %rax,%rax
 21d5174:	74 2b                	je     21d51a1 <_ZSt15get_new_handlerv@@Base-0x1c1bd67>
 21d5176:	48 8d b4 24 a0 36 00 00 	lea    0x36a0(%rsp),%rsi
 21d517e:	ba 30 b6 04 00       	mov    $0x4b630,%edx
 21d5183:	48 89 c7             	mov    %rax,%rdi
 21d5186:	48 89 c3             	mov    %rax,%rbx
 21d5189:	ff 15 d1 50 e8 01    	call   *0x1e850d1(%rip)        # 405a260 <__register_atfork@plt+0x179130>
 21d518f:	48 89 d8             	mov    %rbx,%rax
 21d5192:	48 81 c4 98 04 0c 00 	add    $0xc0498,%rsp
 21d5199:	5b                   	pop    %rbx
 21d519a:	41 5c                	pop    %r12
 21d519c:	41 5e                	pop    %r14
 21d519e:	41 5f                	pop    %r15
 21d51a0:	c3                   	ret
 21d51a1:	bf 10 00 00 00       	mov    $0x10,%edi
 21d51a6:	be 30 b6 04 00       	mov    $0x4b630,%esi
 21d51ab:	ff 15 bf 50 e8 01    	call   *0x1e850bf(%rip)        # 405a270 <__register_atfork@plt+0x179140>
 21d51b1:	eb 6c                	jmp    21d521f <_ZSt15get_new_handlerv@@Base-0x1c1bce9>
 21d51b3:	8b 84 24 a4 36 00 00 	mov    0x36a4(%rsp),%eax
 21d51ba:	89 84 24 a0 00 00 00 	mov    %eax,0xa0(%rsp)
 21d51c1:	48 8d 3d 3e 90 9e fe 	lea    -0x1616fc2(%rip),%rdi        # bbe206 <_ZSt15get_new_handlerv@@Base-0x3232d02>
 21d51c8:	48 8d 0d 69 5e d5 01 	lea    0x1d55e69(%rip),%rcx        # 3f2b038 <__register_atfork@plt+0x49f08>
 21d51cf:	4c 8d 05 6a 64 d5 01 	lea    0x1d5646a(%rip),%r8        # 3f2b640 <__register_atfork@plt+0x4a510>
 21d51d6:	48 8d 94 24 a0 00 00 00 	lea    0xa0(%rsp),%rdx
 21d51de:	be 2b 00 00 00       	mov    $0x2b,%esi
 21d51e3:	ff 15 2f 51 e8 01    	call   *0x1e8512f(%rip)        # 405a318 <__register_atfork@plt+0x1791e8>
 21d51e9:	eb 34                	jmp    21d521f <_ZSt15get_new_handlerv@@Base-0x1c1bce9>
 21d51eb:	bf 01 00 00 00       	mov    $0x1,%edi
 21d51f0:	be ff ff 00 00       	mov    $0xffff,%esi
 21d51f5:	ff 15 ed 4f e8 01    	call   *0x1e84fed(%rip)        # 405a1e8 <__register_atfork@plt+0x1790b8>
 21d51fb:	eb 22                	jmp    21d521f <_ZSt15get_new_handlerv@@Base-0x1c1bce9>
 21d51fd:	bf 01 00 00 00       	mov    $0x1,%edi
 21d5202:	be 00 20 00 00       	mov    $0x2000,%esi
 21d5207:	ff 15 db 4f e8 01    	call   *0x1e84fdb(%rip)        # 405a1e8 <__register_atfork@plt+0x1790b8>
 21d520d:	eb 10                	jmp    21d521f <_ZSt15get_new_handlerv@@Base-0x1c1bce9>
 21d520f:	bf 04 00 00 00       	mov    $0x4,%edi
 21d5214:	be 00 04 00 00       	mov    $0x400,%esi
 21d5219:	ff 15 c9 4f e8 01    	call   *0x1e84fc9(%rip)        # 405a1e8 <__register_atfork@plt+0x1790b8>
 21d521f:	0f 0b                	ud2
 21d5221:	48 89 c3             	mov    %rax,%rbx
 21d5224:	4c 89 ff             	mov    %r15,%rdi
 21d5227:	ff 15 6b 4f e8 01    	call   *0x1e84f6b(%rip)        # 405a198 <__register_atfork@plt+0x179068>
 21d522d:	eb 03                	jmp    21d5232 <_ZSt15get_new_handlerv@@Base-0x1c1bcd6>
 21d522f:	48 89 c3             	mov    %rax,%rbx
 21d5232:	4c 89 f7             	mov    %r14,%rdi
 21d5235:	ff 15 5d 4f e8 01    	call   *0x1e84f5d(%rip)        # 405a198 <__register_atfork@plt+0x179068>
 21d523b:	eb 27                	jmp    21d5264 <_ZSt15get_new_handlerv@@Base-0x1c1bca4>
 21d523d:	48 89 c3             	mov    %rax,%rbx
 21d5240:	eb 22                	jmp    21d5264 <_ZSt15get_new_handlerv@@Base-0x1c1bca4>
 21d5242:	48 89 c3             	mov    %rax,%rbx
 21d5245:	eb 37                	jmp    21d527e <_ZSt15get_new_handlerv@@Base-0x1c1bc8a>
 21d5247:	48 89 c3             	mov    %rax,%rbx
 21d524a:	48 8d bc 24 90 c4 05 00 	lea    0x5c490(%rsp),%rdi
 21d5252:	e8 89 2a ff ff       	call   21c7ce0 <_ZSt15get_new_handlerv@@Base-0x1c29228>
 21d5257:	48 8d bc 24 c0 01 00 00 	lea    0x1c0(%rsp),%rdi
 21d525f:	e8 1c 14 ff ff       	call   21c6680 <_ZSt15get_new_handlerv@@Base-0x1c2a888>
 21d5264:	48 8d bc 24 58 06 00 00 	lea    0x658(%rsp),%rdi
 21d526c:	e8 8f 13 ff ff       	call   21c6600 <_ZSt15get_new_handlerv@@Base-0x1c2a908>
 21d5271:	48 8d bc 24 f8 30 00 00 	lea    0x30f8(%rsp),%rdi
 21d5279:	e8 e2 f4 fe ff       	call   21c4760 <_ZSt15get_new_handlerv@@Base-0x1c2c7a8>
 21d527e:	48 8d bc 24 08 2e 00 00 	lea    0x2e08(%rsp),%rdi
 21d5286:	e8 d5 b9 fe ff       	call   21c0c60 <_ZSt15get_new_handlerv@@Base-0x1c302a8>
 21d528b:	eb 16                	jmp    21d52a3 <_ZSt15get_new_handlerv@@Base-0x1c1bc65>
 21d528d:	ff 15 3d 50 e8 01    	call   *0x1e8503d(%rip)        # 405a2d0 <__register_atfork@plt+0x1791a0>
 21d5293:	48 89 c3             	mov    %rax,%rbx
 21d5296:	48 8d bc 24 a0 36 00 00 	lea    0x36a0(%rsp),%rdi
 21d529e:	e8 ad fc fe ff       	call   21c4f50 <_ZSt15get_new_handlerv@@Base-0x1c2bfb8>
 21d52a3:	48 89 df             	mov    %rbx,%rdi
 21d52a6:	e8 e5 a8 d0 01       	call   3edfb90 <_Unwind_Resume@plt>
 21d52ab:	ff 15 1f 50 e8 01    	call   *0x1e8501f(%rip)        # 405a2d0 <__register_atfork@plt+0x1791a0>
