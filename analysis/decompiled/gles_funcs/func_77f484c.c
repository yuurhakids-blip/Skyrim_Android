void fcn.077f484c(int64_t arg1,int64_t arg2)

{
    uint32_t uVar1;
    int iVar2;
    int *piVar3;
    int64_t iVar4;
    int *piVar5;
    
    iVar2 = arg2;
    uVar1 = iVar2 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) {
            return;
        }
        piVar3 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
    }
    else {
        if (iVar2 == 0) {
            return;
        }
        if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg2 & 0xffffffffU)) {
            return;
        }
        piVar3 = *(arg1 + 0x8b8) + (iVar2 - 1) * 0x2c;
    }
    if ((piVar3 != NULL) && (piVar3[8] != '\0')) {
        iVar4 = 0;
        piVar5 = arg1 + 0xb38;
        do {
            if (*piVar5 == *piVar3) {
                *piVar5 = -1;
                *(arg1 + 0x91c + iVar4) = 1;
                *(arg1 + 0xc28) = 1;
            }
            iVar4 = iVar4 + 0x1c;
            piVar5 = piVar5 + 3;
        } while (iVar4 != 0x230);
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings
| ?== x86 `e asm.arch`  strcmp two strings

void 