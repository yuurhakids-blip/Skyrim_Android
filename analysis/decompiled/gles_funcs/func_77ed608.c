uchar  [12] fcn.077ed608(float arg4,float arg5,int64_t arg1,int64_t arg2,int64_t arg3)

{
    int64_t iVar1;
    int64_t iVar2;
    uint in_d0;
    uint64_t uVar3;
    uchar auVar4 [12];
    
    uVar3 = CONCAT44(in_d0,arg4);
    if (arg2 < 0x14) {
        iVar1 = arg1 + (arg2 & 0xffffffffU) * 0x1c;
        if ((((((*(iVar1 + 0x908) == *arg3) && (*(iVar1 + 0x909) == *(arg3 + 1))) && (*(iVar1 + 0x90a) == *(arg3 + 2)))
             && ((*(iVar1 + 0x90b) == *(arg3 + 3) && (*(iVar1 + 0x90c) == *(arg3 + 4))))) &&
            ((*(iVar1 + 0x90d) == *(arg3 + 5) &&
             ((*(iVar1 + 0x90e) == *(arg3 + 6) && (*(iVar1 + 0x90f) == *(arg3 + 7))))))) &&
           ((*(iVar1 + 0x910) == *(arg3 + 8) && (*(iVar1 + 0x911) == *(arg3 + 9))))) {
            uVar3 = *(iVar1 + 0x914);
            arg5 = *(arg3 + 0xc);
            if (*(iVar1 + 0x914) == arg5) goto code_r0x077ed6f8;
        }
        uVar3 = *arg3;
        iVar2 = arg1 + (arg2 & 0xffffffffU) * 0x1c;
        *(iVar1 + 0x910) = *(arg3 + 8);
        *(iVar1 + 0x908) = uVar3;
        *(iVar2 + 0x920) = 0;
        *(iVar2 + 0x91c) = 1;
        *(arg1 + 0xc28) = 1;
    }
code_r0x077ed6f8:
    auVar4._8_4_ = arg5;
    auVar4._0_8_ = uVar3;
    return auVar4;
}

| ?== x86 `e asm.arch`  strcmp two strings

void 