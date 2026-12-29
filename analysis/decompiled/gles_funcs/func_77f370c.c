void fcn.077f370c(int64_t arg1,int64_t arg2,int64_t arg3)

{
    ulong *puVar1;
    uint uVar2;
    char cVar3;
    uint64_t uVar4;
    int *piVar5;
    int64_t iVar6;
    int64_t iVar7;
    int iVar8;
    uint32_t uVar9;
    int iVar10;
    int64_t iVar11;
    uint64_t uVar12;
    int *piVar13;
    uint64_t uVar14;
    int64_t *piVar15;
    uint64_t uVar16;
    uint64_t uVar17;
    int *piVar18;
    int *piVar19;
    int *piVar20;
    int *piVar21;
    uint64_t uVar22;
    int64_t iVar23;
    uint *puVar24;
    ushort uVar25;
    ulong uVar26;
    uchar auVar27 [16];
    uchar auVar28 [12];
    int32_t var_bp_18h;
    int iStack_c8;
    int iStack_c4;
    int64_t iStack_c0;
    ulong uStack_b8;
    int iStack_58;
    uchar uStack_51;
    ulong uStack_38;
    int32_t var_bp_8h;
    int32_t var_4h;
    
    iVar10 = arg3;
    iVar8 = arg2;
    iStack_58 = iVar8;
    if (iVar10 < 2) {
        if (iVar10 == 0) {
            uStack_38 = &iStack_58;
            iVar6 = func_0x07802508(arg1 + 0x6a8,&iStack_58,*0x79f5fd8,&uStack_38,&uStack_51);
            *(iVar6 + 0x14) = 1;
            return;
        }
        if (iVar10 != 1) {
            return;
        }
        if (*(arg1 + 0x700) == iVar8) {
            arg2 = arg2 & 0xffffffff;
            func_0x07802218(arg1,0);
        }
        piVar20 = *(arg1 + 0x710);
        piVar5 = /*wmemchr@LIBC*/wmemchr(*(arg1 + 0x708),arg2,piVar20 - *(arg1 + 0x708) >> 2);
        piVar18 = piVar20;
        if (piVar5 != NULL) {
            piVar18 = piVar5;
        }
        piVar5 = piVar18;
        if (piVar18 != piVar20) {
            while (piVar5 = piVar5 + 1, piVar5 != piVar20) {
                if (*piVar5 != iStack_58) {
                    *piVar18 = *piVar5;
                    piVar18 = piVar18 + 1;
                }
            }
        }
        if (piVar18 != *(arg1 + 0x710)) {
            *(arg1 + 0x710) = piVar18;
        }
        func_0x078027d0(arg1 + 0x6a8,&iStack_58);
        return;
    }
    if (iVar10 == 2) {
        uVar22 = *(arg1 + 0x6b0);
        if (uVar22 == 0) {
            return;
        }
        uVar14 = arg2 & 0xffffffff;
        uVar26 = CONCAT17(POPCOUNT(uVar22 >> 0x38),
                          CONCAT16(POPCOUNT(uVar22 >> 0x30),
                                   CONCAT15(POPCOUNT(uVar22 >> 0x28),
                                            CONCAT14(POPCOUNT(uVar22 >> 0x20),
                                                     CONCAT13(POPCOUNT(uVar22 >> 0x18),
                                                              CONCAT12(POPCOUNT(uVar22 >> 0x10),
                                                                       CONCAT11(POPCOUNT(uVar22 >> 8),POPCOUNT(uVar22))
                                                                      ))))));
        uVar25 = NEON_uaddlv(uVar26,1);
        uVar16 = CONCAT62(uVar26 >> 0x10,uVar25) & 0xffffffff;
        if (uVar16 < 2) {
            uVar12 = uVar22 - 1 & uVar14;
        }
        else {
            uVar12 = uVar14;
            if (uVar22 <= uVar14) {
                uVar12 = 0;
                if (uVar22 != 0) {
                    uVar12 = uVar14 / uVar22;
                }
                uVar12 = uVar14 - uVar12 * uVar22;
            }
        }
        piVar15 = *(*(arg1 + 0x6a8) + uVar12 * 8);
        if (piVar15 == NULL) {
            return;
        }
        piVar15 = *piVar15;
        if (piVar15 == NULL) {
            return;
        }
        do {
            uVar17 = piVar15[1];
            if (uVar17 == uVar14) {
                if (piVar15[2] == iVar8) {
                    func_0x07802218(arg1,*(arg1 + 0x700) != iVar8);
                    piVar20 = *(arg1 + 0x710);
                    piVar5 = /*wmemchr@LIBC*/wmemchr(*(arg1 + 0x708),arg2 & 0xffffffff,piVar20 - *(arg1 + 0x708) >> 2);
                    piVar18 = piVar20;
                    if (piVar5 != NULL) {
                        piVar18 = piVar5;
                    }
                    piVar5 = piVar18;
                    if (piVar18 != piVar20) {
                        while (piVar5 = piVar5 + 1, piVar5 != piVar20) {
                            if (*piVar5 != iStack_58) {
                                *piVar18 = *piVar5;
                                piVar18 = piVar18 + 1;
                            }
                        }
                    }
                    if (piVar18 != *(arg1 + 0x710)) {
                        *(arg1 + 0x710) = piVar18;
                    }
                    uStack_38 = uStack_38._4_4_ << 0x20;
                    if (*(arg1 + 0x6e8) == *(arg1 + 0x6f0)) {
                        /*glGenQueries*/glGenQueries(1,&uStack_38);
                        uVar2 = uStack_38;
                    }
                    else {
                        puVar24 = *(arg1 + 0x6f0) + -4;
                        uVar2 = *puVar24;
                        *(arg1 + 0x6f0) = puVar24;
                    }
                    *(arg1 + 0x704) = uVar2;
                    *(arg1 + 0x700) = iStack_58;
                    /*glBeginQuery*/glBeginQuery(0x8d6a);
                    return;
                }
            }
            else {
                if (uVar16 < 2) {
                    uVar17 = uVar17 & uVar22 - 1;
                }
                else if (uVar22 <= uVar17) {
                    uVar4 = 0;
                    if (uVar22 != 0) {
                        uVar4 = uVar17 / uVar22;
                    }
                    uVar17 = uVar17 - uVar4 * uVar22;
                }
                if (uVar17 != uVar12) {
                    return;
                }
            }
            piVar15 = *piVar15;
            if (piVar15 == NULL) {
                return;
            }
        } while( true );
    }
    if (iVar10 != 3) {
        return;
    }
    if (*(arg1 + 0x700) == iVar8) {
        /*glEndQuery*/glEndQuery(0x8d6a);
        piVar18 = *(arg1 + 0x6d8);
        iVar10 = *(arg1 + 0x704);
        if (piVar18 < *(arg1 + 0x6e0)) {
            *piVar18 = iVar8;
            piVar18[1] = iVar10;
            piVar20 = piVar18 + 3;
            *(piVar18 + 2) = 0;
        }
        else {
            piVar5 = *(arg1 + 0x6d0);
            iVar6 = piVar18 - piVar5 >> 2;
            uVar22 = iVar6 * -0x5555555555555555 + 1;
            if (0x1555555555555555 < uVar22) {
code_r0x077f3c44:
                func_0x07792048();
code_r0x077f3c48:
                auVar27 = func_0x07791748();
                iVar6 = auVar27._0_8_;
                uStack_b8 = 0x77f3c4c;
                iVar11 = *(iVar6 + 0x6d0);
                if (*(iVar6 + 0x6d8) != iVar11) {
                    uVar22 = 0;
                    puVar1 = iVar6 + 0x6e8;
                    iStack_c0 = *0x8 + -0x50;
                    do {
                        puVar24 = iVar11 + uVar22 * 0xc;
                        iStack_c4 = 0;
                        piVar18 = puVar24 + 1;
                        if (*piVar18 != 0) {
                            iStack_c8 = 0;
                            /*glGetQueryObjectuiv*/glGetQueryObjectuiv(*piVar18,0x8867,&iStack_c8);
                            if (iStack_c8 == 0) {
                                if (uVar22 == 0) {
                                    return;
                                }
                                break;
                            }
                            piVar5 = &iStack_c4;
                            /*glGetQueryObjectuiv*/glGetQueryObjectuiv(*piVar18,0x8866);
                            piVar20 = *(iVar6 + 0x6f0);
                            if (piVar20 < *(iVar6 + 0x6f8)) {
                                *piVar20 = *piVar18;
                                *(iVar6 + 0x6f0) = piVar20 + 1;
                            }
                            else {
                                piVar21 = *puVar1;
                                iVar23 = piVar20 - piVar21 >> 2;
                                uVar16 = iVar23 + 1;
                                if (uVar16 >> 0x3e != 0) {
                                    func_0x07792048(puVar1);
code_r0x077f3e6c:
                                    auVar28 = func_0x07791748();
                                    uVar9 = auVar28._8_4_;
                                    iVar6 = auVar28._0_8_;
                                    if (uVar9 < 2) {
                                        uVar9 = 1;
                                    }
                                    iVar11 = 0;
                                    *(iVar6 + 0x4298) = 0;
                                    *(iVar6 + 0x4284) = uVar9;
                                    do {
                                        if (piVar5 == NULL) {
                                            *(iVar6 + 0x4288 + iVar11) = 0;
                                        }
                                        else {
                                            cVar3 = *(piVar5 + iVar11);
                                            *(iVar6 + 0x4288 + iVar11) = cVar3;
                                            if (cVar3 != '\0') {
                                                *(iVar6 + 0x4298) = 1;
                                            }
                                        }
                                        iVar11 = iVar11 + 1;
                                    } while (iVar11 != 0x10);
                                    return;
                                }
                                uVar12 = *(iVar6 + 0x6f8) - piVar21;
                                uVar14 = uVar12 >> 1;
                                if (uVar14 <= uVar16) {
                                    uVar14 = uVar16;
                                }
                                if (0x7ffffffffffffffb < uVar12) {
                                    uVar14 = 0x3fffffffffffffff;
                                }
                                if (uVar14 == 0) {
                                    iVar7 = 0;
                                }
                                else {
                                    if (uVar14 >> 0x3e != 0) goto code_r0x077f3e6c;
                                    iVar7 = /*_Znwm*/operator new(unsigned long)(uVar14 << 2);
                                }
                                piVar5 = iVar7 + iVar23 * 4;
                                piVar13 = piVar5 + 1;
                                *piVar5 = *piVar18;
                                if (piVar20 != piVar21) {
                                    do {
                                        piVar20 = piVar20 + -1;
                                        piVar5 = piVar5 + -1;
                                        *piVar5 = *piVar20;
                                    } while (piVar20 != piVar21);
                                    piVar20 = *puVar1;
                                }
                                *(iVar6 + 0x6e8) = piVar5;
                                *(iVar6 + 0x6f0) = piVar13;
                                *(iVar6 + 0x6f8) = iVar7 + uVar14 * 4;
                                if (piVar20 != NULL) {
                                    /*_ZdlPv*/operator delete(void*)(piVar20);
                                }
                                *(iVar6 + 0x6f0) = piVar13;
                            }
                        }
                        (*auVar27._8_8_)(arg3,*puVar24,iStack_c4 != 0 || *(iVar11 + uVar22 * 0xc + 8) != '\0');
                        iVar11 = *(iVar6 + 0x6d0);
                        uVar22 = uVar22 + 1;
                    } while (uVar22 < (*(iVar6 + 0x6d8) - iVar11 >> 2) * -0x5555555555555555);
                    if (uVar22 * 0xc != 0) {
                        iVar7 = *(iVar6 + 0x6d0);
                        iVar11 = iVar7 + uVar22 * 0xc;
                        iVar23 = *(iVar6 + 0x6d8) - iVar11;
                        if (iVar23 != 0) {
                            func_0x078495d0(iVar7,iVar11,iVar23);
                        }
                        *(iVar6 + 0x6d8) = iVar7 + iVar23;
                    }
                }
                return;
            }
            iVar11 = *(arg1 + 0x6e0) - piVar5 >> 2;
            uVar16 = iVar11 * 0x5555555555555556;
            if (uVar16 <= uVar22) {
                uVar16 = uVar22;
            }
            if (0xaaaaaaaaaaaaaa9 < iVar11 * -0x5555555555555555) {
                uVar16 = 0x1555555555555555;
            }
            if (uVar16 == 0) {
                iVar11 = 0;
            }
            else {
                if (0x1555555555555555 < uVar16) goto code_r0x077f3c48;
                iVar11 = /*_Znwm*/operator new(unsigned long)(uVar16 * 0xc);
            }
            piVar13 = iVar11 + iVar6 * 4;
            *piVar13 = iVar8;
            piVar13[1] = iVar10;
            piVar20 = piVar13 + 3;
            *(piVar13 + 2) = 0;
            piVar21 = piVar13;
            if (piVar18 != piVar5) {
                do {
                    piVar19 = piVar18 + -3;
                    iVar8 = piVar18[-1];
                    piVar13 = piVar21 + -3;
                    *piVar13 = *piVar19;
                    piVar21[-1] = iVar8;
                    piVar21 = piVar13;
                    piVar18 = piVar19;
                } while (piVar19 != piVar5);
                piVar18 = *(arg1 + 0x6d0);
            }
            *(arg1 + 0x6d0) = piVar13;
            *(arg1 + 0x6d8) = piVar20;
            *(arg1 + 0x6e0) = iVar11 + uVar16 * 0xc;
            if (piVar18 != NULL) {
                /*_ZdlPv*/operator delete(void*)(piVar18);
            }
        }
        *(arg1 + 0x6d8) = piVar20;
        *(arg1 + 0x700) = 0;
    }
    else {
        iVar6 = *(arg1 + 0x710);
        arg3 = iVar6 - *(arg1 + 0x708) >> 2;
        iVar11 = /*wmemchr@LIBC*/wmemchr(*(arg1 + 0x708),arg2,arg3);
        if (iVar11 != 0) {
            iVar6 = iVar11;
        }
        if (iVar6 != *(arg1 + 0x710)) {
            iVar11 = *(arg1 + 0x710) - (iVar6 + 4);
            if (iVar11 != 0) {
                func_0x078495d0(iVar6,iVar6 + 4,iVar11);
            }
            *(arg1 + 0x710) = iVar6 + iVar11;
            return;
        }
        piVar18 = *(arg1 + 0x6d8);
        if (piVar18 < *(arg1 + 0x6e0)) {
            *piVar18 = iVar8;
            piVar18[1] = 0;
            piVar20 = piVar18 + 3;
            *(piVar18 + 2) = 0;
        }
        else {
            piVar5 = *(arg1 + 0x6d0);
            iVar6 = piVar18 - piVar5 >> 2;
            uVar22 = iVar6 * -0x5555555555555555 + 1;
            if (0x1555555555555555 < uVar22) goto code_r0x077f3c44;
            iVar11 = *(arg1 + 0x6e0) - piVar5 >> 2;
            uVar16 = iVar11 * 0x5555555555555556;
            if (uVar16 <= uVar22) {
                uVar16 = uVar22;
            }
            if (0xaaaaaaaaaaaaaa9 < iVar11 * -0x5555555555555555) {
                uVar16 = 0x1555555555555555;
            }
            if (uVar16 == 0) {
                iVar11 = 0;
            }
            else {
                if (0x1555555555555555 < uVar16) goto code_r0x077f3c48;
                iVar11 = /*_Znwm*/operator new(unsigned long)(uVar16 * 0xc);
            }
            piVar13 = iVar11 + iVar6 * 4;
            piVar20 = piVar13 + 3;
            *piVar13 = iVar8;
            piVar13[1] = 0;
            *(piVar13 + 2) = 0;
            piVar21 = piVar13;
            if (piVar18 != piVar5) {
                do {
                    piVar19 = piVar18 + -3;
                    iVar8 = piVar18[-1];
                    piVar13 = piVar21 + -3;
                    *piVar13 = *piVar19;
                    piVar21[-1] = iVar8;
                    piVar21 = piVar13;
                    piVar18 = piVar19;
                } while (piVar19 != piVar5);
                piVar18 = *(arg1 + 0x6d0);
            }
            *(arg1 + 0x6d0) = piVar13;
            *(arg1 + 0x6d8) = piVar20;
            *(arg1 + 0x6e0) = iVar11 + uVar16 * 0xc;
            if (piVar18 != NULL) {
                /*_ZdlPv*/operator delete(void*)(piVar18);
            }
        }
        *(arg1 + 0x6d8) = piVar20;
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 