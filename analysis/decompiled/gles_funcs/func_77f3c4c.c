void fcn.077f3c4c(int64_t arg1,int64_t arg2,int64_t arg3)

{
    ulong *puVar1;
    uint64_t uVar2;
    char cVar3;
    int64_t iVar4;
    uint32_t uVar5;
    int *piVar6;
    uint64_t uVar7;
    uint64_t uVar8;
    int *piVar9;
    int *piVar10;
    uint64_t uVar11;
    int64_t iVar12;
    uint *puVar13;
    int64_t iVar14;
    int *piVar15;
    int *piVar16;
    uchar auVar17 [12];
    int iStack_68;
    int iStack_64;
    int32_t var_bp_8h;
    int32_t var_4h;
    
    iVar14 = *(arg1 + 0x6d0);
    if (*(arg1 + 0x6d8) != iVar14) {
        uVar11 = 0;
        puVar1 = arg1 + 0x6e8;
        do {
            puVar13 = iVar14 + uVar11 * 0xc;
            iStack_64 = 0;
            piVar15 = puVar13 + 1;
            if (*piVar15 != 0) {
                iStack_68 = 0;
                /*glGetQueryObjectuiv*/glGetQueryObjectuiv(*piVar15,0x8867,&iStack_68);
                if (iStack_68 == 0) {
                    if (uVar11 == 0) {
                        return;
                    }
                    break;
                }
                piVar6 = &iStack_64;
                /*glGetQueryObjectuiv*/glGetQueryObjectuiv(*piVar15,0x8866);
                piVar10 = *(arg1 + 0x6f0);
                if (piVar10 < *(arg1 + 0x6f8)) {
                    *piVar10 = *piVar15;
                    *(arg1 + 0x6f0) = piVar10 + 1;
                }
                else {
                    piVar9 = *puVar1;
                    iVar12 = piVar10 - piVar9 >> 2;
                    uVar2 = iVar12 + 1;
                    if (uVar2 >> 0x3e != 0) {
                        func_0x07792048(puVar1);
code_r0x077f3e6c:
                        auVar17 = func_0x07791748();
                        uVar5 = auVar17._8_4_;
                        iVar14 = auVar17._0_8_;
                        if (uVar5 < 2) {
                            uVar5 = 1;
                        }
                        iVar12 = 0;
                        *(iVar14 + 0x4298) = 0;
                        *(iVar14 + 0x4284) = uVar5;
                        do {
                            if (piVar6 == NULL) {
                                *(iVar14 + 0x4288 + iVar12) = 0;
                            }
                            else {
                                cVar3 = *(piVar6 + iVar12);
                                *(iVar14 + 0x4288 + iVar12) = cVar3;
                                if (cVar3 != '\0') {
                                    *(iVar14 + 0x4298) = 1;
                                }
                            }
                            iVar12 = iVar12 + 1;
                        } while (iVar12 != 0x10);
                        return;
                    }
                    uVar7 = *(arg1 + 0x6f8) - piVar9;
                    uVar8 = uVar7 >> 1;
                    if (uVar8 <= uVar2) {
                        uVar8 = uVar2;
                    }
                    if (0x7ffffffffffffffb < uVar7) {
                        uVar8 = 0x3fffffffffffffff;
                    }
                    if (uVar8 == 0) {
                        iVar4 = 0;
                    }
                    else {
                        if (uVar8 >> 0x3e != 0) goto code_r0x077f3e6c;
                        iVar4 = /*_Znwm*/operator new(unsigned long)(uVar8 << 2);
                    }
                    piVar6 = iVar4 + iVar12 * 4;
                    piVar16 = piVar6 + 1;
                    *piVar6 = *piVar15;
                    if (piVar10 != piVar9) {
                        do {
                            piVar10 = piVar10 + -1;
                            piVar6 = piVar6 + -1;
                            *piVar6 = *piVar10;
                        } while (piVar10 != piVar9);
                        piVar10 = *puVar1;
                    }
                    *(arg1 + 0x6e8) = piVar6;
                    *(arg1 + 0x6f0) = piVar16;
                    *(arg1 + 0x6f8) = iVar4 + uVar8 * 4;
                    if (piVar10 != NULL) {
                        /*_ZdlPv*/operator delete(void*)(piVar10);
                    }
                    *(arg1 + 0x6f0) = piVar16;
                }
            }
            (*arg2)(arg3,*puVar13,iStack_64 != 0 || *(iVar14 + uVar11 * 0xc + 8) != '\0');
            iVar14 = *(arg1 + 0x6d0);
            uVar11 = uVar11 + 1;
        } while (uVar11 < (*(arg1 + 0x6d8) - iVar14 >> 2) * -0x5555555555555555);
        if (uVar11 * 0xc != 0) {
            iVar4 = *(arg1 + 0x6d0);
            iVar14 = iVar4 + uVar11 * 0xc;
            iVar12 = *(arg1 + 0x6d8) - iVar14;
            if (iVar12 != 0) {
                func_0x078495d0(iVar4,iVar14,iVar12);
            }
            *(arg1 + 0x6d8) = iVar4 + iVar12;
        }
    }
    return;
}



void 