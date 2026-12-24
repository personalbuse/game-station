
/var/lib/flatpak/app/io.github.gopher64.gopher64/x86_64/stable/c4b0905eca3ba4e065a7ddf2ad32535377f06fe1d0ae89f0d8327259561074ee/files/bin/gopher64:     file format elf64-x86-64


Disassembly of section .text:

0000000001dbcaf0 <_ZSt15get_new_handlerv@@Base-0x2034418>:
 1dbcaf0:	48 8b 05 d9 12 2a 02 	mov    0x22a12d9(%rip),%rax        # 405ddd0 <__register_atfork@plt+0x17cca0>
 1dbcaf7:	48 89 87 80 87 04 00 	mov    %rax,0x48780(%rdi)
 1dbcafe:	48 89 87 88 87 04 00 	mov    %rax,0x48788(%rdi)
 1dbcb05:	48 8d 0d 64 9e ff ff 	lea    -0x619c(%rip),%rcx        # 1db6970 <_ZSt15get_new_handlerv@@Base-0x203a598>
 1dbcb0c:	48 89 8f 90 87 04 00 	mov    %rcx,0x48790(%rdi)
 1dbcb13:	48 8d 0d 36 ab ff ff 	lea    -0x54ca(%rip),%rcx        # 1db7650 <_ZSt15get_new_handlerv@@Base-0x20398b8>
 1dbcb1a:	48 89 8f 98 87 04 00 	mov    %rcx,0x48798(%rdi)
 1dbcb21:	48 8d 0d e8 a8 ff ff 	lea    -0x5718(%rip),%rcx        # 1db7410 <_ZSt15get_new_handlerv@@Base-0x2039af8>
 1dbcb28:	48 89 8f a0 87 04 00 	mov    %rcx,0x487a0(%rdi)
 1dbcb2f:	48 8d 0d aa a9 ff ff 	lea    -0x5656(%rip),%rcx        # 1db74e0 <_ZSt15get_new_handlerv@@Base-0x2039a28>
 1dbcb36:	48 89 8f a8 87 04 00 	mov    %rcx,0x487a8(%rdi)
 1dbcb3d:	48 8d 0d ec c1 ff ff 	lea    -0x3e14(%rip),%rcx        # 1db8d30 <_ZSt15get_new_handlerv@@Base-0x20381d8>
 1dbcb44:	48 89 8f b0 87 04 00 	mov    %rcx,0x487b0(%rdi)
 1dbcb4b:	48 8d 0d 1e c1 ff ff 	lea    -0x3ee2(%rip),%rcx        # 1db8c70 <_ZSt15get_new_handlerv@@Base-0x2038298>
 1dbcb52:	48 89 8f b8 87 04 00 	mov    %rcx,0x487b8(%rdi)
 1dbcb59:	48 8d 0d e0 be ff ff 	lea    -0x4120(%rip),%rcx        # 1db8a40 <_ZSt15get_new_handlerv@@Base-0x20384c8>
 1dbcb60:	48 89 8f c0 87 04 00 	mov    %rcx,0x487c0(%rdi)
 1dbcb67:	48 8d 0d a2 cd ff ff 	lea    -0x325e(%rip),%rcx        # 1db9910 <_ZSt15get_new_handlerv@@Base-0x20375f8>
 1dbcb6e:	48 89 8f c8 87 04 00 	mov    %rcx,0x487c8(%rdi)
 1dbcb75:	48 8d 0d 94 c7 ff ff 	lea    -0x386c(%rip),%rcx        # 1db9310 <_ZSt15get_new_handlerv@@Base-0x2037bf8>
 1dbcb7c:	48 89 8f d0 87 04 00 	mov    %rcx,0x487d0(%rdi)
 1dbcb83:	48 8d 0d 06 d7 ff ff 	lea    -0x28fa(%rip),%rcx        # 1dba290 <_ZSt15get_new_handlerv@@Base-0x2036c78>
 1dbcb8a:	48 89 8f d8 87 04 00 	mov    %rcx,0x487d8(%rdi)
 1dbcb91:	48 8d 0d 18 bf ff ff 	lea    -0x40e8(%rip),%rcx        # 1db8ab0 <_ZSt15get_new_handlerv@@Base-0x2038458>
 1dbcb98:	48 89 8f e0 87 04 00 	mov    %rcx,0x487e0(%rdi)
 1dbcb9f:	48 8d 0d 3a b4 ff ff 	lea    -0x4bc6(%rip),%rcx        # 1db7fe0 <_ZSt15get_new_handlerv@@Base-0x2038f28>
 1dbcba6:	48 89 8f e8 87 04 00 	mov    %rcx,0x487e8(%rdi)
 1dbcbad:	48 8d 0d 2c cd ff ff 	lea    -0x32d4(%rip),%rcx        # 1db98e0 <_ZSt15get_new_handlerv@@Base-0x2037628>
 1dbcbb4:	48 89 8f f0 87 04 00 	mov    %rcx,0x487f0(%rdi)
 1dbcbbb:	48 8d 0d fe b0 ff ff 	lea    -0x4f02(%rip),%rcx        # 1db7cc0 <_ZSt15get_new_handlerv@@Base-0x2039248>
 1dbcbc2:	48 89 8f f8 87 04 00 	mov    %rcx,0x487f8(%rdi)
 1dbcbc9:	c4 e1 f9 6e c0       	vmovq  %rax,%xmm0
 1dbcbce:	c4 e2 7d 59 c0       	vpbroadcastq %xmm0,%ymm0
 1dbcbd3:	c5 fe 7f 87 00 88 04 00 	vmovdqu %ymm0,0x48800(%rdi)
 1dbcbdb:	48 8d 0d fe be ff ff 	lea    -0x4102(%rip),%rcx        # 1db8ae0 <_ZSt15get_new_handlerv@@Base-0x2038428>
 1dbcbe2:	48 89 8f 20 88 04 00 	mov    %rcx,0x48820(%rdi)
 1dbcbe9:	48 8d 0d c0 c2 ff ff 	lea    -0x3d40(%rip),%rcx        # 1db8eb0 <_ZSt15get_new_handlerv@@Base-0x2038058>
 1dbcbf0:	48 89 8f 28 88 04 00 	mov    %rcx,0x48828(%rdi)
 1dbcbf7:	48 8d 0d c2 ce ff ff 	lea    -0x313e(%rip),%rcx        # 1db9ac0 <_ZSt15get_new_handlerv@@Base-0x2037448>
 1dbcbfe:	48 89 8f 30 88 04 00 	mov    %rcx,0x48830(%rdi)
 1dbcc05:	48 8d 0d f4 cd ff ff 	lea    -0x320c(%rip),%rcx        # 1db9a00 <_ZSt15get_new_handlerv@@Base-0x2037508>
 1dbcc0c:	48 89 8f 38 88 04 00 	mov    %rcx,0x48838(%rdi)
 1dbcc13:	48 8d 0d d6 d3 ff ff 	lea    -0x2c2a(%rip),%rcx        # 1db9ff0 <_ZSt15get_new_handlerv@@Base-0x2036f18>
 1dbcc1a:	48 89 8f 40 88 04 00 	mov    %rcx,0x48840(%rdi)
 1dbcc21:	48 8d 0d b8 d9 ff ff 	lea    -0x2648(%rip),%rcx        # 1dba5e0 <_ZSt15get_new_handlerv@@Base-0x2036928>
 1dbcc28:	48 89 8f 48 88 04 00 	mov    %rcx,0x48848(%rdi)
 1dbcc2f:	48 8d 0d da ab ff ff 	lea    -0x5426(%rip),%rcx        # 1db7810 <_ZSt15get_new_handlerv@@Base-0x20396f8>
 1dbcc36:	48 89 8f 50 88 04 00 	mov    %rcx,0x48850(%rdi)
 1dbcc3d:	48 8d 0d 2c ad ff ff 	lea    -0x52d4(%rip),%rcx        # 1db7970 <_ZSt15get_new_handlerv@@Base-0x2039598>
 1dbcc44:	48 89 8f 58 88 04 00 	mov    %rcx,0x48858(%rdi)
 1dbcc4b:	c5 fe 7f 87 60 88 04 00 	vmovdqu %ymm0,0x48860(%rdi)
 1dbcc53:	48 8d 0d f6 9d ff ff 	lea    -0x620a(%rip),%rcx        # 1db6a50 <_ZSt15get_new_handlerv@@Base-0x203a4b8>
 1dbcc5a:	48 89 8f 80 88 04 00 	mov    %rcx,0x48880(%rdi)
 1dbcc61:	48 8d 0d c8 9f ff ff 	lea    -0x6038(%rip),%rcx        # 1db6c30 <_ZSt15get_new_handlerv@@Base-0x203a2d8>
 1dbcc68:	48 89 8f 88 88 04 00 	mov    %rcx,0x48888(%rdi)
 1dbcc6f:	48 8d 0d 6a b0 ff ff 	lea    -0x4f96(%rip),%rcx        # 1db7ce0 <_ZSt15get_new_handlerv@@Base-0x2039228>
 1dbcc76:	48 89 8f 90 88 04 00 	mov    %rcx,0x48890(%rdi)
 1dbcc7d:	48 8d 0d 6c a1 ff ff 	lea    -0x5e94(%rip),%rcx        # 1db6df0 <_ZSt15get_new_handlerv@@Base-0x203a118>
 1dbcc84:	48 89 8f 98 88 04 00 	mov    %rcx,0x48898(%rdi)
 1dbcc8b:	48 8d 0d 9e aa ff ff 	lea    -0x5562(%rip),%rcx        # 1db7730 <_ZSt15get_new_handlerv@@Base-0x20397d8>
 1dbcc92:	48 89 8f a0 88 04 00 	mov    %rcx,0x488a0(%rdi)
 1dbcc99:	48 8d 0d 30 ae ff ff 	lea    -0x51d0(%rip),%rcx        # 1db7ad0 <_ZSt15get_new_handlerv@@Base-0x2039438>
 1dbcca0:	48 89 8f a8 88 04 00 	mov    %rcx,0x488a8(%rdi)
 1dbcca7:	48 8d 0d 32 b1 ff ff 	lea    -0x4ece(%rip),%rcx        # 1db7de0 <_ZSt15get_new_handlerv@@Base-0x2039128>
 1dbccae:	48 89 8f b0 88 04 00 	mov    %rcx,0x488b0(%rdi)
 1dbccb5:	48 8d 0d 24 b2 ff ff 	lea    -0x4ddc(%rip),%rcx        # 1db7ee0 <_ZSt15get_new_handlerv@@Base-0x2039028>
 1dbccbc:	48 89 8f b8 88 04 00 	mov    %rcx,0x488b8(%rdi)
 1dbccc3:	48 8d 0d 26 a2 ff ff 	lea    -0x5dda(%rip),%rcx        # 1db6ef0 <_ZSt15get_new_handlerv@@Base-0x203a018>
 1dbccca:	48 89 8f c0 88 04 00 	mov    %rcx,0x488c0(%rdi)
 1dbccd1:	48 8d 0d f8 a4 ff ff 	lea    -0x5b08(%rip),%rcx        # 1db71d0 <_ZSt15get_new_handlerv@@Base-0x2039d38>
 1dbccd8:	48 89 8f c8 88 04 00 	mov    %rcx,0x488c8(%rdi)
 1dbccdf:	48 8d 0d ea b7 ff ff 	lea    -0x4816(%rip),%rcx        # 1db84d0 <_ZSt15get_new_handlerv@@Base-0x2038a38>
 1dbcce6:	48 89 8f d0 88 04 00 	mov    %rcx,0x488d0(%rdi)
 1dbcced:	48 8d 0d cc a5 ff ff 	lea    -0x5a34(%rip),%rcx        # 1db72c0 <_ZSt15get_new_handlerv@@Base-0x2039c48>
 1dbccf4:	48 89 8f d8 88 04 00 	mov    %rcx,0x488d8(%rdi)
 1dbccfb:	48 8d 0d 3e b4 ff ff 	lea    -0x4bc2(%rip),%rcx        # 1db8140 <_ZSt15get_new_handlerv@@Base-0x2038dc8>
 1dbcd02:	48 89 8f e0 88 04 00 	mov    %rcx,0x488e0(%rdi)
 1dbcd09:	48 8d 0d 70 b5 ff ff 	lea    -0x4a90(%rip),%rcx        # 1db8280 <_ZSt15get_new_handlerv@@Base-0x2038c88>
 1dbcd10:	48 89 8f e8 88 04 00 	mov    %rcx,0x488e8(%rdi)
 1dbcd17:	48 8d 0d b2 b8 ff ff 	lea    -0x474e(%rip),%rcx        # 1db85d0 <_ZSt15get_new_handlerv@@Base-0x2038938>
 1dbcd1e:	48 89 8f f0 88 04 00 	mov    %rcx,0x488f0(%rdi)
 1dbcd25:	48 8d 0d 14 cf ff ff 	lea    -0x30ec(%rip),%rcx        # 1db9c40 <_ZSt15get_new_handlerv@@Base-0x20372c8>
 1dbcd2c:	48 89 8f f8 88 04 00 	mov    %rcx,0x488f8(%rdi)
 1dbcd33:	48 8d 0d d6 9f ff ff 	lea    -0x602a(%rip),%rcx        # 1db6d10 <_ZSt15get_new_handlerv@@Base-0x203a1f8>
 1dbcd3a:	48 89 8f 00 89 04 00 	mov    %rcx,0x48900(%rdi)
 1dbcd41:	48 8d 0d e8 2a 00 00 	lea    0x2ae8(%rip),%rcx        # 1dbf830 <_ZSt15get_new_handlerv@@Base-0x20316d8>
 1dbcd48:	48 89 8f 08 89 04 00 	mov    %rcx,0x48908(%rdi)
 1dbcd4f:	48 89 87 10 89 04 00 	mov    %rax,0x48910(%rdi)
 1dbcd56:	48 89 87 18 89 04 00 	mov    %rax,0x48918(%rdi)
 1dbcd5d:	48 8d 0d 4c ae ff ff 	lea    -0x51b4(%rip),%rcx        # 1db7bb0 <_ZSt15get_new_handlerv@@Base-0x2039358>
 1dbcd64:	48 89 8f 20 89 04 00 	mov    %rcx,0x48920(%rdi)
 1dbcd6b:	48 8d 0d ee 28 00 00 	lea    0x28ee(%rip),%rcx        # 1dbf660 <_ZSt15get_new_handlerv@@Base-0x20318a8>
 1dbcd72:	48 89 8f 28 89 04 00 	mov    %rcx,0x48928(%rdi)
 1dbcd79:	48 89 87 30 89 04 00 	mov    %rax,0x48930(%rdi)
 1dbcd80:	48 8d 0d a9 9d ff ff 	lea    -0x6257(%rip),%rcx        # 1db6b30 <_ZSt15get_new_handlerv@@Base-0x203a3d8>
 1dbcd87:	48 89 8f 38 89 04 00 	mov    %rcx,0x48938(%rdi)
 1dbcd8e:	48 8d 0d 4b a2 ff ff 	lea    -0x5db5(%rip),%rcx        # 1db6fe0 <_ZSt15get_new_handlerv@@Base-0x2039f28>
 1dbcd95:	48 89 8f 40 89 04 00 	mov    %rcx,0x48940(%rdi)
 1dbcd9c:	48 8d 0d 1d 30 00 00 	lea    0x301d(%rip),%rcx        # 1dbfdc0 <_ZSt15get_new_handlerv@@Base-0x2031148>
 1dbcda3:	48 89 8f 48 89 04 00 	mov    %rcx,0x48948(%rdi)
 1dbcdaa:	48 89 87 50 89 04 00 	mov    %rax,0x48950(%rdi)
 1dbcdb1:	48 89 87 58 89 04 00 	mov    %rax,0x48958(%rdi)
 1dbcdb8:	48 8d 0d 51 b2 ff ff 	lea    -0x4daf(%rip),%rcx        # 1db8010 <_ZSt15get_new_handlerv@@Base-0x2038ef8>
 1dbcdbf:	48 89 8f 60 89 04 00 	mov    %rcx,0x48960(%rdi)
 1dbcdc6:	48 8d 0d 23 2e 00 00 	lea    0x2e23(%rip),%rcx        # 1dbfbf0 <_ZSt15get_new_handlerv@@Base-0x2031318>
 1dbcdcd:	48 89 8f 68 89 04 00 	mov    %rcx,0x48968(%rdi)
 1dbcdd4:	48 89 87 70 89 04 00 	mov    %rax,0x48970(%rdi)
 1dbcddb:	48 8d 0d ee a2 ff ff 	lea    -0x5d12(%rip),%rcx        # 1db70d0 <_ZSt15get_new_handlerv@@Base-0x2039e38>
 1dbcde2:	48 89 8f 78 89 04 00 	mov    %rcx,0x48978(%rdi)
 1dbcde9:	48 8d 0d d0 b5 ff ff 	lea    -0x4a30(%rip),%rcx        # 1db83c0 <_ZSt15get_new_handlerv@@Base-0x2038b48>
 1dbcdf0:	48 89 8f 80 89 04 00 	mov    %rcx,0x48980(%rdi)
 1dbcdf7:	48 89 87 88 89 04 00 	mov    %rax,0x48988(%rdi)
 1dbcdfe:	48 8d 0d 5b b6 ff ff 	lea    -0x49a5(%rip),%rcx        # 1db8460 <_ZSt15get_new_handlerv@@Base-0x2038aa8>
 1dbce05:	48 89 8f 90 89 04 00 	mov    %rcx,0x48990(%rdi)
 1dbce0c:	48 8d 0d 1d b6 ff ff 	lea    -0x49e3(%rip),%rcx        # 1db8430 <_ZSt15get_new_handlerv@@Base-0x2038ad8>
 1dbce13:	48 89 8f 98 89 04 00 	mov    %rcx,0x48998(%rdi)
 1dbce1a:	48 8d 0d af c4 ff ff 	lea    -0x3b51(%rip),%rcx        # 1db92d0 <_ZSt15get_new_handlerv@@Base-0x2037c38>
 1dbce21:	48 89 8f a0 89 04 00 	mov    %rcx,0x489a0(%rdi)
 1dbce28:	48 89 87 a8 89 04 00 	mov    %rax,0x489a8(%rdi)
 1dbce2f:	48 8d 0d 8a c5 ff ff 	lea    -0x3a76(%rip),%rcx        # 1db93c0 <_ZSt15get_new_handlerv@@Base-0x2037b48>
 1dbce36:	48 89 8f b0 89 04 00 	mov    %rcx,0x489b0(%rdi)
 1dbce3d:	48 8d 0d 3c c5 ff ff 	lea    -0x3ac4(%rip),%rcx        # 1db9380 <_ZSt15get_new_handlerv@@Base-0x2037b88>
 1dbce44:	48 89 8f b8 89 04 00 	mov    %rcx,0x489b8(%rdi)
 1dbce4b:	48 8d 0d be 9b ff ff 	lea    -0x6442(%rip),%rcx        # 1db6a10 <_ZSt15get_new_handlerv@@Base-0x203a4f8>
 1dbce52:	48 89 8f c0 89 04 00 	mov    %rcx,0x489c0(%rdi)
 1dbce59:	48 8d 0d 20 c3 ff ff 	lea    -0x3ce0(%rip),%rcx        # 1db9180 <_ZSt15get_new_handlerv@@Base-0x2037d88>
 1dbce60:	48 89 8f c8 89 04 00 	mov    %rcx,0x489c8(%rdi)
 1dbce67:	48 89 87 d0 89 04 00 	mov    %rax,0x489d0(%rdi)
 1dbce6e:	48 89 87 d8 89 04 00 	mov    %rax,0x489d8(%rdi)
 1dbce75:	48 8d 0d 74 17 00 00 	lea    0x1774(%rip),%rcx        # 1dbe5f0 <_ZSt15get_new_handlerv@@Base-0x2032918>
 1dbce7c:	48 89 8f e0 89 04 00 	mov    %rcx,0x489e0(%rdi)
 1dbce83:	48 8d 0d c6 16 00 00 	lea    0x16c6(%rip),%rcx        # 1dbe550 <_ZSt15get_new_handlerv@@Base-0x20329b8>
 1dbce8a:	48 89 8f e8 89 04 00 	mov    %rcx,0x489e8(%rdi)
 1dbce91:	48 89 87 f0 89 04 00 	mov    %rax,0x489f0(%rdi)
 1dbce98:	48 8d 0d 99 c5 ff ff 	lea    -0x3a67(%rip),%rcx        # 1db9438 <_ZSt15get_new_handlerv@@Base-0x2037ad0>
 1dbce9f:	48 89 8f f8 89 04 00 	mov    %rcx,0x489f8(%rdi)
 1dbcea6:	48 8d 0d 53 c3 ff ff 	lea    -0x3cad(%rip),%rcx        # 1db9200 <_ZSt15get_new_handlerv@@Base-0x2037d08>
 1dbcead:	48 89 8f 00 8a 04 00 	mov    %rcx,0x48a00(%rdi)
 1dbceb4:	48 8d 0d 85 c3 ff ff 	lea    -0x3c7b(%rip),%rcx        # 1db9240 <_ZSt15get_new_handlerv@@Base-0x2037cc8>
 1dbcebb:	48 89 8f 08 8a 04 00 	mov    %rcx,0x48a08(%rdi)
 1dbcec2:	48 8d 0d 57 c3 ff ff 	lea    -0x3ca9(%rip),%rcx        # 1db9220 <_ZSt15get_new_handlerv@@Base-0x2037ce8>
 1dbcec9:	48 89 8f 10 8a 04 00 	mov    %rcx,0x48a10(%rdi)
 1dbced0:	48 8d 0d 89 c3 ff ff 	lea    -0x3c77(%rip),%rcx        # 1db9260 <_ZSt15get_new_handlerv@@Base-0x2037ca8>
 1dbced7:	48 89 8f 18 8a 04 00 	mov    %rcx,0x48a18(%rdi)
 1dbcede:	48 8d 0d 5b d2 ff ff 	lea    -0x2da5(%rip),%rcx        # 1dba140 <_ZSt15get_new_handlerv@@Base-0x2036dc8>
 1dbcee5:	48 89 8f 20 8a 04 00 	mov    %rcx,0x48a20(%rdi)
 1dbceec:	48 89 87 28 8a 04 00 	mov    %rax,0x48a28(%rdi)
 1dbcef3:	48 8d 0d c6 d2 ff ff 	lea    -0x2d3a(%rip),%rcx        # 1dba1c0 <_ZSt15get_new_handlerv@@Base-0x2036d48>
 1dbcefa:	48 89 8f 30 8a 04 00 	mov    %rcx,0x48a30(%rdi)
 1dbcf01:	48 8d 0d 78 d2 ff ff 	lea    -0x2d88(%rip),%rcx        # 1dba180 <_ZSt15get_new_handlerv@@Base-0x2036d88>
 1dbcf08:	48 89 8f 38 8a 04 00 	mov    %rcx,0x48a38(%rdi)
 1dbcf0f:	48 8d 0d 6a c3 ff ff 	lea    -0x3c96(%rip),%rcx        # 1db9280 <_ZSt15get_new_handlerv@@Base-0x2037c88>
 1dbcf16:	48 89 8f 40 8a 04 00 	mov    %rcx,0x48a40(%rdi)
 1dbcf1d:	48 8d 0d 1c d3 ff ff 	lea    -0x2ce4(%rip),%rcx        # 1dba240 <_ZSt15get_new_handlerv@@Base-0x2036cc8>
 1dbcf24:	48 89 8f 48 8a 04 00 	mov    %rcx,0x48a48(%rdi)
 1dbcf2b:	48 8d 0d 7e a6 ff ff 	lea    -0x5982(%rip),%rcx        # 1db75b0 <_ZSt15get_new_handlerv@@Base-0x2039958>
 1dbcf32:	48 89 8f 50 8a 04 00 	mov    %rcx,0x48a50(%rdi)
 1dbcf39:	48 8d 0d 00 c1 ff ff 	lea    -0x3f00(%rip),%rcx        # 1db9040 <_ZSt15get_new_handlerv@@Base-0x2037ec8>
 1dbcf40:	48 89 8f 58 8a 04 00 	mov    %rcx,0x48a58(%rdi)
 1dbcf47:	48 8d 0d b2 d1 ff ff 	lea    -0x2e4e(%rip),%rcx        # 1dba100 <_ZSt15get_new_handlerv@@Base-0x2036e08>
 1dbcf4e:	48 89 8f 60 8a 04 00 	mov    %rcx,0x48a60(%rdi)
 1dbcf55:	48 8d 0d b4 d6 ff ff 	lea    -0x294c(%rip),%rcx        # 1dba610 <_ZSt15get_new_handlerv@@Base-0x20368f8>
 1dbcf5c:	48 89 8f 68 8a 04 00 	mov    %rcx,0x48a68(%rdi)
 1dbcf63:	48 8d 0d 56 c0 ff ff 	lea    -0x3faa(%rip),%rcx        # 1db8fc0 <_ZSt15get_new_handlerv@@Base-0x2037f48>
 1dbcf6a:	48 89 8f 70 8a 04 00 	mov    %rcx,0x48a70(%rdi)
 1dbcf71:	48 8d 0d e8 d0 ff ff 	lea    -0x2f18(%rip),%rcx        # 1dba060 <_ZSt15get_new_handlerv@@Base-0x2036ea8>
 1dbcf78:	48 89 8f 78 8a 04 00 	mov    %rcx,0x48a78(%rdi)
 1dbcf7f:	48 8d 0d 0a a4 ff ff 	lea    -0x5bf6(%rip),%rcx        # 1db7390 <_ZSt15get_new_handlerv@@Base-0x2039b78>
 1dbcf86:	48 89 8f 80 8a 04 00 	mov    %rcx,0x48a80(%rdi)
 1dbcf8d:	48 8d 0d dc ba ff ff 	lea    -0x4524(%rip),%rcx        # 1db8a70 <_ZSt15get_new_handlerv@@Base-0x2038498>
 1dbcf94:	48 89 8f 88 8a 04 00 	mov    %rcx,0x48a88(%rdi)
 1dbcf9b:	48 8d 0d ee b4 ff ff 	lea    -0x4b12(%rip),%rcx        # 1db8490 <_ZSt15get_new_handlerv@@Base-0x2038a78>
 1dbcfa2:	48 89 8f 90 8a 04 00 	mov    %rcx,0x48a90(%rdi)
 1dbcfa9:	48 8d 0d 50 c4 ff ff 	lea    -0x3bb0(%rip),%rcx        # 1db9400 <_ZSt15get_new_handlerv@@Base-0x2037b08>
 1dbcfb0:	48 89 8f 98 8a 04 00 	mov    %rcx,0x48a98(%rdi)
 1dbcfb7:	48 8d 0d 12 a4 ff ff 	lea    -0x5bee(%rip),%rcx        # 1db73d0 <_ZSt15get_new_handlerv@@Base-0x2039b38>
 1dbcfbe:	48 89 8f a0 8a 04 00 	mov    %rcx,0x48aa0(%rdi)
 1dbcfc5:	48 8d 0d e4 9e ff ff 	lea    -0x611c(%rip),%rcx        # 1db6eb0 <_ZSt15get_new_handlerv@@Base-0x203a058>
 1dbcfcc:	48 89 8f a8 8a 04 00 	mov    %rcx,0x48aa8(%rdi)
 1dbcfd3:	48 8d 0d 26 ba ff ff 	lea    -0x45da(%rip),%rcx        # 1db8a00 <_ZSt15get_new_handlerv@@Base-0x2038508>
 1dbcfda:	48 89 8f b0 8a 04 00 	mov    %rcx,0x48ab0(%rdi)
 1dbcfe1:	48 8d 0d b8 af ff ff 	lea    -0x5048(%rip),%rcx        # 1db7fa0 <_ZSt15get_new_handlerv@@Base-0x2038f68>
 1dbcfe8:	48 89 8f b8 8a 04 00 	mov    %rcx,0x48ab8(%rdi)
 1dbcfef:	48 89 87 c0 8a 04 00 	mov    %rax,0x48ac0(%rdi)
 1dbcff6:	48 89 87 c8 8a 04 00 	mov    %rax,0x48ac8(%rdi)
 1dbcffd:	48 8d 0d ec b3 ff ff 	lea    -0x4c14(%rip),%rcx        # 1db83f0 <_ZSt15get_new_handlerv@@Base-0x2038b18>
 1dbd004:	48 89 8f d0 8a 04 00 	mov    %rcx,0x48ad0(%rdi)
 1dbd00b:	48 8d 0d 2e c3 ff ff 	lea    -0x3cd2(%rip),%rcx        # 1db9340 <_ZSt15get_new_handlerv@@Base-0x2037bc8>
 1dbd012:	48 89 8f d8 8a 04 00 	mov    %rcx,0x48ad8(%rdi)
 1dbd019:	48 8d 0d 60 bf ff ff 	lea    -0x40a0(%rip),%rcx        # 1db8f80 <_ZSt15get_new_handlerv@@Base-0x2037f88>
 1dbd020:	48 89 8f e0 8a 04 00 	mov    %rcx,0x48ae0(%rdi)
 1dbd027:	48 8d 0d f2 cf ff ff 	lea    -0x300e(%rip),%rcx        # 1dba020 <_ZSt15get_new_handlerv@@Base-0x2036ee8>
 1dbd02e:	48 89 8f e8 8a 04 00 	mov    %rcx,0x48ae8(%rdi)
 1dbd035:	48 8d 0d 04 c1 ff ff 	lea    -0x3efc(%rip),%rcx        # 1db9140 <_ZSt15get_new_handlerv@@Base-0x2037dc8>
 1dbd03c:	48 89 8f f0 8a 04 00 	mov    %rcx,0x48af0(%rdi)
 1dbd043:	48 8d 0d b6 d1 ff ff 	lea    -0x2e4a(%rip),%rcx        # 1dba200 <_ZSt15get_new_handlerv@@Base-0x2036d08>
 1dbd04a:	48 89 8f f8 8a 04 00 	mov    %rcx,0x48af8(%rdi)
 1dbd051:	48 8d 0d 38 b7 ff ff 	lea    -0x48c8(%rip),%rcx        # 1db8790 <_ZSt15get_new_handlerv@@Base-0x2038778>
 1dbd058:	48 89 8f 00 8b 04 00 	mov    %rcx,0x48b00(%rdi)
 1dbd05f:	48 8d 0d 5a c5 ff ff 	lea    -0x3aa6(%rip),%rcx        # 1db95c0 <_ZSt15get_new_handlerv@@Base-0x2037948>
 1dbd066:	48 89 8f 08 8b 04 00 	mov    %rcx,0x48b08(%rdi)
 1dbd06d:	48 8d 0d ec b7 ff ff 	lea    -0x4814(%rip),%rcx        # 1db8860 <_ZSt15get_new_handlerv@@Base-0x20386a8>
 1dbd074:	48 89 8f 10 8b 04 00 	mov    %rcx,0x48b10(%rdi)
 1dbd07b:	48 8d 0d ce c6 ff ff 	lea    -0x3932(%rip),%rcx        # 1db9750 <_ZSt15get_new_handlerv@@Base-0x20377b8>
 1dbd082:	48 89 8f 18 8b 04 00 	mov    %rcx,0x48b18(%rdi)
 1dbd089:	48 8d 0d 30 b6 ff ff 	lea    -0x49d0(%rip),%rcx        # 1db86c0 <_ZSt15get_new_handlerv@@Base-0x2038848>
 1dbd090:	48 89 8f 20 8b 04 00 	mov    %rcx,0x48b20(%rdi)
 1dbd097:	48 89 87 28 8b 04 00 	mov    %rax,0x48b28(%rdi)
 1dbd09e:	48 8d 0d 8b b8 ff ff 	lea    -0x4775(%rip),%rcx        # 1db8930 <_ZSt15get_new_handlerv@@Base-0x20385d8>
 1dbd0a5:	48 89 8f 30 8b 04 00 	mov    %rcx,0x48b30(%rdi)
 1dbd0ac:	48 89 87 38 8b 04 00 	mov    %rax,0x48b38(%rdi)
 1dbd0b3:	48 8d 0d f6 bf ff ff 	lea    -0x400a(%rip),%rcx        # 1db90b0 <_ZSt15get_new_handlerv@@Base-0x2037e58>
 1dbd0ba:	48 89 8f 40 8b 04 00 	mov    %rcx,0x48b40(%rdi)
 1dbd0c1:	48 89 87 48 8b 04 00 	mov    %rax,0x48b48(%rdi)
 1dbd0c8:	48 8d 0d 41 c0 ff ff 	lea    -0x3fbf(%rip),%rcx        # 1db9110 <_ZSt15get_new_handlerv@@Base-0x2037df8>
 1dbd0cf:	48 89 8f 50 8b 04 00 	mov    %rcx,0x48b50(%rdi)
 1dbd0d6:	48 8d 0d 03 c0 ff ff 	lea    -0x3ffd(%rip),%rcx        # 1db90e0 <_ZSt15get_new_handlerv@@Base-0x2037e28>
 1dbd0dd:	48 89 8f 58 8b 04 00 	mov    %rcx,0x48b58(%rdi)
 1dbd0e4:	48 8d 0d 65 d5 ff ff 	lea    -0x2a9b(%rip),%rcx        # 1dba650 <_ZSt15get_new_handlerv@@Base-0x20368b8>
 1dbd0eb:	48 89 8f 60 8b 04 00 	mov    %rcx,0x48b60(%rdi)
 1dbd0f2:	48 89 87 68 8b 04 00 	mov    %rax,0x48b68(%rdi)
 1dbd0f9:	48 8d 0d c0 d5 ff ff 	lea    -0x2a40(%rip),%rcx        # 1dba6c0 <_ZSt15get_new_handlerv@@Base-0x2036848>
 1dbd100:	48 89 8f 70 8b 04 00 	mov    %rcx,0x48b70(%rdi)
 1dbd107:	48 8d 0d 72 d5 ff ff 	lea    -0x2a8e(%rip),%rcx        # 1dba680 <_ZSt15get_new_handlerv@@Base-0x2036888>
 1dbd10e:	48 89 8f 78 8b 04 00 	mov    %rcx,0x48b78(%rdi)
 1dbd115:	48 8d 0d d4 bc ff ff 	lea    -0x432c(%rip),%rcx        # 1db8df0 <_ZSt15get_new_handlerv@@Base-0x2038118>
 1dbd11c:	48 89 8f 80 8c 04 00 	mov    %rcx,0x48c80(%rdi)
 1dbd123:	48 8d 0d 86 ba ff ff 	lea    -0x457a(%rip),%rcx        # 1db8bb0 <_ZSt15get_new_handlerv@@Base-0x2038358>
 1dbd12a:	48 89 8f 88 8c 04 00 	mov    %rcx,0x48c88(%rdi)
 1dbd131:	48 8d 0d 48 ca ff ff 	lea    -0x35b8(%rip),%rcx        # 1db9b80 <_ZSt15get_new_handlerv@@Base-0x2037388>
 1dbd138:	48 89 8f 90 8c 04 00 	mov    %rcx,0x48c90(%rdi)
 1dbd13f:	48 8d 0d fa c7 ff ff 	lea    -0x3806(%rip),%rcx        # 1db9940 <_ZSt15get_new_handlerv@@Base-0x20375c8>
 1dbd146:	48 89 8f 98 8c 04 00 	mov    %rcx,0x48c98(%rdi)
 1dbd14d:	c5 fe 7f 87 a0 8c 04 00 	vmovdqu %ymm0,0x48ca0(%rdi)
 1dbd155:	48 8d 0d a4 c3 ff ff 	lea    -0x3c5c(%rip),%rcx        # 1db9500 <_ZSt15get_new_handlerv@@Base-0x2037a08>
 1dbd15c:	48 89 8f c0 8c 04 00 	mov    %rcx,0x48cc0(%rdi)
 1dbd163:	48 8d 0d 56 d1 ff ff 	lea    -0x2eaa(%rip),%rcx        # 1dba2c0 <_ZSt15get_new_handlerv@@Base-0x2036c48>
 1dbd16a:	48 89 8f c8 8c 04 00 	mov    %rcx,0x48cc8(%rdi)
 1dbd171:	48 8d 0d 18 c5 ff ff 	lea    -0x3ae8(%rip),%rcx        # 1db9690 <_ZSt15get_new_handlerv@@Base-0x2037878>
 1dbd178:	48 89 8f d0 8c 04 00 	mov    %rcx,0x48cd0(%rdi)
 1dbd17f:	48 8d 0d fa d1 ff ff 	lea    -0x2e06(%rip),%rcx        # 1dba380 <_ZSt15get_new_handlerv@@Base-0x2036b88>
 1dbd186:	48 89 8f d8 8c 04 00 	mov    %rcx,0x48cd8(%rdi)
 1dbd18d:	48 8d 0d ac c2 ff ff 	lea    -0x3d54(%rip),%rcx        # 1db9440 <_ZSt15get_new_handlerv@@Base-0x2037ac8>
 1dbd194:	48 89 8f e0 8c 04 00 	mov    %rcx,0x48ce0(%rdi)
 1dbd19b:	48 89 87 e8 8c 04 00 	mov    %rax,0x48ce8(%rdi)
 1dbd1a2:	48 8d 0d 77 c6 ff ff 	lea    -0x3989(%rip),%rcx        # 1db9820 <_ZSt15get_new_handlerv@@Base-0x20376e8>
 1dbd1a9:	48 89 8f f0 8c 04 00 	mov    %rcx,0x48cf0(%rdi)
 1dbd1b0:	48 89 87 f8 8c 04 00 	mov    %rax,0x48cf8(%rdi)
 1dbd1b7:	48 8d 05 62 d3 ff ff 	lea    -0x2c9e(%rip),%rax        # 1dba520 <_ZSt15get_new_handlerv@@Base-0x20369e8>
 1dbd1be:	48 89 87 00 8d 04 00 	mov    %rax,0x48d00(%rdi)
 1dbd1c5:	48 8d 05 74 d2 ff ff 	lea    -0x2d8c(%rip),%rax        # 1dba440 <_ZSt15get_new_handlerv@@Base-0x2036ac8>
 1dbd1cc:	48 89 87 08 8d 04 00 	mov    %rax,0x48d08(%rdi)
 1dbd1d3:	48 8d 05 d6 d5 ff ff 	lea    -0x2a2a(%rip),%rax        # 1dba7b0 <_ZSt15get_new_handlerv@@Base-0x2036758>
 1dbd1da:	48 89 87 10 8d 04 00 	mov    %rax,0x48d10(%rdi)
 1dbd1e1:	48 8d 05 08 d5 ff ff 	lea    -0x2af8(%rip),%rax        # 1dba6f0 <_ZSt15get_new_handlerv@@Base-0x2036818>
 1dbd1e8:	48 89 87 18 8d 04 00 	mov    %rax,0x48d18(%rdi)
 1dbd1ef:	c5 fe 7f 87 20 8d 04 00 	vmovdqu %ymm0,0x48d20(%rdi)
 1dbd1f7:	c5 fe 7f 87 40 8d 04 00 	vmovdqu %ymm0,0x48d40(%rdi)
 1dbd1ff:	c5 fe 7f 87 60 8d 04 00 	vmovdqu %ymm0,0x48d60(%rdi)
 1dbd207:	c5 f8 77             	vzeroupper
 1dbd20a:	c3                   	ret
