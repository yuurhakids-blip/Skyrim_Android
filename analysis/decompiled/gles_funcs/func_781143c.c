uint64_t fcn.0781143c(int64_t arg1)

{
    uint32_t uVar1;
    int *piVar2;
    char cVar3;
    uint64_t uVar4;
    int iVar5;
    int iVar6;
    ulong uVar7;
    int64_t iVar8;
    uint64_t uVar9;
    int64_t *piVar10;
    uint32_t uVar11;
    ulong *puVar12;
    uint64_t uVar13;
    int64_t iVar14;
    int64_t *piVar15;
    uint64_t uVar16;
    uint64_t uVar17;
    int64_t *piVar18;
    uint64_t unaff_x22;
    uint64_t uVar19;
    ushort uVar20;
    float fVar21;
    float fVar22;
    
    if (*(arg1 + 0x5c) != '\0') {
        uVar17 = 0;
        goto code_r0x078118f8;
    }
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 8);
    uVar19 = *(arg1 + 0x38);
    uVar1 = *(arg1 + 0x58) + 1;
    uVar17 = uVar1;
    *(arg1 + 0x58) = uVar1;
    if (uVar19 != 0) {
        uVar7 = CONCAT17(POPCOUNT(uVar19 >> 0x38),
                         CONCAT16(POPCOUNT(uVar19 >> 0x30),
                                  CONCAT15(POPCOUNT(uVar19 >> 0x28),
                                           CONCAT14(POPCOUNT(uVar19 >> 0x20),
                                                    CONCAT13(POPCOUNT(uVar19 >> 0x18),
                                                             CONCAT12(POPCOUNT(uVar19 >> 0x10),
                                                                      CONCAT11(POPCOUNT(uVar19 >> 8),POPCOUNT(uVar19)))
                                                            )))));
        uVar20 = NEON_uaddlv(uVar7,1);
        uVar9 = CONCAT62(uVar7 >> 0x10,uVar20) & 0xffffffff;
        if (uVar9 < 2) {
            unaff_x22 = uVar19 - 1U & uVar1;
        }
        else {
            unaff_x22 = uVar17;
            if (uVar19 <= uVar17) {
                uVar13 = 0;
                if (uVar19 != 0) {
                    uVar13 = uVar17 / uVar19;
                }
                unaff_x22 = uVar17 - uVar13 * uVar19;
            }
        }
        puVar12 = *(*(arg1 + 0x30) + unaff_x22 * 8);
        if ((puVar12 != NULL) && (piVar18 = *puVar12, piVar18 != NULL)) {
            do {
                uVar13 = piVar18[1];
                if (uVar13 == uVar17) {
                    if (*(piVar18 + 2) == uVar1) goto code_r0x0781181c;
                }
                else {
                    if (uVar9 < 2) {
                        uVar13 = uVar13 & uVar19 - 1;
                    }
                    else if (uVar19 <= uVar13) {
                        uVar16 = 0;
                        if (uVar19 != 0) {
                            uVar16 = uVar13 / uVar19;
                        }
                        uVar13 = uVar13 - uVar16 * uVar19;
                    }
                    if (uVar13 != unaff_x22) break;
                }
                piVar18 = *piVar18;
            } while (piVar18 != NULL);
        }
    }
    piVar18 = /*_Znwm*/operator new(unsigned long)(0x20);
    uVar7 = *0x20af8;
    iVar8 = *(arg1 + 0x48);
    fVar22 = *(arg1 + 0x50);
    *piVar18 = 0;
    piVar18[1] = uVar17;
    *(piVar18 + 2) = uVar1;
    fVar21 = iVar8 + 1;
    *(piVar18 + 0x1c) = 0;
    *(piVar18 + 0x14) = uVar7;
    if ((uVar19 == 0) || (fVar22 * uVar19 < fVar21)) {
        if (uVar19 < 3) {
            uVar11 = 0;
        }
        else {
            uVar11 = (uVar19 & uVar19 - 1) == 0;
        }
        uVar9 = uVar19 << 1 | uVar11 ^ 1;
        uVar13 = fVar21 / fVar22;
        if (uVar9 <= uVar13) {
            uVar9 = uVar13;
        }
        if (uVar9 - 1 == 0) {
            uVar9 = 2;
        }
        else if ((uVar9 & uVar9 - 1) != 0) {
            uVar9 = /*_ZNSt6__ndk112__next_primeEm*/std::__ndk1::__next_prime(unsigned long)(uVar9);
            uVar19 = *(arg1 + 0x38);
        }
        if (uVar19 < uVar9) {
code_r0x078115d4:
            if (uVar9 >> 0x3d != 0) {
                uVar17 = func_0x07791748();
                /*_ZdlPv*/operator delete(void*)(piVar18);
                /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 8);
                func_0x078451e4(uVar17);
                goto code_r0x078118f8;
            }
            uVar7 = /*_Znwm*/operator new(unsigned long)(uVar9 << 3);
            iVar8 = *(arg1 + 0x30);
            *(arg1 + 0x30) = uVar7;
            if (iVar8 != 0) {
                /*_ZdlPv*/operator delete(void*)();
            }
            uVar19 = 0;
            *(arg1 + 0x38) = uVar9;
            do {
                *(*(arg1 + 0x30) + uVar19 * 8) = 0;
                uVar19 = uVar19 + 1;
            } while (uVar9 != uVar19);
            piVar10 = *(arg1 + 0x40);
            if (piVar10 != NULL) {
                uVar19 = piVar10[1];
                uVar7 = CONCAT17(POPCOUNT(uVar9 >> 0x38),
                                 CONCAT16(POPCOUNT(uVar9 >> 0x30),
                                          CONCAT15(POPCOUNT(uVar9 >> 0x28),
                                                   CONCAT14(POPCOUNT(uVar9 >> 0x20),
                                                            CONCAT13(POPCOUNT(uVar9 >> 0x18),
                                                                     CONCAT12(POPCOUNT(uVar9 >> 0x10),
                                                                              CONCAT11(POPCOUNT(uVar9 >> 8),
                                                                                       POPCOUNT(uVar9))))))));
                uVar20 = NEON_uaddlv(uVar7,1);
                uVar13 = CONCAT62(uVar7 >> 0x10,uVar20) & 0xffffffff;
                if (uVar13 < 2) {
                    uVar19 = uVar19 & uVar9 - 1;
                }
                else if (uVar9 <= uVar19) {
                    uVar16 = 0;
                    if (uVar9 != 0) {
                        uVar16 = uVar19 / uVar9;
                    }
                    uVar19 = uVar19 - uVar16 * uVar9;
                }
                *(*(arg1 + 0x30) + uVar19 * 8) = arg1 + 0x40;
                piVar15 = *piVar10;
                if (piVar15 != NULL) {
                    do {
                        uVar16 = piVar15[1];
                        if (uVar13 < 2) {
                            uVar16 = uVar16 & uVar9 - 1;
                        }
                        else if (uVar9 <= uVar16) {
                            uVar4 = 0;
                            if (uVar9 != 0) {
                                uVar4 = uVar16 / uVar9;
                            }
                            uVar16 = uVar16 - uVar4 * uVar9;
                        }
                        if (uVar16 == uVar19) {
code_r0x078116f4:
                            piVar10 = piVar15;
                        }
                        else {
                            if (*(*(arg1 + 0x30) + uVar16 * 8) != 0) {
                                *piVar10 = *piVar15;
                                *piVar15 = **(*(arg1 + 0x30) + uVar16 * 8);
                                **(*(arg1 + 0x30) + uVar16 * 8) = piVar15;
                                piVar15 = piVar10;
                                goto code_r0x078116f4;
                            }
                            *(*(arg1 + 0x30) + uVar16 * 8) = piVar10;
                            piVar10 = piVar15;
                            uVar19 = uVar16;
                        }
                        piVar15 = *piVar10;
                    } while (piVar15 != NULL);
                }
            }
        }
        else if (uVar9 < uVar19) {
            uVar13 = *(arg1 + 0x48) / *(arg1 + 0x50);
            if ((uVar19 < 3) ||
               (uVar7 = CONCAT17(POPCOUNT(uVar19 >> 0x38),
                                 CONCAT16(POPCOUNT(uVar19 >> 0x30),
                                          CONCAT15(POPCOUNT(uVar19 >> 0x28),
                                                   CONCAT14(POPCOUNT(uVar19 >> 0x20),
                                                            CONCAT13(POPCOUNT(uVar19 >> 0x18),
                                                                     CONCAT12(POPCOUNT(uVar19 >> 0x10),
                                                                              CONCAT11(POPCOUNT(uVar19 >> 8),
                                                                                       POPCOUNT(uVar19)))))))),
               uVar20 = NEON_uaddlv(uVar7,1), 1 < (CONCAT62(uVar7 >> 0x10,uVar20) & 0xffffffff))) {
                uVar13 = /*_ZNSt6__ndk112__next_primeEm*/std::__ndk1::__next_prime(unsigned long)();
            }
            else if (1 < uVar13) {
                uVar13 = 1L << (-LZCOUNT(uVar13 - 1) & 0x3fU);
            }
            if (uVar9 <= uVar13) {
                uVar9 = uVar13;
            }
            if (uVar9 < uVar19) {
                if (uVar9 != 0) goto code_r0x078115d4;
                iVar8 = *(arg1 + 0x30);
                *(arg1 + 0x30) = 0;
                if (iVar8 != 0) {
                    /*_ZdlPv*/operator delete(void*)();
                }
                *(arg1 + 0x38) = 0;
            }
        }
        uVar19 = *(arg1 + 0x38);
        if ((uVar19 & uVar19 - 1) == 0) {
            unaff_x22 = uVar19 - 1U & uVar1;
        }
        else if (uVar17 < uVar19) {
            unaff_x22 = uVar17;
        }
        else {
            uVar9 = 0;
            if (uVar19 != 0) {
                uVar9 = uVar17 / uVar19;
            }
            unaff_x22 = uVar17 - uVar9 * uVar19;
        }
    }
    iVar8 = *(arg1 + 0x30);
    piVar10 = *(iVar8 + unaff_x22 * 8);
    if (piVar10 == NULL) {
        piVar10 = arg1 + 0x40;
        iVar14 = *piVar10;
        *piVar10 = piVar18;
        *piVar18 = iVar14;
        *(iVar8 + unaff_x22 * 8) = piVar10;
        if (*piVar18 != 0) {
            uVar9 = *(*piVar18 + 8);
            if ((uVar19 & uVar19 - 1) == 0) {
                uVar9 = uVar9 & uVar19 - 1;
            }
            else if (uVar19 <= uVar9) {
                uVar13 = 0;
                if (uVar19 != 0) {
                    uVar13 = uVar9 / uVar19;
                }
                uVar9 = uVar9 - uVar13 * uVar19;
            }
            piVar10 = *(arg1 + 0x30) + uVar9 * 8;
            goto code_r0x0781180c;
        }
    }
    else {
        *piVar18 = *piVar10;
code_r0x0781180c:
        *piVar10 = piVar18;
    }
    *(arg1 + 0x48) = *(arg1 + 0x48) + 1;
