void fcn.077eba34(int64_t arg1)

{
    int *piVar1;
    uint32_t uVar2;
    int iVar3;
    uchar uVar4;
    uint8_t uVar5;
    bool bVar6;
    int64_t *piVar7;
    uint64_t uVar8;
    int64_t iVar9;
    int64_t iVar10;
    ulong uVar11;
    int64_t iVar12;
    int64_t *piVar13;
    int64_t iVar14;
    uint64_t uVar15;
    uint *puVar16;
    ulong *puVar17;
    int64_t iVar18;
    int *piVar19;
    int64_t *piVar20;
    uint64_t uVar21;
    int *piVar22;
    int64_t *piVar23;
    uint *puVar24;
    int *piVar25;
    uint64_t uVar26;
    int64_t *piVar27;
    int64_t *piVar28;
    int64_t iVar29;
    int *piVar30;
    uint *puVar31;
    uint *puVar32;
    uint8_t *puVar33;
    uint *puVar34;
    int64_t *piVar35;
    int64_t iVar36;
    float8 fVar37;
    ulong uVar38;
    ulong uVar39;
    ulong uVar40;
    float8 fVar41;
    float8 fVar42;
    float8 fVar43;
    float8 fVar44;
    int64_t iStack_b8;
    int64_t iStack_b0;
    int64_t iStack_a8;
    uint64_t uStack_a0;
    uint64_t uStack_98;
    uint64_t uStack_90;
    int iStack_84;
    int64_t var_24h;
    
    if (*(arg1 + 0x248) == '\0') {
        return;
    }
    *(arg1 + 0x24a) = 1;
    *(arg1 + 0x250) = *(arg1 + 0x830);
    piVar7 = func_0x077f648c();
    if (*piVar7 != 0) {
        /*glEndQuery*/glEndQuery(0x88bf);
        piVar22 = piVar7[9];
        iVar14 = *piVar7;
        iVar36 = piVar7[1];
        iVar9 = piVar7[2];
        iVar10 = piVar7[3];
        iVar29 = piVar7[4];
        uVar4 = *(piVar7 + 0x14);
        if (piVar22 < piVar7[10]) {
            *piVar22 = iVar14;
            *(piVar22 + 2) = iVar36;
            piVar22[4] = iVar9;
            piVar22[5] = iVar10;
            *(piVar22 + 6) = iVar29;
            piVar30 = piVar22 + 10;
            *(piVar22 + 8) = uVar4;
        }
        else {
            piVar25 = piVar7[8];
            iVar18 = piVar22 - piVar25 >> 3;
            uVar8 = iVar18 * -0x3333333333333333 + 1;
            if (0x666666666666666 < uVar8) goto code_r0x077f63b4;
            iVar12 = piVar7[10] - piVar25 >> 3;
            uVar26 = iVar12 * -0x6666666666666666;
            if (uVar26 <= uVar8) {
                uVar26 = uVar8;
            }
            if (0x333333333333332 < iVar12 * -0x3333333333333333) {
                uVar26 = 0x666666666666666;
            }
            if (uVar26 == 0) {
                iVar12 = 0;
            }
            else {
                if (0x666666666666666 < uVar26) goto code_r0x077f63ac;
                iVar12 = /*_Znwm*/operator new(unsigned long)(uVar26 * 0x28);
            }
            piVar19 = iVar12 + iVar18 * 8;
            *(piVar19 + 6) = iVar29;
            piVar30 = piVar19 + 10;
            *piVar19 = iVar14;
            *(piVar19 + 2) = iVar36;
            piVar19[4] = iVar9;
            piVar19[5] = iVar10;
            *(piVar19 + 8) = uVar4;
            if (piVar22 != piVar25) {
                do {
                    piVar1 = piVar22 + -2;
                    uVar38 = *(piVar22 + -4);
                    uVar11 = *(piVar22 + -6);
                    uVar40 = *(piVar22 + -8);
                    uVar39 = *(piVar22 + -10);
                    piVar22 = piVar22 + -10;
                    *(piVar19 + -2) = *piVar1;
                    *(piVar19 + -4) = uVar38;
                    *(piVar19 + -6) = uVar11;
                    *(piVar19 + -8) = uVar40;
                    *(piVar19 + -10) = uVar39;
                    piVar19 = piVar19 + -10;
                } while (piVar22 != piVar25);
                piVar22 = piVar7[8];
            }
            piVar7[8] = piVar19;
            piVar7[9] = piVar30;
            piVar7[10] = iVar12 + uVar26 * 0x28;
            if (piVar22 != NULL) {
                /*_ZdlPv*/operator delete(void*)(piVar22);
            }
        }
        piVar7[9] = piVar30;
        *piVar7 = 0;
    }
    piVar28 = piVar7[0xc];
    if (piVar28 < piVar7[0xd]) {
        *piVar28 = 0;
        piVar28[1] = 0;
        piVar27 = piVar28 + 3;
        piVar28[2] = 0;
        *piVar28 = piVar7[8];
        piVar28[1] = piVar7[9];
        piVar28[2] = piVar7[10];
        piVar7[8] = 0;
        piVar7[9] = 0;
        piVar7[10] = 0;
code_r0x077f5c9c:
        piVar28 = piVar7[0xb];
        piVar7[0xc] = piVar27;
        piVar7[9] = piVar7[8];
        if (piVar28 != piVar27) {
            do {
                if (((piVar27 - piVar28 >> 3) * -0x5555555555555555 < 4) && (*piVar28 != piVar28[1])) {
                    uStack_a0 = uStack_a0 & 0xffffffff00000000;
                    /*glGetQueryObjectuiv*/glGetQueryObjectuiv(*(piVar28[1] + -0x28),0x8867,&uStack_a0);
                    if (uStack_a0 == 0) break;
                }
                iStack_84 = 0;
                func_0x0784af20(0x8fbb,&iStack_84);
                uStack_a0 = 0;
                uStack_98 = 0;
                bVar6 = iStack_84 != 0;
                uStack_90 = 0;
                if (piVar28[1] - *piVar28 == 0) {
                    uVar8 = 0;
                    if (iStack_84 != 0) goto code_r0x077f5ee0;
code_r0x077f5ff8:
                    iVar9 = 0;
code_r0x077f5ffc:
                    *(arg1 + 0x298) = *(arg1 + 0x298) + iVar9;
                    *(arg1 + 0x264) = *(arg1 + 0x264) + 1;
                }
                else {
                    iVar14 = piVar28[1] - *piVar28 >> 3;
                    if (iVar14 * -0x3333333333333333 >> 0x3d != 0) {
code_r0x077f639c:
                        func_0x07792048(&uStack_a0);
                        goto code_r0x077f63a4;
                    }
                    iVar14 = iVar14 * 0x6666666666666668;
                    uVar8 = /*_Znwm*/operator new(unsigned long)(iVar14);
                    uVar26 = uVar8 + iVar14;
                    uStack_a0 = uVar8;
                    uStack_90 = uVar26;
                    func_0x078497a0(uVar8,0,iVar14);
                    iVar14 = *piVar28;
                    uStack_98 = uVar26;
                    if (piVar28[1] == iVar14) {
                        iVar9 = iVar14;
                    }
                    else {
                        uVar26 = 0;
                        do {
                            (**(arg1 + 0x2a0))(*(iVar14 + uVar26 * 0x28),0x8866,uVar8 + uVar26 * 8);
                            puVar32 = *piVar28 + uVar26 * 0x28;
                            puVar24 = piVar7[6];
                            if (puVar24 < piVar7[7]) {
                                puVar31 = puVar24 + 1;
                                *puVar24 = *puVar32;
                            }
                            else {
                                puVar34 = piVar7[5];
                                iVar14 = puVar24 - puVar34 >> 2;
                                uVar8 = iVar14 + 1;
                                if (uVar8 >> 0x3e != 0) {
                                    func_0x07792048(piVar7 + 5);
code_r0x077f6398:
                                    func_0x07791748();
                                    goto code_r0x077f639c;
                                }
                                uVar15 = piVar7[7] - puVar34;
                                uVar21 = uVar15 >> 1;
                                if (uVar21 <= uVar8) {
                                    uVar21 = uVar8;
                                }
                                if (0x7ffffffffffffffb < uVar15) {
                                    uVar21 = 0x3fffffffffffffff;
                                }
                                if (uVar21 == 0) {
                                    iVar9 = 0;
                                }
                                else {
                                    if (uVar21 >> 0x3e != 0) goto code_r0x077f6398;
                                    iVar9 = /*_Znwm*/operator new(unsigned long)(uVar21 << 2);
                                }
                                puVar16 = iVar9 + iVar14 * 4;
                                puVar31 = puVar16 + 1;
                                *puVar16 = *puVar32;
                                if (puVar24 != puVar34) {
                                    do {
                                        puVar24 = puVar24 + -1;
                                        puVar16 = puVar16 + -1;
                                        *puVar16 = *puVar24;
                                    } while (puVar24 != puVar34);
                                    puVar24 = piVar7[5];
                                }
                                piVar7[5] = puVar16;
                                piVar7[6] = puVar31;
                                piVar7[7] = iVar9 + uVar21 * 4;
                                if (puVar24 != NULL) {
                                    /*_ZdlPv*/operator delete(void*)(puVar24);
                                }
                            }
                            piVar7[6] = puVar31;
                            iVar14 = *piVar28;
                            iVar9 = uVar26 * 8;
                            uVar26 = uVar26 + 1;
                            bVar6 = 1000000000 < *(uStack_a0 + iVar9) | bVar6;
                            iVar9 = piVar28[1];
                            uVar8 = uStack_a0;
                        } while (uVar26 < (piVar28[1] - iVar14 >> 3) * -0x3333333333333333);
                    }
                    if (!bVar6) {
                        if (iVar9 == iVar14) goto code_r0x077f5ff8;
                        iVar10 = 0;
                        iVar9 = 0;
                        uVar26 = 0;
                        do {
                            piVar27 = func_0x077f6ba8(arg1 + 0x270,iVar14 + iVar10 + 8);
                            puVar33 = piVar27 + 3;
                            uVar21 = *puVar33 >> 1;
                            if ((*puVar33 & 1) != 0) {
                                uVar21 = piVar27[4];
                            }
                            if (uVar21 == 0) {
                                func_0x077f68e8(&iStack_b8,arg1,*(*piVar28 + iVar10 + 8));
                                if ((*puVar33 & 1) != 0) {
                                    /*_ZdlPv*/operator delete(void*)(piVar27[5]);
                                }
                                piVar27[4] = iStack_b0;
                                *puVar33 = iStack_b8;
                                piVar27[5] = iStack_a8;
                            }
                            iVar29 = uVar26 * 8;
                            uVar26 = uVar26 + 1;
                            *piVar27 = *piVar27 + *(uVar8 + iVar29);
                            *(piVar27 + 2) = piVar27[2] + *(*piVar28 + iVar10 + 0x14);
                            piVar27[1] = piVar27[1] + *(*piVar28 + iVar10 + 0x18);
                            iVar14 = *piVar28 + iVar10;
                            iVar10 = iVar10 + 0x28;
                            *(piVar27 + 0x14) = *(piVar27 + 0x14) + *(iVar14 + 0x20);
                            iVar14 = *piVar28;
                            iVar9 = *(uVar8 + iVar29) + iVar9;
                        } while (uVar26 < (piVar28[1] - iVar14 >> 3) * -0x3333333333333333);
                        goto code_r0x077f5ffc;
                    }
code_r0x077f5ee0:
                    *(arg1 + 0x268) = *(arg1 + 0x268) + 1;
                }
                piVar27 = piVar7[0xb];
                piVar35 = piVar7[0xc];
                piVar28 = piVar27 + 3;
                if (piVar28 != piVar35) {
                    piVar28 = piVar27 + 1;
                    do {
                        if (piVar28[-1] != 0) {
                            *piVar28 = piVar28[-1];
                            /*_ZdlPv*/operator delete(void*)();
                            *piVar28 = 0;
                            piVar28[1] = 0;
                        }
                        iVar9 = piVar28[3];
                        iVar14 = piVar28[2];
                        piVar27 = piVar27 + 3;
                        piVar28[2] = 0;
                        piVar28[3] = 0;
                        piVar28[1] = piVar28[4];
                        piVar13 = piVar28 + 5;
                        *piVar28 = iVar9;
                        piVar28[-1] = iVar14;
                        piVar28[4] = 0;
                        piVar28 = piVar28 + 3;
                    } while (piVar13 != piVar35);
                    piVar28 = piVar7[0xc];
                }
                if (piVar28 != piVar27) {
                    do {
                        piVar35 = piVar28 + -3;
                        if (*piVar35 != 0) {
                            piVar28[-2] = *piVar35;
                            /*_ZdlPv*/operator delete(void*)();
                        }
                        piVar28 = piVar35;
                    } while (piVar35 != piVar27);
                }
                piVar7[0xc] = piVar27;
                if (uVar8 != 0) {
                    uStack_98 = uVar8;
                    /*_ZdlPv*/operator delete(void*)(uVar8);
                    piVar27 = piVar7[0xc];
                }
                piVar28 = piVar7[0xb];
            } while (piVar28 != piVar27);
        }
        if (*(arg1 + 0x260) <= *(arg1 + 0x264)) {
            piVar28 = *(arg1 + 0x280);
            if (piVar28 == NULL) {
                piVar27 = NULL;
                piVar7 = NULL;
            }
            else {
                piVar7 = NULL;
                piVar35 = NULL;
                piVar27 = NULL;
                do {
                    if (*(piVar28 + 0x2c) == 0) {
                        piVar13 = piVar27;
                    }
                    else {
                        iVar14 = piVar28[2];
                        if (piVar27 < piVar35) {
                            *piVar27 = iVar14;
                            piVar27[1] = piVar28 + 3;
                            piVar13 = piVar27 + 2;
                        }
                        else {
                            iVar9 = piVar27 - piVar7 >> 4;
                            uVar8 = iVar9 + 1;
                            if (uVar8 >> 0x3c != 0) goto code_r0x077f63a4;
                            uVar26 = piVar35 - piVar7 >> 3;
                            if (uVar26 <= uVar8) {
                                uVar26 = uVar8;
                            }
                            if (0x7fffffffffffffef < piVar35 - piVar7) {
                                uVar26 = 0xfffffffffffffff;
                            }
                            if (uVar26 == 0) {
                                iVar10 = 0;
                            }
                            else {
                                if (uVar26 >> 0x3c != 0) goto code_r0x077f63a8;
                                iVar10 = /*_Znwm*/operator new(unsigned long)(uVar26 << 4);
                            }
                            piVar13 = iVar10 + iVar9 * 0x10;
                            *piVar13 = iVar14;
                            piVar13[1] = piVar28 + 3;
                            piVar20 = piVar13;
                            if (piVar27 != piVar7) {
                                do {
                                    piVar35 = piVar27 + -1;
                                    iVar14 = piVar27[-2];
                                    piVar27 = piVar27 + -2;
                                    piVar20[-1] = *piVar35;
                                    piVar20[-2] = iVar14;
                                    piVar20 = piVar20 + -2;
                                } while (piVar27 != piVar7);
                                piVar27 = piVar7;
                            }
                            piVar35 = iVar10 + uVar26 * 0x10;
                            piVar7 = piVar20;
                            piVar13 = piVar13 + 2;
                            if (piVar27 != NULL) {
                                /*_ZdlPv*/operator delete(void*)(piVar27);
                            }
                        }
                    }
                    piVar27 = piVar13;
                    piVar28 = *piVar28;
                } while (piVar28 != NULL);
            }
            uVar8 = piVar27 - piVar7 >> 4;
            iVar14 = 0;
            if (piVar27 != piVar7) {
                iVar14 = LZCOUNT(uVar8) * -2 + 0x7e;
            }
            func_0x077f739c(piVar7,piVar27,iVar14,1);
            fVar44 = *(arg1 + 0x264);
            fVar37 = NEON_ucvtf(*(arg1 + 0x298));
            func_0x077f4a88((fVar37 / fVar44) / 1000000.0,0x55d5a,*(arg1 + 0x264),*(arg1 + 0x268));
            if (piVar27 != piVar7) {
                if (0xb < uVar8) {
                    uVar8 = 0xc;
                }
                if (uVar8 < 2) {
                    uVar8 = 1;
                }
                piVar28 = piVar7 + 1;
                do {
                    puVar17 = *piVar28;
                    uVar26 = *(arg1 + 0x298);
                    if (uVar26 < 2) {
                        uVar26 = 1;
                    }
                    fVar37 = NEON_ucvtf(*puVar17);
                    fVar42 = NEON_ucvtf(puVar17[1]);
                    iVar14 = puVar17 + 0x19;
                    if ((*(puVar17 + 3) & 1) != 0) {
                        iVar14 = puVar17[5];
                    }
                    fVar41 = NEON_ucvtf(*(puVar17 + 0x14));
                    fVar43 = NEON_ucvtf(*(puVar17 + 2));
                    func_0x077f4a88((fVar37 / fVar44) / 1000000.0,(fVar37 * 100.0) / uVar26,fVar41 / fVar44,
                                    fVar43 / fVar44,(fVar42 / fVar44) / 1000.0,0x3c8ef,iVar14);
                    uVar8 = uVar8 - 1;
                    piVar28 = piVar28 + 2;
                } while (uVar8 != 0);
            }
            if (*(arg1 + 0x288) != 0) {
                piVar28 = *(arg1 + 0x280);
                while (piVar28 != NULL) {
                    iVar14 = *piVar28;
                    if ((*(piVar28 + 6) & 1) != 0) {
                        /*_ZdlPv*/operator delete(void*)(piVar28[8]);
                    }
                    /*_ZdlPv*/operator delete(void*)(piVar28);
                    piVar28 = iVar14;
                }
                iVar14 = *(arg1 + 0x278);
                *(arg1 + 0x280) = 0;
                if (iVar14 != 0) {
                    iVar9 = 0;
                    do {
                        *(*(arg1 + 0x270) + iVar9 * 8) = 0;
                        iVar9 = iVar9 + 1;
                    } while (iVar14 != iVar9);
                }
                *(arg1 + 0x288) = 0;
            }
            *(arg1 + 0x264) = 0;
            *(arg1 + 0x298) = 0;
            if (piVar7 != NULL) {
                /*_ZdlPv*/operator delete(void*)(piVar7);
            }
        }
        return;
    }
    piVar35 = piVar7[0xb];
    iVar14 = piVar28 - piVar35 >> 3;
    uVar8 = iVar14 * -0x5555555555555555 + 1;
    if (uVar8 < 0xaaaaaaaaaaaaaab) {
        iVar9 = piVar7[0xd] - piVar35 >> 3;
        uVar26 = iVar9 * 0x5555555555555556;
        if (uVar26 <= uVar8) {
            uVar26 = uVar8;
        }
        if (0x555555555555554 < iVar9 * -0x5555555555555555) {
            uVar26 = 0xaaaaaaaaaaaaaaa;
        }
        if (uVar26 < 0xaaaaaaaaaaaaaab) {
            iVar9 = /*_Znwm*/operator new(unsigned long)(uVar26 * 0x18);
            piVar13 = iVar9 + (piVar28 - piVar35);
            piVar13[1] = 0;
            piVar13[2] = 0;
            iVar14 = iVar9 + iVar14 * 8;
            *piVar13 = piVar7[8];
            *(iVar14 + 8) = piVar7[9];
            *(iVar14 + 0x10) = piVar7[10];
            iVar9 = iVar9 + uVar26 * 0x18;
            piVar27 = piVar13 + 3;
            piVar7[8] = 0;
            piVar7[9] = 0;
            piVar7[10] = 0;
            if (piVar28 == piVar35) {
                piVar7[0xb] = piVar13;
                piVar7[0xc] = piVar27;
                piVar7[0xd] = iVar9;
            }
            else {
                do {
                    piVar23 = piVar28 + -3;
                    piVar20 = piVar13 + -3;
                    *piVar20 = *piVar23;
                    piVar13[-2] = piVar28[-2];
                    piVar13[-1] = piVar28[-1];
                    *piVar23 = 0;
                    piVar28[-2] = 0;
                    piVar28[-1] = 0;
                    piVar13 = piVar20;
                    piVar28 = piVar23;
                } while (piVar23 != piVar35);
                piVar28 = piVar7[0xb];
                piVar35 = piVar7[0xc];
                piVar7[0xb] = piVar20;
                piVar7[0xc] = piVar27;
                piVar7[0xd] = iVar9;
                if (piVar35 != piVar28) {
                    do {
                        piVar13 = piVar35 + -3;
                        if (*piVar13 != 0) {
                            piVar35[-2] = *piVar13;
                            /*_ZdlPv*/operator delete(void*)();
                        }
                        piVar35 = piVar13;
                    } while (piVar13 != piVar28);
                }
            }
            if (piVar28 != NULL) {
                /*_ZdlPv*/operator delete(void*)(piVar28);
            }
            goto code_r0x077f5c9c;
        }
        goto code_r0x077f63ac;
    }
    goto code_r0x077f63b0;
code_r0x077f63a4:
    func_0x07792048();
code_r0x077f63a8:
    func_0x07791748();
code_r0x077f63ac:
    func_0x07791748();
code_r0x077f63b0:
    func_0x07792048();
code_r0x077f63b4:
    uVar11 = func_0x07792048();
    if (piVar7 != NULL) {
        /*_ZdlPv*/operator delete(void*)(piVar7);
    }
    iVar14 = func_0x078451e4(uVar11);
    uVar5 = *(iVar14 + 0x858);
    uVar2 = uVar5 & 0xf;
    if (*(iVar14 + 0x15c) != uVar2) {
        /*glColorMask*/glColorMask(uVar5 & 1,uVar5 >> 1 & 1,uVar5 >> 2 & 1,uVar2 >> 3);
        *(iVar14 + 0x15c) = uVar2;
    }
    uVar5 = *(iVar14 + 0x85d);
    if (*(iVar14 + 0x160) != uVar5) {
        /*glDepthMask*/glDepthMask(uVar5);
        *(iVar14 + 0x160) = uVar5;
    }
    iVar3 = *(iVar14 + 0x874);
    if (*(iVar14 + 0x164) != iVar3) {
        /*glStencilMask*/glStencilMask(iVar3);
        *(iVar14 + 0x164) = iVar3;
    }
    return;
}



uint64_t 