int64_t fcn.077f3ec4(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                    int64_t arg8)

{
    uint32_t uVar1;
    int64_t iVar2;
    int iVar3;
    uint *puVar4;
    
    iVar3 = arg2;
    uVar1 = iVar3 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) {
            return 0;
        }
        puVar4 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
    }
    else {
        if (iVar3 == 0) {
            return 0;
        }
        if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg2 & 0xffffffffU)) {
            return 0;
        }
        puVar4 = *(arg1 + 0x8b8) + (iVar3 - 1) * 0x2c;
    }
    if (puVar4 == NULL) {
        return 0;
    }
    if (arg6 == 0) {
        return 0;
    }
    if (*(puVar4 + 8) == '\0') {
        return 0;
    }
    if (arg4 < puVar4[6]) {
        iVar2 = func_0x078028bc(arg1,iVar3,puVar4,arg3 & 0xffffffff,arg4 & 0xffffffff,arg5,arg6,arg7 & 0xffffffff
                                ,arg8);
        *(iVar2 + 0xc) = *puVar4;
        return iVar2;
    }
    return 0;
}

| ?== x86 `e asm.arch`  strcmp two strings

int64_t 