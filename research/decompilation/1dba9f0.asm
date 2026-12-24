01eba9f0	PUSH RBP
01eba9f1	PUSH R14
01eba9f3	PUSH RBX
01eba9f4	SUB RSP,0x10
01eba9f8	SHR ESI,0x2
01eba9fb	AND ESI,0x3fff
01ebaa01	CMP ESI,0x1
01ebaa04	JZ 0x01ebaa78
01ebaa06	CMP ESI,0x3
01ebaa09	JZ 0x01ebaa51
01ebaa0b	CMP ESI,0x4
01ebaa0e	JNZ 0x01ebaaf6
01ebaa14	MOV ESI,dword ptr [RDI + 0x48730]
01ebaa1a	AND EDX,ECX
01ebaa1c	CMP ESI,EDX
01ebaa1e	JZ 0x01ebab69
01ebaa24	MOV EAX,EDX
01ebaa26	INC EAX
01ebaa28	JZ 0x01ebade8
01ebaa2e	MOV EBX,EDX
01ebaa30	MOV R8D,EAX
01ebaa33	MOV RAX,qword ptr [RDI + 0x4af78]
01ebaa3a	MOV RDX,RAX
01ebaa3d	SHR RDX,0x20
01ebaa41	JZ 0x01ebab19
01ebaa47	XOR EDX,EDX
01ebaa49	DIV R8
01ebaa4c	JMP 0x01ebab1e
01ebaa51	MOV EAX,dword ptr [RDI + 0x4af38]
01ebaa57	AND EAX,0xfffffffb
01ebaa5a	MOV dword ptr [RDI + 0x4af38],EAX
01ebaa60	TEST dword ptr [RDI + 0x4af3c],EAX
01ebaa66	JNZ 0x01ebad98
01ebaa6c	AND byte ptr [RDI + 0x4a941],0xfb
01ebaa73	JMP 0x01ebad98
01ebaa78	ANDN EAX,ECX,dword ptr [RDI + 0x48724]
01ebaa81	AND EDX,ECX
01ebaa83	OR EDX,EAX
01ebaa85	MOV dword ptr [RDI + 0x48724],EDX
01ebaa8b	JZ 0x01ebad98
01ebaa91	TEST byte ptr [RDI + 0x4872f],0x40
01ebaa98	JZ 0x01ebabb7
01ebaa9e	MOV RCX,qword ptr [RDI + 0x48748]
01ebaaa5	XOR EBX,EBX
01ebaaa7	TEST RCX,RCX
01ebaaaa	JZ 0x01ebab85
01ebaab0	CMP byte ptr [RDI + 0x499f0],0x0
01ebaab7	JZ 0x01ebab85
01ebaabd	MOV RDX,qword ptr [RDI + 0x499e8]
01ebaac4	XOR EAX,EAX
01ebaac6	SUB RDX,qword ptr [RDI + 0x4a920]
01ebaacd	CMOVNC RAX,RDX
01ebaad1	IMUL RAX,qword ptr [RDI + 0x48740]
01ebaad9	MOV RDX,RAX
01ebaadc	OR RDX,RCX
01ebaadf	SHR RDX,0x20
01ebaae3	JZ 0x01ebab7b
01ebaae9	XOR EDX,EDX
01ebaaeb	DIV RCX
01ebaaee	MOV RBX,RAX
01ebaaf1	JMP 0x01ebab81
01ebaaf6	CMP ESI,0x6
01ebaaf9	JNC 0x01ebadc6
01ebaaff	ANDN EAX,ECX,dword ptr [RDI + RSI*0x4 + 0x48720]
01ebab09	AND EDX,ECX
01ebab0b	OR EDX,EAX
01ebab0d	MOV dword ptr [RDI + RSI*0x4 + 0x48720],EDX
01ebab14	JMP 0x01ebad98
01ebab19	XOR EDX,EDX
01ebab1b	DIV R8D
01ebab1e	MOV qword ptr [RDI + 0x48770],RAX
01ebab25	MOV R8,qword ptr [RDI + 0x4b260]
01ebab2c	TEST R8,R8
01ebab2f	MOV EDX,EBX
01ebab31	JZ 0x01ebab69
01ebab33	MOV RDX,0x200008010
01ebab3d	MOV qword ptr [RSP + 0x4],RDX
01ebab42	MOV dword ptr [RSP + 0xc],EAX
01ebab46	LEA RSI,[RSP + 0x4]
01ebab4b	MOV R14,RDI
01ebab4e	MOV RDI,R8
01ebab51	XOR EDX,EDX
01ebab53	MOV EBP,ECX
01ebab55	CALL qword ptr [0x0415d588]
01ebab5b	MOV ECX,EBP
01ebab5d	MOV EDX,EBX
01ebab5f	MOV RDI,R14
01ebab62	MOV ESI,dword ptr [R14 + 0x48730]
01ebab69	ANDN EAX,ECX,ESI
01ebab6e	OR EAX,EDX
01ebab70	MOV dword ptr [RDI + 0x48730],EAX
01ebab76	JMP 0x01ebad98
01ebab7b	XOR EDX,EDX
01ebab7d	DIV ECX
01ebab7f	MOV EBX,EAX
01ebab81	AND RBX,-0x8
01ebab85	MOV RAX,qword ptr [RDI + 0x48768]
01ebab8c	MOV RDX,RAX
01ebab8f	SUB RDX,RBX
01ebab92	JBE 0x01ebabb7
01ebab94	MOV RSI,qword ptr [RDI + 0x48740]
01ebab9b	SUB RSI,RAX
01ebab9e	ADD RSI,qword ptr [RDI + 0x48738]
01ebaba5	MOV R14,RDI
01ebaba8	CALL 0x01d19dc0
01ebabad	MOV RDI,R14
01ebabb0	MOV qword ptr [R14 + 0x48768],RBX
01ebabb7	MOV R8,qword ptr [RDI + 0x48770]
01ebabbe	SHL R8,0x2
01ebabc2	TEST R8,R8
01ebabc5	JZ 0x01ebaddb
01ebabcb	MOV ESI,dword ptr [RDI + 0x4872c]
01ebabd1	VMOVQ XMM0,qword ptr [RDI + 0x48720]
01ebabd9	VPAND XMM0,XMM0,xmmword ptr [0x0032d780]
01ebabe1	VPEXTRD ECX,XMM0,0x1
01ebabe7	MOV RAX,qword ptr [RDI + 0x48db0]
01ebabee	IMUL RAX,RCX
01ebabf2	MOV RDX,RAX
01ebabf5	OR RDX,R8
01ebabf8	SHR RDX,0x20
01ebabfc	JZ 0x01ebad67
01ebac02	XOR EDX,EDX
01ebac04	DIV R8
01ebac07	TEST ESI,0x40000000
01ebac0d	JNZ 0x01ebad78
01ebac13	VPMOVZXDQ XMM1,XMM0
01ebac18	VMOVDQU xmmword ptr [RDI + 0x48738],XMM1
01ebac20	MOV qword ptr [RDI + 0x48748],RAX
01ebac27	OR ESI,0x40000000
01ebac2d	MOV dword ptr [RDI + 0x4872c],ESI
01ebac33	MOV EDX,ECX
01ebac35	MOV qword ptr [RDI + 0x48768],RDX
01ebac3c	VMOVD EDX,XMM0
01ebac40	CMP byte ptr [RDI + 0x48778],0x1
01ebac47	JNZ 0x01ebac56
01ebac49	ADD EDX,0x2000
01ebac4f	MOV qword ptr [RDI + 0x48738],RDX
01ebac56	ADD EDX,ECX
01ebac58	TEST EDX,0x1fff
01ebac5e	SETZ byte ptr [RDI + 0x48778]
01ebac65	ADD RAX,qword ptr [RDI + 0x4a920]
01ebac6c	MOV qword ptr [RDI + 0x499e8],RAX
01ebac73	MOV byte ptr [RDI + 0x499f0],0x1
01ebac7a	MOV RBX,RDI
01ebac7d	CALL 0x01ec0150
01ebac82	MOV EDX,dword ptr [RBX + 0x4af38]
01ebac88	OR EDX,0x4
01ebac8b	MOV dword ptr [RBX + 0x4af38],EDX
01ebac91	MOV RAX,qword ptr [RBX + 0x4a938]
01ebac98	MOV ECX,EAX
01ebac9a	AND ECX,0x7
01ebac9d	CMP ECX,0x1
01ebaca0	JNZ 0x01ebad98
01ebaca6	MOV RCX,qword ptr [RBX + 0x4a940]
01ebacad	TEST dword ptr [RBX + 0x4af3c],EDX
01ebacb3	JZ 0x01ebacc3
01ebacb5	OR RCX,0x400
01ebacbc	MOV qword ptr [RBX + 0x4a940],RCX
01ebacc3	MOV EDX,EAX
01ebacc5	AND EDX,ECX
01ebacc7	TEST EDX,0xff00
01ebaccd	JZ 0x01ebad98
01ebacd3	CMP byte ptr [RBX + 0x4af20],0x0
01ebacda	JZ 0x01ebada1
01ebace0	AND ECX,0xff00
01ebace6	MOV qword ptr [RBX + 0x4a940],RCX
01ebaced	MOV RDX,qword ptr [RBX + 0x48d90]
01ebacf4	MOV qword ptr [RBX + 0x4a948],RDX
01ebacfb	MOVZX ESI,byte ptr [RBX + 0x48d88]
01ebad02	CMP ESI,0x8
01ebad05	JA 0x01ebad2d
01ebad07	MOV R8D,0x118
01ebad0d	BT R8D,ESI
01ebad11	JNC 0x01ebad2d
01ebad13	MOV ESI,0x80000000
01ebad18	OR RCX,RSI
01ebad1b	MOV qword ptr [RBX + 0x4a940],RCX
01ebad22	ADD RDX,-0x4
01ebad26	MOV qword ptr [RBX + 0x4a948],RDX
01ebad2d	LEA RCX,[RAX + 0x2]
01ebad31	MOV qword ptr [RBX + 0x4a938],RCX
01ebad38	TEST EAX,0x400000
01ebad3d	MOV RAX,-0x7ffffe80
01ebad44	MOV RCX,-0x403ffc80
01ebad4b	CMOVZ RCX,RAX
01ebad4f	MOV qword ptr [RBX + 0x48d90],RCX
01ebad56	MOV byte ptr [RBX + 0x48d88],0x6
01ebad5d	ADD qword ptr [RBX + 0x4a920],0x2
01ebad65	JMP 0x01ebad98
01ebad67	XOR EDX,EDX
01ebad69	DIV R8D
01ebad6c	TEST ESI,0x40000000
01ebad72	JZ 0x01ebac13
01ebad78	VPMOVZXDQ XMM0,XMM0
01ebad7d	VMOVDQA xmmword ptr [RDI + 0x48750],XMM0
01ebad85	MOV qword ptr [RDI + 0x48760],RAX
01ebad8c	OR ESI,0x80000000
01ebad92	MOV dword ptr [RDI + 0x4872c],ESI
01ebad98	ADD RSP,0x10
01ebad9c	POP RBX
01ebad9d	POP R14
01ebad9f	POP RBP
01ebada0	RET
01ebada1	MOV RAX,qword ptr [RBX + 0x4a920]
01ebada8	MOV qword ptr [RBX + 0x49a48],RAX
01ebadaf	MOV byte ptr [RBX + 0x49a50],0x1
01ebadb6	MOV RDI,RBX
01ebadb9	ADD RSP,0x10
01ebadbd	POP RBX
01ebadbe	POP R14
01ebadc0	POP RBP
01ebadc1	JMP 0x01ec0150
01ebadc6	LEA RDX,[0x4005e28]
01ebadcd	MOV RDI,RSI
01ebadd0	MOV ESI,0x6
01ebadd5	CALL qword ptr [0x0415a238]
01ebaddb	LEA RDI,[0x4005e40]
01ebade2	CALL qword ptr [0x0415c2b0]
01ebade8	LEA RDI,[0x4005e10]
01ebadef	CALL qword ptr [0x0415c2b0]
