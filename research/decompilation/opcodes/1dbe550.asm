01ebe550	MOVZX ECX,byte ptr [RDI + 0x4a941]
01ebe557	SHL ECX,0x8
01ebe55a	LEA RAX,[RCX + 0x24]
01ebe55e	MOV qword ptr [RDI + 0x4a940],RAX
01ebe565	MOV RAX,qword ptr [RDI + 0x4a938]
01ebe56c	TEST AL,0x2
01ebe56e	JNZ 0x01ebe5b0
01ebe570	MOV RDX,qword ptr [RDI + 0x48d90]
01ebe577	MOV qword ptr [RDI + 0x4a948],RDX
01ebe57e	MOVZX ESI,byte ptr [RDI + 0x48d88]
01ebe585	CMP ESI,0x8
01ebe588	JA 0x01ebe5b0
01ebe58a	MOV R8D,0x118
01ebe590	BT R8D,ESI
01ebe594	JNC 0x01ebe5b0
01ebe596	MOV ESI,0x80000024
01ebe59b	OR RCX,RSI
01ebe59e	MOV qword ptr [RDI + 0x4a940],RCX
01ebe5a5	ADD RDX,-0x4
01ebe5a9	MOV qword ptr [RDI + 0x4a948],RDX
01ebe5b0	MOV RCX,RAX
01ebe5b3	OR RCX,0x2
01ebe5b7	MOV qword ptr [RDI + 0x4a938],RCX
01ebe5be	TEST EAX,0x400000
01ebe5c3	MOV RAX,-0x7ffffe80
01ebe5ca	MOV RCX,-0x403ffc80
01ebe5d1	CMOVZ RCX,RAX
01ebe5d5	MOV qword ptr [RDI + 0x48d90],RCX
01ebe5dc	MOV byte ptr [RDI + 0x48d88],0x6
01ebe5e3	ADD qword ptr [RDI + 0x4a920],0x2
01ebe5eb	RET
