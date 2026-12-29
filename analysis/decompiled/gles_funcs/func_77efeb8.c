int64_t fcn.077efeb8(int64_t arg1,int64_t arg2)

{
    ulong *puVar1;
    uint32_t uVar2;
    uint64_t uVar3;
    int64_t iVar4;
    int iVar5;
    uint64_t uVar6;
    int *piVar7;
    uint64_t uVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    int64_t *piVar11;
    uint64_t uVar12;
    int *piVar13;
    int *piVar14;
    int64_t iVar15;
    int *piVar16;
    ushort uVar17;
    ulong uVar18;
    int64_t aiStack_68 [3];
    
    iVar5 = arg2;
    uVar2 = iVar5 + 0xc0000000;
    if (uVar2 < 0xbfffffff) {
        if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar2) {
            return arg1;
        }
        piVar13 = *(arg1 + 0xdd8) + uVar2 * 0x188;
    }
    else {
        if (iVar5 == 0) {
            return arg1;
        }
        if ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < (arg2 & 0xffffffffU)) {
            return arg1;
        }
        piVar13 = *(arg1 + 0xda8) + (iVar5 - 1) * 0x188;
    }
    if ((piVar13 != NULL) && (piVar13[1] != '\0')) {
        if (piVar13[0x5c] == '\0') {
            iVar5 = *piVar13;
            arg2 = arg2 & 0xffffffff;
            if (iVar5 == *(arg1 + 0x668)) {
                *(arg1 + 0x668) = 0xffffffff;
                iVar5 = *piVar13;
            }
            /*glDeleteProgram*/glDeleteProgram(iVar5);
        }
        else {
            uVar6 = *(*(arg1 + 0x830) + 0x68);
            if (uVar6 != 0) {
                uVar2 = piVar13[0x5f];
                uVar8 = uVar2;
                uVar18 = CONCAT17(POPCOUNT(uVar6 >> 0x38),
                                  CONCAT16(POPCOUNT(uVar6 >> 0x30),
                                           CONCAT15(POPCOUNT(uVar6 >> 0x28),
                                                    CONCAT14(POPCOUNT(uVar6 >> 0x20),
                                                             CONCAT13(POPCOUNT(uVar6 >> 0x18),
                                                                      CONCAT12(POPCOUNT(uVar6 >> 0x10),
                                                                               CONCAT11(POPCOUNT(uVar6 >> 8),
                                                                                        POPCOUNT(uVar6))))))));
                uVar17 = NEON_uaddlv(uVar18,1);
                uVar9 = CONCAT62(uVar18 >> 0x10,uVar17) & 0xffffffff;
                if (uVar9 < 2) {
                    uVar10 = uVar6 - 1U & uVar2;
                }
                else {
                    uVar10 = uVar8;
                    if (uVar6 <= uVar8) {
                        uVar10 = 0;
                        if (uVar6 != 0) {
                            uVar10 = uVar8 / uVar6;
                        }
                        uVar10 = uVar8 - uVar10 * uVar6;
                    }
                }
                piVar11 = *(*(*(arg1 + 0x830) + 0x60) + uVar10 * 8);
                if ((piVar11 != NULL) && (piVar11 = *piVar11, piVar11 != NULL)) {
                    do {
                        uVar12 = piVar11[1];
                        if (uVar12 == uVar8) {
                            if (*(piVar11 + 2) == uVar2) {
                                arg2 = arg2 & 0xffffffff;
                                /*glDeleteProgramPipelines*/glDeleteProgramPipelines(1,piVar11 + 0x14);
                                func_0x07791348(aiStack_68,*(arg1 + 0x830) + 0x60,piVar11);
                                iVar15 = aiStack_68[0];
                                aiStack_68[0] = 0;
                                if (iVar15 != 0) {
                                    /*_ZdlPv*/operator delete(void*)();
                                }
                                break;
                            }
                        }
                        else {
                            if (uVar9 < 2) {
                                uVar12 = uVar12 & uVar6 - 1;
                            }
                            else if (uVar6 <= uVar12) {
                                uVar3 = 0;
                                if (uVar6 != 0) {
                                    uVar3 = uVar12 / uVar6;
                                }
                                uVar12 = uVar12 - uVar3 * uVar6;
                            }
                            if (uVar12 != uVar10) break;
                        }
                        piVar11 = *piVar11;
                    } while (piVar11 != NULL);
                }
            }
        }
        *(piVar13 + 1) = 0;
        iVar5 = arg2;
        if (((iVar5 != 0) && (*(arg1 + 0xdf0) == '\0')) &&
           ((arg2 & 0xffffffffU) <= (*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1)) {
            piVar13 = *(arg1 + 0xdc8);
            if (piVar13 < *(arg1 + 0xdd0)) {
                piVar16 = piVar13 + 1;
                *piVar13 = iVar5 + -1;
            }
            else {
                puVar1 = arg1 + 0xdc0;
                piVar14 = *puVar1;
                iVar15 = piVar13 - piVar14 >> 2;
                uVar6 = iVar15 + 1;
                if (uVar6 >> 0x3e != 0) {
                    func_0x07792048(puVar1);
code_r0x077f01f8:
                    iVar15 = func_0x07791748();
                    uVar2 = 0;
                    if (*(iVar15 + 0x2e9) != '\0') {
                        uVar2 = *(iVar15 + 0x2ec);
                    }
                    return uVar2;
                }
                uVar8 = *(arg1 + 0xdd0) - piVar14;
                uVar9 = uVar8 >> 1;
                if (uVar9 <= uVar6) {
                    uVar9 = uVar6;
                }
                if (0x7ffffffffffffffb < uVar8) {
                    uVar9 = 0x3fffffffffffffff;
                }
                if (uVar9 == 0) {
                    iVar4 = 0;
                }
                else {
                    if (uVar9 >> 0x3e != 0) goto code_r0x077f01f8;
                    iVar4 = /*_Znwm*/operator new(unsigned long)(uVar9 << 2);
                }
                piVar7 = iVar4 + iVar15 * 4;
                piVar16 = piVar7 + 1;
                *piVar7 = iVar5 + -1;
                if (piVar13 != piVar14) {
                    do {
                        piVar13 = piVar13 + -1;
                        piVar7 = piVar7 + -1;
                        *piVar7 = *piVar13;
                    } while (piVar13 != piVar14);
                    piVar13 = *puVar1;
                }
                *(arg1 + 0xdc0) = piVar7;
                *(arg1 + 0xdc8) = piVar16;
                *(arg1 + 0xdd0) = iVar4 + uVar9 * 4;
                if (piVar13 != NULL) {
                    /*_ZdlPv*/operator delete(void*)(piVar13);
                }
            }
            *(arg1 + 0xdc8) = piVar16;
        }
        if (*(arg1 + 0xdfc) == iVar5) {
            *(arg1 + 0xdfc) = 0;
        }
    }
    return arg1;
}

| ?== x86 `e asm.arch`  strcmp two strings

int64_t 