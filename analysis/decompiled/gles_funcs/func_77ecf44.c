uint64_t fcn.077ecf44(int64_t arg1,int64_t arg2)

{
    int64_t iVar1;
    uint32_t uVar2;
    int64_t *piVar3;
    int iVar4;
    uint64_t in_x2;
    uint32_t uVar5;
    ulong in_x3;
    ulong in_x4;
    int64_t in_x5;
    uint64_t in_x6;
    uint uVar6;
    ulong in_x7;
    int iVar7;
    uint64_t uVar8;
    int *piVar9;
    uint64_t uVar10;
    int64_t iVar11;
    uint64_t uVar12;
    uint *puVar13;
    int *piVar14;
    int64_t *piVar15;
    int *piVar16;
    int64_t *piVar17;
    int64_t *piVar18;
    int *piVar19;
    int *piVar20;
    uchar auVar21 [16];
    
    uVar6 = in_x7;
    uVar5 = in_x3;
    iVar4 = arg2;
    uVar2 = iVar4 + 0xc0000000;
    if (uVar2 < 0xbfffffff) {
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar2) {
            return arg1;
        }
        piVar14 = *(arg1 + 0x8e8) + uVar2 * 0x2c;
    }
    else {
        if (iVar4 == 0) {
            return arg1;
        }
        if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg2 & 0xffffffffU)) {
            return arg1;
        }
        piVar14 = *(arg1 + 0x8b8) + (iVar4 - 1) * 0x2c;
    }
    if (piVar14 == NULL) {
        return arg1;
    }
    if (piVar14[8] == '\0') {
        return arg1;
    }
    iVar7 = *piVar14;
    if (*(arg1 + 0xb38) == iVar7) {
        *(arg1 + 0xb38) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb44) == iVar7) {
        *(arg1 + 0xb44) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb50) == iVar7) {
        *(arg1 + 0xb50) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb5c) == iVar7) {
        *(arg1 + 0xb5c) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb68) == iVar7) {
        *(arg1 + 0xb68) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb74) == iVar7) {
        *(arg1 + 0xb74) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb80) == iVar7) {
        *(arg1 + 0xb80) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb8c) == iVar7) {
        *(arg1 + 0xb8c) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xb98) == iVar7) {
        *(arg1 + 0xb98) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xba4) == iVar7) {
        *(arg1 + 0xba4) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbb0) == iVar7) {
        *(arg1 + 0xbb0) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbbc) == iVar7) {
        *(arg1 + 0xbbc) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbc8) == iVar7) {
        *(arg1 + 0xbc8) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbd4) == iVar7) {
        *(arg1 + 0xbd4) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbe0) == iVar7) {
        *(arg1 + 0xbe0) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbec) == iVar7) {
        *(arg1 + 0xbec) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xbf8) == iVar7) {
        *(arg1 + 0xbf8) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xc04) == iVar7) {
        *(arg1 + 0xc04) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xc10) == iVar7) {
        *(arg1 + 0xc10) = 0;
        iVar7 = *piVar14;
    }
    if (*(arg1 + 0xc1c) == iVar7) {
        *(arg1 + 0xc1c) = 0;
    }
    for (piVar18 = *(arg1 + 0x818); piVar18 != NULL; piVar18 = *piVar18) {
        uVar6 = in_x7;
        uVar5 = in_x3;
        if (piVar18[9] != 0) {
            piVar19 = piVar18[0xb];
            piVar16 = piVar18[0xc];
            uVar8 = piVar16 - piVar19 >> 2;
            if (uVar8 < 0x100) {
                if (piVar16 < piVar18[0xd]) {
                    *piVar16 = iVar4;
                    piVar18[0xc] = piVar16 + 1;
                }
                else {
                    uVar10 = piVar18[0xd] - piVar19;
                    uVar12 = uVar10 >> 1;
                    if (uVar12 <= uVar8 + 1) {
                        uVar12 = uVar8 + 1;
                    }
                    if (0x7ffffffffffffffb < uVar10) {
                        uVar12 = 0x3fffffffffffffff;
                    }
                    if (uVar12 >> 0x3e != 0) goto code_r0x077ed3c4;
                    iVar11 = /*_Znwm*/operator new(unsigned long)(uVar12 * 4);
                    piVar9 = iVar11 + (piVar16 - piVar19);
                    piVar20 = piVar9 + 1;
                    *piVar9 = iVar4;
                    if (piVar16 != piVar19) {
                        do {
                            piVar16 = piVar16 + -1;
                            piVar9 = piVar9 + -1;
                            *piVar9 = *piVar16;
                        } while (piVar16 != piVar19);
                        piVar16 = piVar18[0xb];
                    }
                    piVar18[0xb] = piVar9;
                    piVar18[0xc] = piVar20;
                    piVar18[0xd] = iVar11 + uVar12 * 4;
                    if (piVar16 != NULL) {
                        /*_ZdlPv*/operator delete(void*)(piVar16);
                    }
                    piVar18[0xc] = piVar20;
                }
            }
            else {
                *(piVar18 + 0xe) = 1;
            }
        }
        uVar6 = in_x7;
        uVar5 = in_x3;
    }
    uVar8 = 