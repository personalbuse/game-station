01e7dbe0	PUSH RBP
01e7dbe1	PUSH R15
01e7dbe3	PUSH R14
01e7dbe5	PUSH R13
01e7dbe7	PUSH R12
01e7dbe9	PUSH RBX
01e7dbea	SUB RSP,0x88
01e7dbf1	MOV R14,RDX
01e7dbf4	CMP RDX,0x13
01e7dbf8	JBE 0x01e7dd64
01e7dbfe	MOV R12,RSI
01e7dc01	MOV RBX,RDI
01e7dc04	MOV EAX,dword ptr [RSI + 0x10]
01e7dc07	MOVBE dword ptr [RSP],EAX
01e7dc0c	MOV RAX,RSP
01e7dc0f	MOV qword ptr [RSP + 0x38],RAX
01e7dc14	MOV RBP,qword ptr [0x0415c408]
01e7dc1b	MOV qword ptr [RSP + 0x40],RBP
01e7dc20	LEA RSI,[0x3f1768]
01e7dc27	LEA R15,[RSP + 0x70]
01e7dc2c	LEA RDX,[RSP + 0x38]
01e7dc31	MOV RDI,R15
01e7dc34	CALL qword ptr [0x0415a4f8]
01e7dc3a	CMP R14,0x17
01e7dc3e	JBE 0x01e7dd7e
01e7dc44	MOV EAX,dword ptr [R12 + 0x14]
01e7dc49	MOVBE dword ptr [RSP + 0x20],EAX
01e7dc4f	LEA R13,[RSP + 0x20]
01e7dc54	MOV qword ptr [RSP],R13
01e7dc58	MOV qword ptr [RSP + 0x8],RBP
01e7dc5d	LEA RSI,[0x3f1768]
01e7dc64	LEA RDI,[RSP + 0x38]
01e7dc69	MOV RDX,RSP
01e7dc6c	CALL qword ptr [0x0415a4f8]
01e7dc72	VMOVUPS XMM0,xmmword ptr [RSP + 0x38]
01e7dc78	VMOVAPS xmmword ptr [RSP + 0x20],XMM0
01e7dc7e	MOV RAX,qword ptr [RSP + 0x48]
01e7dc83	MOV qword ptr [RSP + 0x30],RAX
01e7dc88	CMP R14,0x3f
01e7dc8c	JC 0x01e7dd9a
01e7dc92	ADD R12,0x3e
01e7dc96	MOV qword ptr [RSP + 0x68],R12
01e7dc9b	LEA RAX,[RSP + 0x68]
01e7dca0	MOV qword ptr [RSP],RAX
01e7dca4	LEA RAX,[0x21548f0]
01e7dcab	MOV qword ptr [RSP + 0x8],RAX
01e7dcb0	LEA RSI,[0x3f19e8]
01e7dcb7	LEA RDI,[RSP + 0x38]
01e7dcbc	MOV R14,RSP
01e7dcbf	MOV RDX,R14
01e7dcc2	CALL qword ptr [0x0415a4f8]
01e7dcc8	VMOVUPS XMM0,xmmword ptr [RSP + 0x38]
01e7dcce	VMOVAPS xmmword ptr [RSP],XMM0
01e7dcd3	MOV RAX,qword ptr [RSP + 0x48]
01e7dcd8	MOV qword ptr [RSP + 0x10],RAX
01e7dcdd	MOV qword ptr [RSP + 0x38],R15
01e7dce2	LEA RAX,[0x1e91960]
01e7dce9	MOV qword ptr [RSP + 0x40],RAX
01e7dcee	MOV qword ptr [RSP + 0x48],R13
01e7dcf3	MOV qword ptr [RSP + 0x50],RAX
01e7dcf8	MOV qword ptr [RSP + 0x58],R14
01e7dcfd	MOV qword ptr [RSP + 0x60],RAX
01e7dd02	LEA RSI,[0x399b74]
01e7dd09	LEA RDX,[RSP + 0x38]
01e7dd0e	MOV RDI,RBX
01e7dd11	CALL qword ptr [0x0415a4f8]
01e7dd17	CMP qword ptr [RSP],0x0
01e7dd1c	JZ 0x01e7dd29
01e7dd1e	MOV RDI,qword ptr [RSP + 0x8]
01e7dd23	CALL qword ptr [0x0415a198]
01e7dd29	CMP qword ptr [RSP + 0x20],0x0
01e7dd2f	JZ 0x01e7dd3c
01e7dd31	MOV RDI,qword ptr [RSP + 0x28]
01e7dd36	CALL qword ptr [0x0415a198]
01e7dd3c	CMP qword ptr [RSP + 0x70],0x0
01e7dd42	JZ 0x01e7dd4f
01e7dd44	MOV RDI,qword ptr [RSP + 0x78]
01e7dd49	CALL qword ptr [0x0415a198]
01e7dd4f	MOV RAX,RBX
01e7dd52	ADD RSP,0x88
01e7dd59	POP RBX
01e7dd5a	POP R12
01e7dd5c	POP R13
01e7dd5e	POP R14
01e7dd60	POP R15
01e7dd62	POP RBP
01e7dd63	RET
01e7dd64	LEA RCX,[0x4004038]
01e7dd6b	MOV EDI,0x10
01e7dd70	MOV ESI,0x14
01e7dd75	MOV RDX,R14
01e7dd78	CALL qword ptr [0x0415a1e0]
01e7dd7e	LEA RCX,[0x4004050]
01e7dd85	MOV EDI,0x14
01e7dd8a	MOV ESI,0x18
01e7dd8f	MOV RDX,R14
01e7dd92	CALL qword ptr [0x0415a1e0]
01e7dd98	JMP 0x01e7ddaf
01e7dd9a	LEA RDX,[0x4004068]
01e7dda1	MOV EDI,0x3e
01e7dda6	MOV RSI,R14
01e7dda9	CALL qword ptr [0x0415a238]
01e7ddaf	UD2
