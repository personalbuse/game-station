01ebe690	MOVZX ECX,byte ptr [RDI + 0x4a941]
01ebe697	SHL ECX,0x8
01ebe69a	LEA RAX,[RCX + 0x28]
01ebe69e	MOV qword ptr [RDI + 0x4a940],RAX
01ebe6a5	MOV RAX,qword ptr [RDI + 0x4a938]
01ebe6ac	TEST AL,0x2
01ebe6ae	JNZ 0x01ebe6f0
01ebe6b0	MOV RDX,qword ptr [RDI + 0x48d90]
01ebe6b7	MOV qword ptr [RDI + 0x4a948],RDX
01ebe6be	MOVZX ESI,byte ptr [RDI + 0x48d88]
01ebe6c5	CMP ESI,0x8
01ebe6c8	JA 0x01ebe6f0
01ebe6ca	MOV R8D,0x118
01ebe6d0	BT R8D,ESI
01ebe6d4	JNC 0x01ebe6f0
01ebe6d6	MOV ESI,0x80000028
01ebe6db	OR RCX,RSI
01ebe6de	MOV qword ptr [RDI + 0x4a940],RCX
01ebe6e5	ADD RDX,-0x4
01ebe6e9	MOV qword ptr [RDI + 0x4a948],RDX
01ebe6f0	MOV RCX,RAX
01ebe6f3	OR RCX,0x2
01ebe6f7	MOV qword ptr [RDI + 0x4a938],RCX
01ebe6fe	TEST EAX,0x400000
01ebe703	MOV RAX,-0x7ffffe80
01ebe70a	MOV RCX,-0x403ffc80
01ebe711	CMOVZ RCX,RAX
01ebe715	MOV qword ptr [RDI + 0x48d90],RCX
01ebe71c	MOV byte ptr [RDI + 0x48d88],0x6
01ebe723	ADD qword ptr [RDI + 0x4a920],0x2
01ebe72b	RET