code_r0x0781181c:
    uVar7 = *0x20af8;
    *(piVar18 + 0x1c) = 0;
    *(piVar18 + 0x14) = uVar7;
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 8);
    piVar2 = arg1 + 0x2b0;
    iVar8 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar8) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar3 = *(arg1 + 0x268);
    }
    else {
        iVar6 = func_0x07844bc0(0,1,piVar2);
        if (iVar6 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar6 = 0x40;
            do {
                if (*piVar2 == 0) {
                    iVar5 = func_0x07844bc0(0,1,piVar2);
                    if (iVar5 == 0) goto code_r0x07811944;
                }
                else {
                    iVar5 = 0;
                }
                iVar6 = iVar6 + -1;
                Yield();
            } while (iVar6 != 0);
            if (iVar5 == 2) goto code_r0x07811914;
            while (iVar6 = func_0x07844d50(2,piVar2), iVar6 != 0) {
code_r0x07811914:
                /*syscall@LIBC*/syscall(0x62,piVar2,0x80,2,0,0,0);
            }
code_r0x07811944:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar8;
        *(arg1 + 0x2c4) = 1;
        cVar3 = *(arg1 + 0x268);
    }
    if (cVar3 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar18 = *(arg1 + 0x2d0);
    iVar8 = piVar18[2];
    uVar19 = iVar8 + 0x30;
    if (piVar18[1] < uVar19) {
        piVar18 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar18;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar18;
        iVar8 = piVar18[2];
        uVar19 = iVar8 + 0x30;
    }
    piVar18[2] = uVar19;
    puVar12 = *piVar18 + iVar8;
    *(puVar12 + 1) = 0x30;
    *(puVar12 + 4) = 0x30;
    puVar12[2] = arg1;
    puVar12[3] = uVar17;
    *puVar12 = 0x7817134;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    