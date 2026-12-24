01e7bcf0	PUSH RBP
01e7bcf1	PUSH R15
01e7bcf3	PUSH R14
01e7bcf5	PUSH R13
01e7bcf7	PUSH R12
01e7bcf9	PUSH RBX
01e7bcfa	SUB RSP,0xa8
01e7bd01	MOV R12,RDI
01e7bd04	MOV EDI,0x2000
01e7bd09	CALL 0x01dcc1b0
01e7bd0e	XOR EDI,EDI
01e7bd10	CALL qword ptr [0x0415f510]
01e7bd16	MOV qword ptr [R12 + 0x4b550],RAX
01e7bd1e	TEST RAX,RAX
01e7bd21	JZ 0x01e7c0f3
01e7bd27	LEA RAX,[R12 + 0x4b4b0]
01e7bd2f	MOV qword ptr [RSP + 0x40],RAX
01e7bd34	LEA RAX,[R12 + 0x4b008]
01e7bd3c	MOV qword ptr [RSP + 0x78],RAX
01e7bd41	LEA R14,[R12 + 0x4b128]
01e7bd49	MOV RAX,qword ptr [R12 + 0x4b188]
01e7bd51	MOV qword ptr [RSP + 0x48],RAX
01e7bd56	MOV RAX,qword ptr [R12 + 0x4b190]
01e7bd5e	MOV qword ptr [RSP + 0x70],RAX
01e7bd63	XOR R15D,R15D
01e7bd66	MOV qword ptr [RSP + 0x8],R14
01e7bd6b	MOV qword ptr [RSP + 0x10],R12
01e7bd70	JMP 0x01e7bdae
01e7bd80	MOV ESI,0x47
01e7bd85	LEA RDI,[0x67d619]
01e7bd8c	CALL qword ptr [0x0415deb8]
01e7bd92	MOV R12,qword ptr [RSP + 0x10]
01e7bd97	MOV R14,qword ptr [RSP + 0x8]
01e7bd9c	MOV R15,qword ptr [RSP + 0x18]
01e7bda1	INC R15
01e7bda4	CMP R15,0x4
01e7bda8	JZ 0x01e7c0a5
01e7bdae	LEA R13,[R15 + R15*0x2]
01e7bdb2	CMP qword ptr [R14 + R13*0x8],-0x1
01e7bdb7	JZ 0x01e7bda1
01e7bdb9	CMP byte ptr [R12 + R15*0x1 + 0x4b1a0],0x1
01e7bdc2	JNZ 0x01e7bda1
01e7bdc4	MOV qword ptr [RSP + 0x18],R15
01e7bdc9	LEA RDI,[RSP + 0x58]
01e7bdce	CALL 0x01e78c90
01e7bdd3	MOV RBP,qword ptr [RSP + 0x60]
01e7bdd8	MOV RBX,qword ptr [RSP + 0x68]
01e7bddd	TEST RBX,RBX
01e7bde0	MOV qword ptr [RSP + 0x20],R13
01e7bde5	JZ 0x01e7bfb1
01e7bdeb	LEA R13,[R14 + R13*0x8]
01e7bdef	SHL RBX,0x2
01e7bdf3	XOR R14D,R14D
01e7bdf6	JMP 0x01e7be09
01e7be00	ADD R14,0x4
01e7be04	CMP RBX,R14
01e7be07	JZ 0x01e7be87
01e7be09	MOV EDI,dword ptr [RBP + R14*0x1]
01e7be0e	MOV dword ptr [RSP + 0x4],EDI
01e7be12	CALL qword ptr [0x0415f488]
01e7be18	TEST RAX,RAX
01e7be1b	JZ 0x01e7be00
01e7be1d	MOV R15,RAX
01e7be20	MOV RDI,RAX
01e7be23	CALL qword ptr [0x0415b328]
01e7be29	LEA RDI,[RSP + 0x28]
01e7be2e	MOV RSI,R15
01e7be31	MOV RDX,RAX
01e7be34	CALL qword ptr [0x0415aa20]
01e7be3a	CMP byte ptr [RSP + 0x28],0x0
01e7be3f	JNZ 0x01e7c0b7
01e7be45	MOV RDX,qword ptr [RSP + 0x38]
01e7be4a	CMP RDX,qword ptr [R13 + 0x10]
01e7be4e	JNZ 0x01e7be00
01e7be50	MOV RDI,qword ptr [RSP + 0x30]
01e7be55	MOV RSI,qword ptr [R13 + 0x8]
01e7be59	CALL qword ptr [0x0415a280]
01e7be5f	TEST EAX,EAX
01e7be61	JNZ 0x01e7be00
01e7be63	MOV EDI,dword ptr [RSP + 0x4]
01e7be67	CALL qword ptr [0x0415f4a0]
01e7be6d	TEST RAX,RAX
01e7be70	JNZ 0x01e7be00
01e7be72	MOV EDI,dword ptr [RSP + 0x4]
01e7be76	CALL qword ptr [0x0415f4a8]
01e7be7c	TEST RAX,RAX
01e7be7f	JNZ 0x01e7be00
01e7be85	JMP 0x01e7be8f
01e7be87	MOV dword ptr [RSP + 0x4],0x0
01e7be8f	CMP qword ptr [RSP + 0x58],0x0
01e7be95	JZ 0x01e7bea0
01e7be97	MOV RDI,RBP
01e7be9a	CALL qword ptr [0x0415a198]
01e7bea0	CMP dword ptr [RSP + 0x4],0x0
01e7bea5	MOV RCX,qword ptr [RSP + 0x20]
01e7beaa	JZ 0x01e7bd80
01e7beb0	CMP qword ptr [RSP + 0x48],0x0
01e7beb6	JZ 0x01e7bd80
01e7bebc	MOV RAX,qword ptr [RSP + 0x78]
01e7bec1	MOV RDX,qword ptr [RAX + RCX*0x8 + 0x8]
01e7bec6	MOV qword ptr [RSP + 0x88],RDX
01e7bece	MOV R12,qword ptr [RAX + RCX*0x8 + 0x10]
01e7bed3	MOV RAX,qword ptr [RSP + 0x70]
01e7bed8	MOV R13,qword ptr [RSP + 0x48]
01e7bedd	MOVZX R14D,word ptr [R13 + 0x1502]
01e7bee5	TEST R14,R14
01e7bee8	JZ 0x01e7bf8c
01e7beee	MOV qword ptr [RSP + 0x50],RAX
01e7bef3	MOV qword ptr [RSP + 0x80],R14
01e7befb	LEA EAX,[R14*0x8]
01e7bf03	LEA RAX,[RAX + RAX*0x2]
01e7bf07	MOV qword ptr [RSP + 0x20],RAX
01e7bf0c	XOR EBX,EBX
01e7bf0e	XOR EBP,EBP
01e7bf10	XOR R14D,R14D
01e7bf13	NOP dword ptr CS:[RAX + RAX*0x1]
01e7bf20	MOV RSI,qword ptr [R13 + RBP*0x1 + 0x1400]
01e7bf28	MOV RDX,qword ptr [R13 + RBP*0x1 + 0x1408]
01e7bf30	MOV R15,R12
01e7bf33	SUB R15,RDX
01e7bf36	CMOVC RDX,R12
01e7bf3a	MOV RDI,qword ptr [RSP + 0x88]
01e7bf42	CALL qword ptr [0x0415b110]
01e7bf48	CDQE
01e7bf4a	TEST EAX,EAX
01e7bf4c	CMOVNZ R15,RAX
01e7bf50	TEST R15,R15
01e7bf53	SETS CL
01e7bf56	SETG AL
01e7bf59	SUB AL,CL
01e7bf5b	CMP AL,0x1
01e7bf5d	JNZ 0x01e7bf80
01e7bf5f	INC R14
01e7bf62	ADD RBP,0x18
01e7bf66	ADD RBX,0x1d0
01e7bf6d	CMP qword ptr [RSP + 0x20],RBP
01e7bf72	JNZ 0x01e7bf20
01e7bf74	MOV R14,qword ptr [RSP + 0x80]
01e7bf7c	JMP 0x01e7bf87
01e7bf80	MOVZX EAX,AL
01e7bf83	TEST EAX,EAX
01e7bf85	JZ 0x01e7bfca
01e7bf87	MOV RAX,qword ptr [RSP + 0x50]
01e7bf8c	SUB RAX,0x1
01e7bf90	JC 0x01e7bd80
01e7bf96	MOV R13,qword ptr [R13 + R14*0x8 + 0x1508]
01e7bf9e	MOVZX R14D,word ptr [R13 + 0x1502]
01e7bfa6	TEST R14,R14
01e7bfa9	JNZ 0x01e7beee
01e7bfaf	JMP 0x01e7bf8c
01e7bfb1	MOV dword ptr [RSP + 0x4],0x0
01e7bfb9	CMP qword ptr [RSP + 0x58],0x0
01e7bfbf	JNZ 0x01e7be97
01e7bfc5	JMP 0x01e7bea0
01e7bfca	CMP byte ptr [R13 + RBX*0x1 + 0x1cc],0x0
01e7bfd3	JZ 0x01e7c008
01e7bfd5	MOV EBP,dword ptr [RSP + 0x4]
01e7bfd9	MOV EDI,EBP
01e7bfdb	CALL qword ptr [0x0415f4c0]
01e7bfe1	TEST RAX,RAX
01e7bfe4	MOV R12,qword ptr [RSP + 0x10]
01e7bfe9	MOV R15,qword ptr [RSP + 0x18]
01e7bfee	JZ 0x01e7c04c
01e7bff0	LEA RBX,[R15 + R15*0x4]
01e7bff4	MOV R14,qword ptr [RSP + 0x40]
01e7bff9	MOV qword ptr [R14 + RBX*0x8 + 0x18],RAX
01e7bffe	MOV EDI,EBP
01e7c000	CALL qword ptr [0x0415f4b8]
01e7c006	JMP 0x01e7c039
01e7c008	MOV EBP,dword ptr [RSP + 0x4]
01e7c00c	MOV EDI,EBP
01e7c00e	CALL qword ptr [0x0415f4d0]
01e7c014	TEST RAX,RAX
01e7c017	MOV R12,qword ptr [RSP + 0x10]
01e7c01c	MOV R15,qword ptr [RSP + 0x18]
01e7c021	JZ 0x01e7c06f
01e7c023	LEA RBX,[R15 + R15*0x4]
01e7c027	MOV R14,qword ptr [RSP + 0x40]
01e7c02c	MOV qword ptr [R14 + RBX*0x8 + 0x10],RAX
01e7c031	MOV EDI,EBP
01e7c033	CALL qword ptr [0x0415f4c8]
01e7c039	MOV qword ptr [R14 + RBX*0x8],RAX
01e7c03d	MOV qword ptr [R14 + RBX*0x8 + 0x8],RDX
01e7c042	MOV R14,qword ptr [RSP + 0x8]
01e7c047	JMP 0x01e7bda1
01e7c04c	MOV dword ptr [RSP + 0x58],EBP
01e7c050	LEA RAX,[RSP + 0x58]
01e7c055	MOV qword ptr [RSP + 0x28],RAX
01e7c05a	MOV RAX,qword ptr [0x0415abe8]
01e7c061	MOV qword ptr [RSP + 0x30],RAX
01e7c066	LEA RDI,[0x399b53]
01e7c06d	JMP 0x01e7c090
01e7c06f	MOV dword ptr [RSP + 0x58],EBP
01e7c073	LEA RAX,[RSP + 0x58]
01e7c078	MOV qword ptr [RSP + 0x28],RAX
01e7c07d	MOV RAX,qword ptr [0x0415abe8]
01e7c084	MOV qword ptr [RSP + 0x30],RAX
01e7c089	LEA RDI,[0x3e717a]
01e7c090	LEA RSI,[RSP + 0x28]
01e7c095	CALL qword ptr [0x0415deb8]
01e7c09b	MOV R14,qword ptr [RSP + 0x8]
01e7c0a0	JMP 0x01e7bda1
01e7c0a5	ADD RSP,0xa8
01e7c0ac	POP RBX
01e7c0ad	POP R12
01e7c0af	POP R13
01e7c0b1	POP R14
01e7c0b3	POP R15
01e7c0b5	POP RBP
01e7c0b6	RET
01e7c0b7	LEA RAX,[RSP + 0x30]
01e7c0bc	VMOVUPS XMM0,xmmword ptr [RAX]
01e7c0c0	VMOVAPS xmmword ptr [RSP + 0x90],XMM0
01e7c0c9	LEA RDI,[0x458be1]
01e7c0d0	LEA RCX,[0x4003638]
01e7c0d7	LEA R8,[0x4003ed0]
01e7c0de	LEA RDX,[RSP + 0x90]
01e7c0e6	MOV ESI,0x2b
01e7c0eb	CALL qword ptr [0x0415a318]
01e7c0f1	UD2
01e7c0f3	LEA RDI,[0x67d63c]
01e7c0fa	LEA RDX,[0x4003ee8]
01e7c101	MOV ESI,0x39
01e7c106	CALL qword ptr [0x0415a6f0]
01e7c10c	MOV RBX,RAX
01e7c10f	CMP qword ptr [RSP + 0x58],0x0
01e7c115	JZ 0x01e7c120
01e7c117	MOV RDI,RBP
01e7c11a	CALL qword ptr [0x0415a198]
01e7c120	MOV RDI,RBX
01e7c123	CALL 0x03fdfb90
