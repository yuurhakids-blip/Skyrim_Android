void fcn.077f30a8(int64_t arg1,int64_t arg2)

{
    uint32_t uVar1;
    bool bVar2;
    bool bVar3;
    int iVar4;
    int iVar5;
    uint32_t uVar6;
    uint32_t uVar7;
    uint64_t uVar8;
    uint64_t uVar9;
    uint uVar10;
    int64_t iVar11;
    ulong uStack_50;
    ulong uStack_48;
    uint auStack_38 [6];
    int64_t var_18h;
    
    uVar6 = arg2;
    if (uVar6 == 0) {
        return;
    }
    func_0x077f9c88();
    uVar8 = 0;
    if (((arg2 & 1U) != 0) && (*(arg1 + 0x7c4) != 0)) {
        uVar8 = 1;
        auStack_38[0] = 0x8ce0;
    }
    uVar7 = uVar8;
    uVar9 = uVar8;
    if (((uVar6 >> 1 & 1) != 0) && (*(arg1 + 2000) != 0)) {
        auStack_38[uVar8] = 0x8ce1;
        uVar8 = uVar7 + 1;
        uVar9 = uVar7 | 2;
    }
    if (((uVar6 >> 2 & 1) != 0) && (*(arg1 + 0x7dc) != 0)) {
        auStack_38[uVar8] = 0x8ce2;
        uVar9 = uVar9 | 4;
        uVar8 = uVar8 + 1;
    }
    if (((uVar6 >> 3 & 1) != 0) && (*(arg1 + 0x7e8) != 0)) {
        auStack_38[uVar8] = 0x8ce3;
        uVar9 = uVar9 | 8;
        uVar8 = uVar8 + 1;
    }
    uVar7 = *(arg1 + 0x7f4);
    iVar4 = uVar8;
    if (uVar7 == 0xffffffff) {
        bVar3 = true;
        goto code_r0x077f3218;
    }
    if (uVar7 != 0) {
        uVar1 = uVar7 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) goto code_r0x077f3214;
            iVar11 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
code_r0x077f31f8:
            bVar3 = false;
            if (iVar11 != 0) {
                if (*(iVar11 + 0x20) == '\0') goto code_r0x077f3214;
                bVar3 = *(iVar11 + 9) == '\x1a';
            }
        }
        else {
            if (uVar7 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar11 = *(arg1 + 0x8b8) + uVar7 * 0x2c + -0x2c;
                goto code_r0x077f31f8;
            }
code_r0x077f3214:
            bVar3 = false;
        }
code_r0x077f3218:
        bVar2 = false;
        if ((arg2 & 0x20U) == 0) {
            bVar2 = bVar3;
        }
        if (((*0x8b01098 & 1) == 0) && (iVar5 = func_0x0784ae40(0x8b01098), iVar5 != 0)) {
            iVar11 = /*getenv@LIBC*/getenv(0x438f1);
            *0x8b01090 = iVar11 != 0;
            func_0x0784ae50(0x8b01098);
        }
        if (((*0x8b010a8 & 1) == 0) && (iVar5 = func_0x0784ae40(0x8b010a8), iVar5 != 0)) {
            iVar11 = /*getenv@LIBC*/getenv(0x2ea02);
            *0x8b010a0 = iVar11 != 0;
            func_0x0784ae50(0x8b010a8);
        }
        if ((arg2 & 0x10U) == 0) {
            bVar2 = true;
        }
        if (!bVar2) {
            uVar10 = 0x821a;
            if (!bVar3) {
                uVar10 = 0x8d00;
            }
            auStack_38[uVar8] = uVar10;
            uVar9 = uVar9 | 0x30;
            uVar8 = iVar4 + 1;
            goto code_r0x077f32d8;
        }
        uVar6 = uVar6 & 0x30;
        if (((arg2 & 0x30U) != 0) && (*0x8b01090 != '\0')) {
            uVar10 = 0x8d20;
            if ((arg2 & 0x10U) != 0) {
                uVar10 = 0x8d00;
            }
            auStack_38[uVar8] = uVar10;
            uVar8 = iVar4 + 1;
            if (*0x8b010a0 != '\0') {
                uVar6 = 0x30;
            }
            uVar9 = uVar6 | uVar9;
            goto code_r0x077f32d8;
        }
        if ((arg2 & 0x30U) != 0) {
            *(arg1 + 0x238) = *(arg1 + 0x238) + 1;
        }
    }
    if (iVar4 == 0) {
        return;
    }
code_r0x077f32d8:
    *(arg1 + 0x234) = *(arg1 + 0x234) + uVar8;
    if (((*0x8b010b8 & 1) == 0) && (iVar4 = func_0x0784ae40(0x8b010b8), iVar4 != 0)) {
        iVar11 = /*getenv@LIBC*/getenv(0x49dc4,uVar9);
        if (iVar11 == 0) {
            iVar11 = /*getenv@LIBC*/getenv(0x2ea02);
            *0x8b010b0 = iVar11 != 0;
        }
        else {
            *0x8b010b0 = true;
        }
        func_0x0784ae50(0x8b010b8);
    }
    if (*0x8b010b0 == '\0') {
        /*glInvalidateFramebuffer*/glInvalidateFramebuffer(0x8d40,uVar8,auStack_38);
    }
    else {
        uStack_48 = *0x24d68;
        uStack_50 = *0x24d60;
        func_0x077f3454(0x3dfbe76d,arg1,uVar9,&uStack_50,0x5a);
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings

void 