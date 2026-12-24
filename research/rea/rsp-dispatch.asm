
/var/lib/flatpak/app/io.github.gopher64.gopher64/x86_64/stable/c4b0905eca3ba4e065a7ddf2ad32535377f06fe1d0ae89f0d8327259561074ee/files/bin/gopher64:     file format elf64-x86-64


Disassembly of section .text:

0000000001f61590 <_ZSt15get_new_handlerv@@Base-0x1e8f978>:
 1f61590:	48 8d 05 a1 db ff ff 	lea    -0x245f(%rip),%rax        # 1f5f138 <_ZSt15get_new_handlerv@@Base-0x1e91dd0>
 1f61597:	48 89 87 60 3c 00 00 	mov    %rax,0x3c60(%rdi)
 1f6159e:	48 89 87 68 3c 00 00 	mov    %rax,0x3c68(%rdi)
 1f615a5:	48 8d 0d 04 d2 ff ff 	lea    -0x2dfc(%rip),%rcx        # 1f5e7b0 <_ZSt15get_new_handlerv@@Base-0x1e92758>
 1f615ac:	48 89 8f 70 3c 00 00 	mov    %rcx,0x3c70(%rdi)
 1f615b3:	48 8d 0d 46 d3 ff ff 	lea    -0x2cba(%rip),%rcx        # 1f5e900 <_ZSt15get_new_handlerv@@Base-0x1e92608>
 1f615ba:	48 89 8f 78 3c 00 00 	mov    %rcx,0x3c78(%rdi)
 1f615c1:	48 8d 0d e8 aa 0c 00 	lea    0xcaae8(%rip),%rcx        # 202c0b0 <_ZSt15get_new_handlerv@@Base-0x1dc4e58>
 1f615c8:	48 89 8f 80 3c 00 00 	mov    %rcx,0x3c80(%rdi)
 1f615cf:	48 8d 0d 4a ab 0c 00 	lea    0xcab4a(%rip),%rcx        # 202c120 <_ZSt15get_new_handlerv@@Base-0x1dc4de8>
 1f615d6:	48 89 8f 88 3c 00 00 	mov    %rcx,0x3c88(%rdi)
 1f615dd:	48 8d 0d 2c c2 0c 00 	lea    0xcc22c(%rip),%rcx        # 202d810 <_ZSt15get_new_handlerv@@Base-0x1dc36f8>
 1f615e4:	48 89 8f 90 3c 00 00 	mov    %rcx,0x3c90(%rdi)
 1f615eb:	48 8d 0d be c1 0c 00 	lea    0xcc1be(%rip),%rcx        # 202d7b0 <_ZSt15get_new_handlerv@@Base-0x1dc3758>
 1f615f2:	48 89 8f 98 3c 00 00 	mov    %rcx,0x3c98(%rdi)
 1f615f9:	48 8d 0d 90 e6 ff ff 	lea    -0x1970(%rip),%rcx        # 1f5fc90 <_ZSt15get_new_handlerv@@Base-0x1e91278>
 1f61600:	48 89 8f a0 3c 00 00 	mov    %rcx,0x3ca0(%rdi)
 1f61607:	48 89 8f a8 3c 00 00 	mov    %rcx,0x3ca8(%rdi)
 1f6160e:	48 8d 0d fb e7 ff ff 	lea    -0x1805(%rip),%rcx        # 1f5fe10 <_ZSt15get_new_handlerv@@Base-0x1e910f8>
 1f61615:	48 89 8f b0 3c 00 00 	mov    %rcx,0x3cb0(%rdi)
 1f6161c:	48 8d 0d dd e8 ff ff 	lea    -0x1723(%rip),%rcx        # 1f5ff00 <_ZSt15get_new_handlerv@@Base-0x1e91008>
 1f61623:	48 89 8f b8 3c 00 00 	mov    %rcx,0x3cb8(%rdi)
 1f6162a:	48 8d 0d 7f e6 ff ff 	lea    -0x1981(%rip),%rcx        # 1f5fcb0 <_ZSt15get_new_handlerv@@Base-0x1e91258>
 1f61631:	48 89 8f c0 3c 00 00 	mov    %rcx,0x3cc0(%rdi)
 1f61638:	48 8d 0d 31 db ff ff 	lea    -0x24cf(%rip),%rcx        # 1f5f170 <_ZSt15get_new_handlerv@@Base-0x1e91d98>
 1f6163f:	48 89 8f c8 3c 00 00 	mov    %rcx,0x3cc8(%rdi)
 1f61646:	48 8d 0d 93 e8 ff ff 	lea    -0x176d(%rip),%rcx        # 1f5fee0 <_ZSt15get_new_handlerv@@Base-0x1e91028>
 1f6164d:	48 89 8f d0 3c 00 00 	mov    %rcx,0x3cd0(%rdi)
 1f61654:	48 8d 0d 65 d9 ff ff 	lea    -0x269b(%rip),%rcx        # 1f5efc0 <_ZSt15get_new_handlerv@@Base-0x1e91f48>
 1f6165b:	48 89 8f d8 3c 00 00 	mov    %rcx,0x3cd8(%rdi)
 1f61662:	c4 e1 f9 6e c0       	vmovq  %rax,%xmm0
 1f61667:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 1f6166c:	c5 fe 7f 87 e0 3c 00 00 	vmovdqu %ymm0,0x3ce0(%rdi)
 1f61674:	c5 fe 7f 87 00 3d 00 00 	vmovdqu %ymm0,0x3d00(%rdi)
 1f6167c:	c5 fe 7f 87 20 3d 00 00 	vmovdqu %ymm0,0x3d20(%rdi)
 1f61684:	c5 fe 7f 87 40 3d 00 00 	vmovdqu %ymm0,0x3d40(%rdi)
 1f6168c:	48 8d 0d 7d d1 ff ff 	lea    -0x2e83(%rip),%rcx        # 1f5e810 <_ZSt15get_new_handlerv@@Base-0x1e926f8>
 1f61693:	48 89 8f 60 3d 00 00 	mov    %rcx,0x3d60(%rdi)
 1f6169a:	48 8d 0d 5f a8 0c 00 	lea    0xca85f(%rip),%rcx        # 202bf00 <_ZSt15get_new_handlerv@@Base-0x1dc5008>
 1f616a1:	48 89 8f 68 3d 00 00 	mov    %rcx,0x3d68(%rdi)
 1f616a8:	48 89 87 70 3d 00 00 	mov    %rax,0x3d70(%rdi)
 1f616af:	48 8d 0d 9a a8 0c 00 	lea    0xca89a(%rip),%rcx        # 202bf50 <_ZSt15get_new_handlerv@@Base-0x1dc4fb8>
 1f616b6:	48 89 8f 78 3d 00 00 	mov    %rcx,0x3d78(%rdi)
 1f616bd:	48 8d 0d 9c d2 ff ff 	lea    -0x2d64(%rip),%rcx        # 1f5e960 <_ZSt15get_new_handlerv@@Base-0x1e925a8>
 1f616c4:	48 89 8f 80 3d 00 00 	mov    %rcx,0x3d80(%rdi)
 1f616cb:	48 8d 0d de ad 0c 00 	lea    0xcadde(%rip),%rcx        # 202c4b0 <_ZSt15get_new_handlerv@@Base-0x1dc4a58>
 1f616d2:	48 89 8f 88 3d 00 00 	mov    %rcx,0x3d88(%rdi)
 1f616d9:	48 89 87 90 3d 00 00 	mov    %rax,0x3d90(%rdi)
 1f616e0:	48 8d 0d 69 a8 0c 00 	lea    0xca869(%rip),%rcx        # 202bf50 <_ZSt15get_new_handlerv@@Base-0x1dc4fb8>
 1f616e7:	48 89 8f 98 3d 00 00 	mov    %rcx,0x3d98(%rdi)
 1f616ee:	48 8d 0d 7b d1 ff ff 	lea    -0x2e85(%rip),%rcx        # 1f5e870 <_ZSt15get_new_handlerv@@Base-0x1e92698>
 1f616f5:	48 89 8f a0 3d 00 00 	mov    %rcx,0x3da0(%rdi)
 1f616fc:	48 8d 0d dd a8 0c 00 	lea    0xca8dd(%rip),%rcx        # 202bfe0 <_ZSt15get_new_handlerv@@Base-0x1dc4f28>
 1f61703:	48 89 8f a8 3d 00 00 	mov    %rcx,0x3da8(%rdi)
 1f6170a:	48 89 87 b0 3d 00 00 	mov    %rax,0x3db0(%rdi)
 1f61711:	48 8d 0d 18 a9 0c 00 	lea    0xca918(%rip),%rcx        # 202c030 <_ZSt15get_new_handlerv@@Base-0x1dc4ed8>
 1f61718:	48 89 8f b8 3d 00 00 	mov    %rcx,0x3db8(%rdi)
 1f6171f:	c5 fe 7f 87 c0 3d 00 00 	vmovdqu %ymm0,0x3dc0(%rdi)
 1f61727:	c5 fe 7f 87 e0 3d 00 00 	vmovdqu %ymm0,0x3de0(%rdi)
 1f6172f:	c5 fe 7f 87 00 3e 00 00 	vmovdqu %ymm0,0x3e00(%rdi)
 1f61737:	c5 fe 7f 87 20 3e 00 00 	vmovdqu %ymm0,0x3e20(%rdi)
 1f6173f:	c5 fe 7f 87 40 3e 00 00 	vmovdqu %ymm0,0x3e40(%rdi)
 1f61747:	48 8d 0d 82 dd ff ff 	lea    -0x227e(%rip),%rcx        # 1f5f4d0 <_ZSt15get_new_handlerv@@Base-0x1e91a38>
 1f6174e:	48 89 8f 60 3a 00 00 	mov    %rcx,0x3a60(%rdi)
 1f61755:	48 8d 0d 24 d0 ff ff 	lea    -0x2fdc(%rip),%rcx        # 1f5e780 <_ZSt15get_new_handlerv@@Base-0x1e92788>
 1f6175c:	48 89 8f 68 3a 00 00 	mov    %rcx,0x3a68(%rdi)
 1f61763:	48 8d 15 06 de ff ff 	lea    -0x21fa(%rip),%rdx        # 1f5f570 <_ZSt15get_new_handlerv@@Base-0x1e91998>
 1f6176a:	48 89 97 70 3a 00 00 	mov    %rdx,0x3a70(%rdi)
 1f61771:	48 8d 15 c8 dd ff ff 	lea    -0x2238(%rip),%rdx        # 1f5f540 <_ZSt15get_new_handlerv@@Base-0x1e919c8>
 1f61778:	48 89 97 78 3a 00 00 	mov    %rdx,0x3a78(%rdi)
 1f6177f:	48 8d 15 5a e6 ff ff 	lea    -0x19a6(%rip),%rdx        # 1f5fde0 <_ZSt15get_new_handlerv@@Base-0x1e91128>
 1f61786:	48 89 97 80 3a 00 00 	mov    %rdx,0x3a80(%rdi)
 1f6178d:	48 89 8f 88 3a 00 00 	mov    %rcx,0x3a88(%rdi)
 1f61794:	48 8d 15 15 e7 ff ff 	lea    -0x18eb(%rip),%rdx        # 1f5feb0 <_ZSt15get_new_handlerv@@Base-0x1e91058>
 1f6179b:	48 89 97 90 3a 00 00 	mov    %rdx,0x3a90(%rdi)
 1f617a2:	48 8d 15 d7 e6 ff ff 	lea    -0x1929(%rip),%rdx        # 1f5fe80 <_ZSt15get_new_handlerv@@Base-0x1e91088>
 1f617a9:	48 89 97 98 3a 00 00 	mov    %rdx,0x3a98(%rdi)
 1f617b0:	48 8d 15 29 d0 ff ff 	lea    -0x2fd7(%rip),%rdx        # 1f5e7e0 <_ZSt15get_new_handlerv@@Base-0x1e92728>
 1f617b7:	48 89 97 a0 3a 00 00 	mov    %rdx,0x3aa0(%rdi)
 1f617be:	48 8d 15 1b e5 ff ff 	lea    -0x1ae5(%rip),%rdx        # 1f5fce0 <_ZSt15get_new_handlerv@@Base-0x1e91228>
 1f617c5:	48 89 97 a8 3a 00 00 	mov    %rdx,0x3aa8(%rdi)
 1f617cc:	48 89 8f b0 3a 00 00 	mov    %rcx,0x3ab0(%rdi)
 1f617d3:	48 89 8f b8 3a 00 00 	mov    %rcx,0x3ab8(%rdi)
 1f617da:	48 89 8f c0 3a 00 00 	mov    %rcx,0x3ac0(%rdi)
 1f617e1:	48 8d 15 40 e7 ff ff 	lea    -0x18c0(%rip),%rdx        # 1f5ff28 <_ZSt15get_new_handlerv@@Base-0x1e90fe0>
 1f617e8:	48 89 97 c8 3a 00 00 	mov    %rdx,0x3ac8(%rdi)
 1f617ef:	c4 e1 f9 6e c9       	vmovq  %rcx,%xmm1
 1f617f4:	c4 e2 7d 59 c9       	vpbroadcastq %xmm1,%ymm1
 1f617f9:	c5 fe 7f 8f d0 3a 00 00 	vmovdqu %ymm1,0x3ad0(%rdi)
 1f61801:	c5 fe 7f 8f f0 3a 00 00 	vmovdqu %ymm1,0x3af0(%rdi)
 1f61809:	c5 fe 7f 8f 10 3b 00 00 	vmovdqu %ymm1,0x3b10(%rdi)
 1f61811:	c5 fe 7f 8f 30 3b 00 00 	vmovdqu %ymm1,0x3b30(%rdi)
 1f61819:	48 89 8f 50 3b 00 00 	mov    %rcx,0x3b50(%rdi)
 1f61820:	48 89 8f 58 3b 00 00 	mov    %rcx,0x3b58(%rdi)
 1f61827:	48 8d 15 72 d0 ff ff 	lea    -0x2f8e(%rip),%rdx        # 1f5e8a0 <_ZSt15get_new_handlerv@@Base-0x1e92668>
 1f6182e:	48 89 97 60 3b 00 00 	mov    %rdx,0x3b60(%rdi)
 1f61835:	48 89 97 68 3b 00 00 	mov    %rdx,0x3b68(%rdi)
 1f6183c:	48 8d 15 dd e0 ff ff 	lea    -0x1f23(%rip),%rdx        # 1f5f920 <_ZSt15get_new_handlerv@@Base-0x1e915e8>
 1f61843:	48 89 97 70 3b 00 00 	mov    %rdx,0x3b70(%rdi)
 1f6184a:	48 89 97 78 3b 00 00 	mov    %rdx,0x3b78(%rdi)
 1f61851:	48 8d 15 78 d0 ff ff 	lea    -0x2f88(%rip),%rdx        # 1f5e8d0 <_ZSt15get_new_handlerv@@Base-0x1e92638>
 1f61858:	48 89 97 80 3b 00 00 	mov    %rdx,0x3b80(%rdi)
 1f6185f:	48 8d 15 da cf ff ff 	lea    -0x3026(%rip),%rdx        # 1f5e840 <_ZSt15get_new_handlerv@@Base-0x1e926c8>
 1f61866:	48 89 97 88 3b 00 00 	mov    %rdx,0x3b88(%rdi)
 1f6186d:	48 8d 15 ec e3 ff ff 	lea    -0x1c14(%rip),%rdx        # 1f5fc60 <_ZSt15get_new_handlerv@@Base-0x1e912a8>
 1f61874:	48 89 97 90 3b 00 00 	mov    %rdx,0x3b90(%rdi)
 1f6187b:	48 8d 15 be d8 ff ff 	lea    -0x2742(%rip),%rdx        # 1f5f140 <_ZSt15get_new_handlerv@@Base-0x1e91dc8>
 1f61882:	48 89 97 98 3b 00 00 	mov    %rdx,0x3b98(%rdi)
 1f61889:	48 89 8f a0 3b 00 00 	mov    %rcx,0x3ba0(%rdi)
 1f61890:	48 89 8f a8 3b 00 00 	mov    %rcx,0x3ba8(%rdi)
 1f61897:	48 8d 0d 62 dc ff ff 	lea    -0x239e(%rip),%rcx        # 1f5f500 <_ZSt15get_new_handlerv@@Base-0x1e91a08>
 1f6189e:	48 89 8f b0 3b 00 00 	mov    %rcx,0x3bb0(%rdi)
 1f618a5:	48 8d 0d 94 e5 ff ff 	lea    -0x1a6c(%rip),%rcx        # 1f5fe40 <_ZSt15get_new_handlerv@@Base-0x1e910c8>
 1f618ac:	48 89 8f b8 3b 00 00 	mov    %rcx,0x3bb8(%rdi)
 1f618b3:	c5 fe 7f 8f c0 3b 00 00 	vmovdqu %ymm1,0x3bc0(%rdi)
 1f618bb:	c5 fe 7f 8f e0 3b 00 00 	vmovdqu %ymm1,0x3be0(%rdi)
 1f618c3:	c5 fe 7f 8f 00 3c 00 00 	vmovdqu %ymm1,0x3c00(%rdi)
 1f618cb:	c5 fe 7f 8f 20 3c 00 00 	vmovdqu %ymm1,0x3c20(%rdi)
 1f618d3:	c5 fe 7f 8f 40 3c 00 00 	vmovdqu %ymm1,0x3c40(%rdi)
 1f618db:	48 8d 0d 8e bf 0c 00 	lea    0xcbf8e(%rip),%rcx        # 202d870 <_ZSt15get_new_handlerv@@Base-0x1dc3698>
 1f618e2:	48 89 8f 60 41 00 00 	mov    %rcx,0x4160(%rdi)
 1f618e9:	48 8d 0d 60 be 0c 00 	lea    0xcbe60(%rip),%rcx        # 202d750 <_ZSt15get_new_handlerv@@Base-0x1dc37b8>
 1f618f0:	48 89 8f 68 41 00 00 	mov    %rcx,0x4168(%rdi)
 1f618f7:	c5 fe 7f 87 70 41 00 00 	vmovdqu %ymm0,0x4170(%rdi)
 1f618ff:	c5 fe 7f 87 90 41 00 00 	vmovdqu %ymm0,0x4190(%rdi)
 1f61907:	c5 fe 7f 87 b0 41 00 00 	vmovdqu %ymm0,0x41b0(%rdi)
 1f6190f:	48 89 87 d0 41 00 00 	mov    %rax,0x41d0(%rdi)
 1f61916:	48 89 87 d8 41 00 00 	mov    %rax,0x41d8(%rdi)
 1f6191d:	48 8d 0d 4c c3 0c 00 	lea    0xcc34c(%rip),%rcx        # 202dc70 <_ZSt15get_new_handlerv@@Base-0x1dc3298>
 1f61924:	48 89 8f e0 41 00 00 	mov    %rcx,0x41e0(%rdi)
 1f6192b:	48 8d 0d be c2 0c 00 	lea    0xcc2be(%rip),%rcx        # 202dbf0 <_ZSt15get_new_handlerv@@Base-0x1dc3318>
 1f61932:	48 89 8f e8 41 00 00 	mov    %rcx,0x41e8(%rdi)
 1f61939:	c5 fe 7f 87 f0 41 00 00 	vmovdqu %ymm0,0x41f0(%rdi)
 1f61941:	c5 fe 7f 87 10 42 00 00 	vmovdqu %ymm0,0x4210(%rdi)
 1f61949:	c5 fe 7f 87 30 42 00 00 	vmovdqu %ymm0,0x4230(%rdi)
 1f61951:	48 89 87 50 42 00 00 	mov    %rax,0x4250(%rdi)
 1f61958:	48 89 87 58 42 00 00 	mov    %rax,0x4258(%rdi)
 1f6195f:	48 8d 0d 6a c0 0c 00 	lea    0xcc06a(%rip),%rcx        # 202d9d0 <_ZSt15get_new_handlerv@@Base-0x1dc3538>
 1f61966:	48 89 8f 60 42 00 00 	mov    %rcx,0x4260(%rdi)
 1f6196d:	48 89 87 68 42 00 00 	mov    %rax,0x4268(%rdi)
 1f61974:	48 89 87 70 42 00 00 	mov    %rax,0x4270(%rdi)
 1f6197b:	48 89 87 78 42 00 00 	mov    %rax,0x4278(%rdi)
 1f61982:	48 8d 0d 17 c2 0c 00 	lea    0xcc217(%rip),%rcx        # 202dba0 <_ZSt15get_new_handlerv@@Base-0x1dc3368>
 1f61989:	48 89 8f 80 42 00 00 	mov    %rcx,0x4280(%rdi)
 1f61990:	c5 fe 7f 87 88 42 00 00 	vmovdqu %ymm0,0x4288(%rdi)
 1f61998:	c5 fe 7f 87 a8 42 00 00 	vmovdqu %ymm0,0x42a8(%rdi)
 1f619a0:	c5 fe 7f 87 c8 42 00 00 	vmovdqu %ymm0,0x42c8(%rdi)
 1f619a8:	c5 fe 7f 87 e8 42 00 00 	vmovdqu %ymm0,0x42e8(%rdi)
 1f619b0:	c5 fe 7f 87 08 43 00 00 	vmovdqu %ymm0,0x4308(%rdi)
 1f619b8:	c5 fe 7f 87 28 43 00 00 	vmovdqu %ymm0,0x4328(%rdi)
 1f619c0:	48 89 87 48 43 00 00 	mov    %rax,0x4348(%rdi)
 1f619c7:	48 89 87 50 43 00 00 	mov    %rax,0x4350(%rdi)
 1f619ce:	48 89 87 58 43 00 00 	mov    %rax,0x4358(%rdi)
 1f619d5:	48 8d 0d 54 e3 ff ff 	lea    -0x1cac(%rip),%rcx        # 1f5fd30 <_ZSt15get_new_handlerv@@Base-0x1e911d8>
 1f619dc:	48 89 8f e0 45 00 00 	mov    %rcx,0x45e0(%rdi)
 1f619e3:	48 89 87 e8 45 00 00 	mov    %rax,0x45e8(%rdi)
 1f619ea:	48 8d 0d df be 0c 00 	lea    0xcbedf(%rip),%rcx        # 202d8d0 <_ZSt15get_new_handlerv@@Base-0x1dc3638>
 1f619f1:	48 89 8f f0 45 00 00 	mov    %rcx,0x45f0(%rdi)
 1f619f8:	48 89 87 f8 45 00 00 	mov    %rax,0x45f8(%rdi)
 1f619ff:	48 8d 0d 8a e3 ff ff 	lea    -0x1c76(%rip),%rcx        # 1f5fd90 <_ZSt15get_new_handlerv@@Base-0x1e91178>
 1f61a06:	48 89 8f 00 46 00 00 	mov    %rcx,0x4600(%rdi)
 1f61a0d:	48 89 87 08 46 00 00 	mov    %rax,0x4608(%rdi)
 1f61a14:	48 8d 0d 25 bf 0c 00 	lea    0xcbf25(%rip),%rcx        # 202d940 <_ZSt15get_new_handlerv@@Base-0x1dc35c8>
 1f61a1b:	48 89 8f 10 46 00 00 	mov    %rcx,0x4610(%rdi)
 1f61a22:	c5 fe 7f 87 18 46 00 00 	vmovdqu %ymm0,0x4618(%rdi)
 1f61a2a:	c5 fe 7f 87 38 46 00 00 	vmovdqu %ymm0,0x4638(%rdi)
 1f61a32:	48 89 87 58 46 00 00 	mov    %rax,0x4658(%rdi)
 1f61a39:	48 8d 0d 50 cf ff ff 	lea    -0x30b0(%rip),%rcx        # 1f5e990 <_ZSt15get_new_handlerv@@Base-0x1e92578>
 1f61a40:	48 89 8f 60 43 00 00 	mov    %rcx,0x4360(%rdi)
 1f61a47:	48 8d 0d 52 ad 0c 00 	lea    0xcad52(%rip),%rcx        # 202c7a0 <_ZSt15get_new_handlerv@@Base-0x1dc4768>
 1f61a4e:	48 89 8f 68 43 00 00 	mov    %rcx,0x4368(%rdi)
 1f61a55:	48 8d 0d a4 aa 0c 00 	lea    0xcaaa4(%rip),%rcx        # 202c500 <_ZSt15get_new_handlerv@@Base-0x1dc4a08>
 1f61a5c:	48 89 8f 70 43 00 00 	mov    %rcx,0x4370(%rdi)
 1f61a63:	48 8d 0d 26 a7 0c 00 	lea    0xca726(%rip),%rcx        # 202c190 <_ZSt15get_new_handlerv@@Base-0x1dc4d78>
 1f61a6a:	48 89 8f 78 43 00 00 	mov    %rcx,0x4378(%rdi)
 1f61a71:	48 8d 0d b8 ab 0c 00 	lea    0xcabb8(%rip),%rcx        # 202c630 <_ZSt15get_new_handlerv@@Base-0x1dc48d8>
 1f61a78:	48 89 8f 80 43 00 00 	mov    %rcx,0x4380(%rdi)
 1f61a7f:	48 8d 0d 8a ac 0c 00 	lea    0xcac8a(%rip),%rcx        # 202c710 <_ZSt15get_new_handlerv@@Base-0x1dc47f8>
 1f61a86:	48 89 8f 88 43 00 00 	mov    %rcx,0x4388(%rdi)
 1f61a8d:	48 8d 0d bc d0 ff ff 	lea    -0x2f44(%rip),%rcx        # 1f5eb50 <_ZSt15get_new_handlerv@@Base-0x1e923b8>
 1f61a94:	48 89 8f 90 43 00 00 	mov    %rcx,0x4390(%rdi)
 1f61a9b:	48 8d 0d 3e d5 ff ff 	lea    -0x2ac2(%rip),%rcx        # 1f5efe0 <_ZSt15get_new_handlerv@@Base-0x1e91f28>
 1f61aa2:	48 89 8f 98 43 00 00 	mov    %rcx,0x4398(%rdi)
 1f61aa9:	48 8d 0d 40 cf ff ff 	lea    -0x30c0(%rip),%rcx        # 1f5e9f0 <_ZSt15get_new_handlerv@@Base-0x1e92518>
 1f61ab0:	48 89 8f a0 43 00 00 	mov    %rcx,0x43a0(%rdi)
 1f61ab7:	48 8d 0d 82 a8 0c 00 	lea    0xca882(%rip),%rcx        # 202c340 <_ZSt15get_new_handlerv@@Base-0x1dc4bc8>
 1f61abe:	48 89 8f a8 43 00 00 	mov    %rcx,0x43a8(%rdi)
 1f61ac5:	48 89 87 b0 43 00 00 	mov    %rax,0x43b0(%rdi)
 1f61acc:	48 8d 0d ed d1 ff ff 	lea    -0x2e13(%rip),%rcx        # 1f5ecc0 <_ZSt15get_new_handlerv@@Base-0x1e92248>
 1f61ad3:	48 89 8f b8 43 00 00 	mov    %rcx,0x43b8(%rdi)
 1f61ada:	c5 fe 7f 87 c0 43 00 00 	vmovdqu %ymm0,0x43c0(%rdi)
 1f61ae2:	c5 fe 7f 87 e0 43 00 00 	vmovdqu %ymm0,0x43e0(%rdi)
 1f61aea:	c5 fe 7f 87 00 44 00 00 	vmovdqu %ymm0,0x4400(%rdi)
 1f61af2:	c5 fe 7f 87 20 44 00 00 	vmovdqu %ymm0,0x4420(%rdi)
 1f61afa:	c5 fe 7f 87 40 44 00 00 	vmovdqu %ymm0,0x4440(%rdi)
 1f61b02:	48 8d 0d 87 d6 ff ff 	lea    -0x2979(%rip),%rcx        # 1f5f190 <_ZSt15get_new_handlerv@@Base-0x1e91d78>
 1f61b09:	48 89 8f 60 44 00 00 	mov    %rcx,0x4460(%rdi)
 1f61b10:	48 8d 0d c9 b7 0c 00 	lea    0xcb7c9(%rip),%rcx        # 202d2e0 <_ZSt15get_new_handlerv@@Base-0x1dc3c28>
 1f61b17:	48 89 8f 68 44 00 00 	mov    %rcx,0x4468(%rdi)
 1f61b1e:	48 8d 0d 7b b0 0c 00 	lea    0xcb07b(%rip),%rcx        # 202cba0 <_ZSt15get_new_handlerv@@Base-0x1dc4368>
 1f61b25:	48 89 8f 70 44 00 00 	mov    %rcx,0x4470(%rdi)
 1f61b2c:	48 8d 0d 5d ad 0c 00 	lea    0xcad5d(%rip),%rcx        # 202c890 <_ZSt15get_new_handlerv@@Base-0x1dc4678>
 1f61b33:	48 89 8f 78 44 00 00 	mov    %rcx,0x4478(%rdi)
 1f61b3a:	48 8d 0d 1f b5 0c 00 	lea    0xcb51f(%rip),%rcx        # 202d060 <_ZSt15get_new_handlerv@@Base-0x1dc3ea8>
 1f61b41:	48 89 8f 80 44 00 00 	mov    %rcx,0x4480(%rdi)
 1f61b48:	48 8d 0d f1 b6 0c 00 	lea    0xcb6f1(%rip),%rcx        # 202d240 <_ZSt15get_new_handlerv@@Base-0x1dc3cc8>
 1f61b4f:	48 89 8f 88 44 00 00 	mov    %rcx,0x4488(%rdi)
 1f61b56:	48 8d 0d 53 b1 0c 00 	lea    0xcb153(%rip),%rcx        # 202ccb0 <_ZSt15get_new_handlerv@@Base-0x1dc4258>
 1f61b5d:	48 89 8f 90 44 00 00 	mov    %rcx,0x4490(%rdi)
 1f61b64:	48 8d 0d 35 b8 0c 00 	lea    0xcb835(%rip),%rcx        # 202d3a0 <_ZSt15get_new_handlerv@@Base-0x1dc3b68>
 1f61b6b:	48 89 8f 98 44 00 00 	mov    %rcx,0x4498(%rdi)
 1f61b72:	48 8d 0d 77 d6 ff ff 	lea    -0x2989(%rip),%rcx        # 1f5f1f0 <_ZSt15get_new_handlerv@@Base-0x1e91d18>
 1f61b79:	48 89 8f a0 44 00 00 	mov    %rcx,0x44a0(%rdi)
 1f61b80:	48 8d 0d b9 ae 0c 00 	lea    0xcaeb9(%rip),%rcx        # 202ca40 <_ZSt15get_new_handlerv@@Base-0x1dc44c8>
 1f61b87:	48 89 8f a8 44 00 00 	mov    %rcx,0x44a8(%rdi)
 1f61b8e:	48 8d 0d bb dd ff ff 	lea    -0x2245(%rip),%rcx        # 1f5f950 <_ZSt15get_new_handlerv@@Base-0x1e915b8>
 1f61b95:	48 89 8f b0 44 00 00 	mov    %rcx,0x44b0(%rdi)
 1f61b9c:	48 8d 0d fd d9 ff ff 	lea    -0x2603(%rip),%rcx        # 1f5f5a0 <_ZSt15get_new_handlerv@@Base-0x1e91968>
 1f61ba3:	48 89 8f b8 44 00 00 	mov    %rcx,0x44b8(%rdi)
 1f61baa:	c5 fe 7f 87 c0 44 00 00 	vmovdqu %ymm0,0x44c0(%rdi)
 1f61bb2:	c5 fe 7f 87 e0 44 00 00 	vmovdqu %ymm0,0x44e0(%rdi)
 1f61bba:	c5 fe 7f 87 00 45 00 00 	vmovdqu %ymm0,0x4500(%rdi)
 1f61bc2:	c5 fe 7f 87 20 45 00 00 	vmovdqu %ymm0,0x4520(%rdi)
 1f61bca:	c5 fe 7f 87 40 45 00 00 	vmovdqu %ymm0,0x4540(%rdi)
 1f61bd2:	48 8d 0d 07 d2 13 00 	lea    0x13d207(%rip),%rcx        # 209ede0 <_ZSt15get_new_handlerv@@Base-0x1d52128>
 1f61bd9:	48 89 8f 60 3e 00 00 	mov    %rcx,0x3e60(%rdi)
 1f61be0:	48 8d 0d 89 d3 13 00 	lea    0x13d389(%rip),%rcx        # 209ef70 <_ZSt15get_new_handlerv@@Base-0x1d51f98>
 1f61be7:	48 89 8f 68 3e 00 00 	mov    %rcx,0x3e68(%rdi)
 1f61bee:	48 8d 0d eb d8 13 00 	lea    0x13d8eb(%rip),%rcx        # 209f4e0 <_ZSt15get_new_handlerv@@Base-0x1d51a28>
 1f61bf5:	48 89 8f 70 3e 00 00 	mov    %rcx,0x3e70(%rdi)
 1f61bfc:	48 8d 0d ad d2 13 00 	lea    0x13d2ad(%rip),%rcx        # 209eeb0 <_ZSt15get_new_handlerv@@Base-0x1d52058>
 1f61c03:	48 89 8f 78 3e 00 00 	mov    %rcx,0x3e78(%rdi)
 1f61c0a:	48 8d 0d 5f d0 13 00 	lea    0x13d05f(%rip),%rcx        # 209ec70 <_ZSt15get_new_handlerv@@Base-0x1d52298>
 1f61c11:	48 89 8f 80 3e 00 00 	mov    %rcx,0x3e80(%rdi)
 1f61c18:	48 8d 0d c1 d0 13 00 	lea    0x13d0c1(%rip),%rcx        # 209ece0 <_ZSt15get_new_handlerv@@Base-0x1d52228>
 1f61c1f:	48 89 8f 88 3e 00 00 	mov    %rcx,0x3e88(%rdi)
 1f61c26:	48 8d 0d 33 d1 13 00 	lea    0x13d133(%rip),%rcx        # 209ed60 <_ZSt15get_new_handlerv@@Base-0x1d521a8>
 1f61c2d:	48 89 8f 90 3e 00 00 	mov    %rcx,0x3e90(%rdi)
 1f61c34:	48 8d 0d b5 cf 13 00 	lea    0x13cfb5(%rip),%rcx        # 209ebf0 <_ZSt15get_new_handlerv@@Base-0x1d52318>
 1f61c3b:	48 89 8f 98 3e 00 00 	mov    %rcx,0x3e98(%rdi)
 1f61c42:	48 8d 0d e7 c7 13 00 	lea    0x13c7e7(%rip),%rcx        # 209e430 <_ZSt15get_new_handlerv@@Base-0x1d52ad8>
 1f61c49:	48 89 8f a0 3e 00 00 	mov    %rcx,0x3ea0(%rdi)
 1f61c50:	48 8d 0d 59 cb 13 00 	lea    0x13cb59(%rip),%rcx        # 209e7b0 <_ZSt15get_new_handlerv@@Base-0x1d52758>
 1f61c57:	48 89 8f a8 3e 00 00 	mov    %rcx,0x3ea8(%rdi)
 1f61c5e:	48 8d 0d 2b d6 13 00 	lea    0x13d62b(%rip),%rcx        # 209f290 <_ZSt15get_new_handlerv@@Base-0x1d51c78>
 1f61c65:	48 89 8f b0 3e 00 00 	mov    %rcx,0x3eb0(%rdi)
 1f61c6c:	48 8d 0d bd c8 13 00 	lea    0x13c8bd(%rip),%rcx        # 209e530 <_ZSt15get_new_handlerv@@Base-0x1d529d8>
 1f61c73:	48 89 8f b8 3e 00 00 	mov    %rcx,0x3eb8(%rdi)
 1f61c7a:	48 8d 0d df cc 13 00 	lea    0x13ccdf(%rip),%rcx        # 209e960 <_ZSt15get_new_handlerv@@Base-0x1d525a8>
 1f61c81:	48 89 8f c0 3e 00 00 	mov    %rcx,0x3ec0(%rdi)
 1f61c88:	48 8d 0d a1 cd 13 00 	lea    0x13cda1(%rip),%rcx        # 209ea30 <_ZSt15get_new_handlerv@@Base-0x1d524d8>
 1f61c8f:	48 89 8f c8 3e 00 00 	mov    %rcx,0x3ec8(%rdi)
 1f61c96:	48 8d 0d 63 ce 13 00 	lea    0x13ce63(%rip),%rcx        # 209eb00 <_ZSt15get_new_handlerv@@Base-0x1d52408>
 1f61c9d:	48 89 8f d0 3e 00 00 	mov    %rcx,0x3ed0(%rdi)
 1f61ca4:	48 8d 0d 15 cc 13 00 	lea    0x13cc15(%rip),%rcx        # 209e8c0 <_ZSt15get_new_handlerv@@Base-0x1d52648>
 1f61cab:	48 89 8f d8 3e 00 00 	mov    %rcx,0x3ed8(%rdi)
 1f61cb2:	48 8d 0d 77 c1 13 00 	lea    0x13c177(%rip),%rcx        # 209de30 <_ZSt15get_new_handlerv@@Base-0x1d530d8>
 1f61cb9:	48 89 8f e0 3e 00 00 	mov    %rcx,0x3ee0(%rdi)
 1f61cc0:	48 8d 0d f9 c5 13 00 	lea    0x13c5f9(%rip),%rcx        # 209e2c0 <_ZSt15get_new_handlerv@@Base-0x1d52c48>
 1f61cc7:	48 89 8f e8 3e 00 00 	mov    %rcx,0x3ee8(%rdi)
 1f61cce:	48 8d 0d 0b dc 13 00 	lea    0x13dc0b(%rip),%rcx        # 209f8e0 <_ZSt15get_new_handlerv@@Base-0x1d51628>
 1f61cd5:	48 89 8f f0 3e 00 00 	mov    %rcx,0x3ef0(%rdi)
 1f61cdc:	48 8d 15 cd c0 13 00 	lea    0x13c0cd(%rip),%rdx        # 209ddb0 <_ZSt15get_new_handlerv@@Base-0x1d53158>
 1f61ce3:	48 89 97 f8 3e 00 00 	mov    %rdx,0x3ef8(%rdi)
 1f61cea:	48 8d 15 bf c6 13 00 	lea    0x13c6bf(%rip),%rdx        # 209e3b0 <_ZSt15get_new_handlerv@@Base-0x1d52b58>
 1f61cf1:	48 89 97 00 3f 00 00 	mov    %rdx,0x3f00(%rdi)
 1f61cf8:	48 8d 15 51 db 13 00 	lea    0x13db51(%rip),%rdx        # 209f850 <_ZSt15get_new_handlerv@@Base-0x1d516b8>
 1f61cff:	48 89 97 08 3f 00 00 	mov    %rdx,0x3f08(%rdi)
 1f61d06:	c4 e1 f9 6e c1       	vmovq  %rcx,%xmm0
 1f61d0b:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 1f61d10:	c5 fe 7f 87 10 3f 00 00 	vmovdqu %ymm0,0x3f10(%rdi)
 1f61d18:	48 89 8f 30 3f 00 00 	mov    %rcx,0x3f30(%rdi)
 1f61d1f:	48 89 8f 38 3f 00 00 	mov    %rcx,0x3f38(%rdi)
 1f61d26:	48 89 8f 40 3f 00 00 	mov    %rcx,0x3f40(%rdi)
 1f61d2d:	48 8d 15 1c c5 13 00 	lea    0x13c51c(%rip),%rdx        # 209e250 <_ZSt15get_new_handlerv@@Base-0x1d52cb8>
 1f61d34:	48 89 97 48 3f 00 00 	mov    %rdx,0x3f48(%rdi)
 1f61d3b:	48 89 8f 50 3f 00 00 	mov    %rcx,0x3f50(%rdi)
 1f61d42:	48 89 8f 58 3f 00 00 	mov    %rcx,0x3f58(%rdi)
 1f61d49:	48 8d 15 c0 be 13 00 	lea    0x13bec0(%rip),%rdx        # 209dc10 <_ZSt15get_new_handlerv@@Base-0x1d532f8>
 1f61d50:	48 89 97 60 3f 00 00 	mov    %rdx,0x3f60(%rdi)
 1f61d57:	48 8d 15 82 bd 13 00 	lea    0x13bd82(%rip),%rdx        # 209dae0 <_ZSt15get_new_handlerv@@Base-0x1d53428>
 1f61d5e:	48 89 97 68 3f 00 00 	mov    %rdx,0x3f68(%rdi)
 1f61d65:	48 8d 15 44 bf 13 00 	lea    0x13bf44(%rip),%rdx        # 209dcb0 <_ZSt15get_new_handlerv@@Base-0x1d53258>
 1f61d6c:	48 89 97 70 3f 00 00 	mov    %rdx,0x3f70(%rdi)
 1f61d73:	48 8d 15 f6 bd 13 00 	lea    0x13bdf6(%rip),%rdx        # 209db70 <_ZSt15get_new_handlerv@@Base-0x1d53398>
 1f61d7a:	48 89 97 78 3f 00 00 	mov    %rdx,0x3f78(%rdi)
 1f61d81:	48 8d 15 98 bb 13 00 	lea    0x13bb98(%rip),%rdx        # 209d920 <_ZSt15get_new_handlerv@@Base-0x1d535e8>
 1f61d88:	48 89 97 80 3f 00 00 	mov    %rdx,0x3f80(%rdi)
 1f61d8f:	48 8d 15 aa ba 13 00 	lea    0x13baaa(%rip),%rdx        # 209d840 <_ZSt15get_new_handlerv@@Base-0x1d536c8>
 1f61d96:	48 89 97 88 3f 00 00 	mov    %rdx,0x3f88(%rdi)
 1f61d9d:	48 8d 15 7c bc 13 00 	lea    0x13bc7c(%rip),%rdx        # 209da20 <_ZSt15get_new_handlerv@@Base-0x1d534e8>
 1f61da4:	48 89 97 90 3f 00 00 	mov    %rdx,0x3f90(%rdi)
 1f61dab:	48 8d 15 ce c1 13 00 	lea    0x13c1ce(%rip),%rdx        # 209df80 <_ZSt15get_new_handlerv@@Base-0x1d52f88>
 1f61db2:	48 89 97 98 3f 00 00 	mov    %rdx,0x3f98(%rdi)
 1f61db9:	48 8d 15 00 c1 13 00 	lea    0x13c100(%rip),%rdx        # 209dec0 <_ZSt15get_new_handlerv@@Base-0x1d53048>
 1f61dc0:	48 89 97 a0 3f 00 00 	mov    %rdx,0x3fa0(%rdi)
 1f61dc7:	48 8d 15 72 d2 13 00 	lea    0x13d272(%rip),%rdx        # 209f040 <_ZSt15get_new_handlerv@@Base-0x1d51ec8>
 1f61dce:	48 89 97 a8 3f 00 00 	mov    %rdx,0x3fa8(%rdi)
 1f61dd5:	48 8d 15 74 bf 13 00 	lea    0x13bf74(%rip),%rdx        # 209dd50 <_ZSt15get_new_handlerv@@Base-0x1d531b8>
 1f61ddc:	48 89 97 b0 3f 00 00 	mov    %rdx,0x3fb0(%rdi)
 1f61de3:	48 8d 15 06 c2 13 00 	lea    0x13c206(%rip),%rdx        # 209dff0 <_ZSt15get_new_handlerv@@Base-0x1d52f18>
 1f61dea:	48 89 97 b8 3f 00 00 	mov    %rdx,0x3fb8(%rdi)
 1f61df1:	48 8d 15 58 c5 13 00 	lea    0x13c558(%rip),%rdx        # 209e350 <_ZSt15get_new_handlerv@@Base-0x1d52bb8>
 1f61df8:	48 89 97 c0 3f 00 00 	mov    %rdx,0x3fc0(%rdi)
 1f61dff:	48 8d 15 9a d2 13 00 	lea    0x13d29a(%rip),%rdx        # 209f0a0 <_ZSt15get_new_handlerv@@Base-0x1d51e68>
 1f61e06:	48 89 97 c8 3f 00 00 	mov    %rdx,0x3fc8(%rdi)
 1f61e0d:	48 89 8f d0 3f 00 00 	mov    %rcx,0x3fd0(%rdi)
 1f61e14:	48 89 8f d8 3f 00 00 	mov    %rcx,0x3fd8(%rdi)
 1f61e1b:	48 8d 15 2e c2 13 00 	lea    0x13c22e(%rip),%rdx        # 209e050 <_ZSt15get_new_handlerv@@Base-0x1d52eb8>
 1f61e22:	48 89 97 e0 3f 00 00 	mov    %rdx,0x3fe0(%rdi)
 1f61e29:	48 8d 15 50 d3 13 00 	lea    0x13d350(%rip),%rdx        # 209f180 <_ZSt15get_new_handlerv@@Base-0x1d51d88>
 1f61e30:	48 89 97 e8 3f 00 00 	mov    %rdx,0x3fe8(%rdi)
 1f61e37:	48 8d 15 c2 d2 13 00 	lea    0x13d2c2(%rip),%rdx        # 209f100 <_ZSt15get_new_handlerv@@Base-0x1d51e08>
 1f61e3e:	48 89 97 f0 3f 00 00 	mov    %rdx,0x3ff0(%rdi)
 1f61e45:	48 8d 15 d4 c0 13 00 	lea    0x13c0d4(%rip),%rdx        # 209df20 <_ZSt15get_new_handlerv@@Base-0x1d52fe8>
 1f61e4c:	48 89 97 f8 3f 00 00 	mov    %rdx,0x3ff8(%rdi)
 1f61e53:	48 8d 15 f6 c2 13 00 	lea    0x13c2f6(%rip),%rdx        # 209e150 <_ZSt15get_new_handlerv@@Base-0x1d52db8>
 1f61e5a:	48 89 97 00 40 00 00 	mov    %rdx,0x4000(%rdi)
 1f61e61:	48 8d 15 c8 d8 13 00 	lea    0x13d8c8(%rip),%rdx        # 209f730 <_ZSt15get_new_handlerv@@Base-0x1d517d8>
 1f61e68:	48 89 97 08 40 00 00 	mov    %rdx,0x4008(%rdi)
 1f61e6f:	48 8d 15 8a d2 13 00 	lea    0x13d28a(%rip),%rdx        # 209f100 <_ZSt15get_new_handlerv@@Base-0x1d51e08>
 1f61e76:	48 89 97 10 40 00 00 	mov    %rdx,0x4010(%rdi)
 1f61e7d:	48 89 87 18 40 00 00 	mov    %rax,0x4018(%rdi)
 1f61e84:	c5 fe 7f 87 20 40 00 00 	vmovdqu %ymm0,0x4020(%rdi)
 1f61e8c:	48 89 8f 40 40 00 00 	mov    %rcx,0x4040(%rdi)
 1f61e93:	48 89 8f 48 40 00 00 	mov    %rcx,0x4048(%rdi)
 1f61e9a:	48 89 8f 50 40 00 00 	mov    %rcx,0x4050(%rdi)
 1f61ea1:	48 89 87 58 40 00 00 	mov    %rax,0x4058(%rdi)
 1f61ea8:	c5 f8 77             	vzeroupper
 1f61eab:	c3                   	ret
