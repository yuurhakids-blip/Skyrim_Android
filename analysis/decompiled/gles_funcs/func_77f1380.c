void fcn.077f1380(int64_t arg1,int64_t arg2)

{
    uint32_t uVar1;
    int iVar2;
    uint32_t uVar3;
    uint64_t uVar4;
    uint uVar5;
    int iVar6;
    int64_t iVar7;
    uint64_t uVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    uint *puVar11;
    uint64_t uVar12;
    uint *puVar13;
    int64_t *piVar14;
    uint64_t uVar15;
    int *piVar16;
    ushort uVar17;
    ulong uVar18;
    int64_t var_bp_18h;
    uint uStack_38;
    uchar uStack_31;
    int *piStack_18;
    
    iVar6 = arg2;
    uVar1 = iVar6 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar1) goto code_r0x077f1408;
        iVar7 = *(arg1 + 0xdd8) + uVar1 * 0x188;
        if (iVar7 == 0) goto code_r0x077f13d0;
code_r0x077f1424:
        iVar2 = 0;
        if (*(iVar7 + 4) != '\0') {
            iVar2 = iVar6;
        }
        *(arg1 + 0xdfc) = iVar2;
    }
    else if ((iVar6 == 0) || ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < (arg2 & 0xffffffffU))) {
code_r0x077f1408:
        *(arg1 + 0xdfc) = 0;
    }
    else {
        iVar7 = *(arg1 + 0xda8) + (iVar6 - 1) * 0x188;
        if (iVar7 != 0) goto code_r0x077f1424;
code_r0x077f13d0:
        *(arg1 + 0xdfc) = 0;
    }
    uVar3 = *(arg1 + 0xdfc);
    uVar1 = uVar3 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        if (uVar1 < (*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1) {
            piVar16 = *(arg1 + 0xdd8) + uVar1 * 0x188;
            if (piVar16 == NULL) {
                iVar6 = 0;
                goto code_r0x077feae4;
            }
            goto code_r0x077fea90;
        }
    }
    else if ((uVar3 != 0) && (uVar3 <= (*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1)) {
        piVar16 = *(arg1 + 0xda8) + (uVar3 - 1) * 0x188;
        iVar6 = 0;
        if (piVar16 == NULL) goto code_r0x077feae4;
code_r0x077fea90:
        if (piVar16[1] != '\0') {
            if (piVar16[0x5c] != '\0') {
                /*glUseProgram*/glUseProgram(0);
                *(arg1 + 0x668) = 0;
                uVar8 = *(*(arg1 + 0x830) + 0x68);
                if (uVar8 != 0) {
                    uVar1 = piVar16[0x5f];
                    uVar10 = uVar1;
                    uVar18 = CONCAT17(POPCOUNT(uVar8 >> 0x38),
                                      CONCAT16(POPCOUNT(uVar8 >> 0x30),
                                               CONCAT15(POPCOUNT(uVar8 >> 0x28),
                                                        CONCAT14(POPCOUNT(uVar8 >> 0x20),
                                                                 CONCAT13(POPCOUNT(uVar8 >> 0x18),
                                                                          CONCAT12(POPCOUNT(uVar8 >> 0x10),
                                                                                   CONCAT11(POPCOUNT(uVar8 >> 8),
                                                                                            POPCOUNT(uVar8))))))));
                    uVar17 = NEON_uaddlv(uVar18,1);
                    uVar9 = CONCAT62(uVar18 >> 0x10,uVar17) & 0xffffffff;
                    if (uVar9 < 2) {
                        uVar12 = uVar8 - 1U & uVar1;
                    }
                    else {
                        uVar12 = uVar10;
                        if (uVar8 <= uVar10) {
                            uVar12 = 0;
                            if (uVar8 != 0) {
                                uVar12 = uVar10 / uVar8;
                            }
                            uVar12 = uVar10 - uVar12 * uVar8;
                        }
                    }
                    piVar14 = *(*(*(arg1 + 0x830) + 0x60) + uVar12 * 8);
                    if ((piVar14 != NULL) && (piVar14 = *piVar14, piVar14 != NULL)) {
                        do {
                            uVar15 = piVar14[1];
                            if (uVar15 == uVar10) {
                                if (*(piVar14 + 2) == uVar1) {
                                    /*glBindProgramPipeline*/glBindProgramPipeline(*(piVar14 + 0x14));
                                    return;
                                }
                            }
                            else {
                                if (uVar9 < 2) {
                                    uVar15 = uVar15 & uVar8 - 1;
                                }
                                else if (uVar8 <= uVar15) {
                                    uVar4 = 0;
                                    if (uVar8 != 0) {
                                        uVar4 = uVar15 / uVar8;
                                    }
                                    uVar15 = uVar15 - uVar4 * uVar8;
                                }
                                if (uVar15 != uVar12) break;
                            }
                            piVar14 = *piVar14;
                        } while (piVar14 != NULL);
                    }
                }
                uStack_38 = 0;
                /*glGenProgramPipelines*/glGenProgramPipelines(1,&uStack_38);
                uVar3 = piVar16[0x5d];
                uVar1 = uVar3 + 0xc0000000;
                if (uVar1 < 0xbfffffff) {
                    puVar11 = *(arg1 + 0xdd8) + uVar1 * 0x188;
                    if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar1) {
                        puVar11 = NULL;
                    }
                }
                else if ((uVar3 == 0) || ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < uVar3)) {
                    puVar11 = NULL;
                }
                else {
                    puVar11 = *(arg1 + 0xda8) + (uVar3 - 1) * 0x188;
                }
                uVar3 = piVar16[0x5e];
                uVar1 = uVar3 + 0xc0000000;
                if (uVar1 < 0xbfffffff) {
                    puVar13 = *(arg1 + 0xdd8) + uVar1 * 0x188;
                    if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar1) {
                        puVar13 = NULL;
                    }
                }
                else if ((uVar3 == 0) || ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < uVar3)) {
                    puVar13 = NULL;
                }
                else {
                    puVar13 = *(arg1 + 0xda8) + (uVar3 - 1) * 0x188;
                }
                if (puVar11 != NULL) {
                    /*glUseProgramStages*/glUseProgramStages(uStack_38,1,*puVar11);
                }
                if (puVar13 != NULL) {
                    /*glUseProgramStages*/glUseProgramStages(uStack_38,2,*puVar13);
                }
                uVar5 = uStack_38;
                piStack_18 = piVar16 + 0x5f;
                iVar7 = func_0x077fed54(*(arg1 + 0x830) + 0x60,piVar16 + 0x5f,*0x79f5fd8,&piStack_18,&uStack_31);
                *(iVar7 + 0x14) = uVar5;
                /*glBindProgramPipeline*/glBindProgramPipeline(uStack_38);
                return;
            }
            iVar6 = *piVar16;
            goto code_r0x077feae4;
        }
    }
    iVar6 = 0;
code_r0x077feae4:
    if (iVar6 != *(arg1 + 0x668)) {
        /*glUseProgram*/glUseProgram(iVar6);
        *(arg1 + 0x668) = iVar6;
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 