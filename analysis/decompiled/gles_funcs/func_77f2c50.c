void fcn.077f2c50(int64_t arg1,int64_t arg2)

{
    uint64_t uVar1;
    int64_t *piVar2;
    int64_t *piVar3;
    uint64_t uVar4;
    int64_t *piVar5;
    uint64_t uVar6;
    uint64_t uVar7;
    ulong *puVar8;
    int64_t iVar9;
    uint64_t uVar10;
    int64_t iVar11;
    uint64_t uVar12;
    uint64_t uVar13;
    int64_t *piVar14;
    int64_t *piVar15;
    ushort uVar16;
    ulong uVar17;
    int64_t *piStack_48;
    int64_t *piStack_40;
    uchar uStack_38;
    
    uVar4 = *(arg1 + 0x810);
    if (uVar4 != 0) {
        uVar17 = CONCAT17(POPCOUNT(uVar4 >> 0x38),
                          CONCAT16(POPCOUNT(uVar4 >> 0x30),
                                   CONCAT15(POPCOUNT(uVar4 >> 0x28),
                                            CONCAT14(POPCOUNT(uVar4 >> 0x20),
                                                     CONCAT13(POPCOUNT(uVar4 >> 0x18),
                                                              CONCAT12(POPCOUNT(uVar4 >> 0x10),
                                                                       CONCAT11(POPCOUNT(uVar4 >> 8),POPCOUNT(uVar4))))
                                                    ))));
        uVar6 = ((arg2 << 3) + 8 ^ arg2 >> 0x20) * -0x622015f714c7d297;
        uVar16 = NEON_uaddlv(uVar17,1);
        uVar7 = CONCAT62(uVar17 >> 0x10,uVar16) & 0xffffffff;
        uVar6 = (arg2 >> 0x20 ^ uVar6 >> 0x2f ^ uVar6) * -0x622015f714c7d297;
        uVar6 = (uVar6 ^ uVar6 >> 0x2f) * -0x622015f714c7d297;
        if (uVar7 < 2) {
            uVar12 = uVar4 - 1 & uVar6;
        }
        else {
            uVar12 = uVar6;
            if (uVar4 <= uVar6) {
                uVar12 = 0;
                if (uVar4 != 0) {
                    uVar12 = uVar6 / uVar4;
                }
                uVar12 = uVar6 - uVar12 * uVar4;
            }
        }
        puVar8 = *(*(arg1 + 0x808) + uVar12 * 8);
        if ((puVar8 != NULL) && (piVar15 = *puVar8, piVar15 != NULL)) {
            do {
                uVar10 = piVar15[1];
                if (uVar10 == uVar6) {
                    if (piVar15[2] == arg2) {
                        piVar2 = piVar15 + 3;
                        if (*(arg1 + 0x830) == piVar2) {
                            *(arg1 + 0x830) = 0;
                        }
                        uVar4 = *(arg1 + 0x2b0);
                        if (uVar4 == 0) goto code_r0x077f2f54;
                        uVar17 = CONCAT17(POPCOUNT(uVar4 >> 0x38),
                                          CONCAT16(POPCOUNT(uVar4 >> 0x30),
                                                   CONCAT15(POPCOUNT(uVar4 >> 0x28),
                                                            CONCAT14(POPCOUNT(uVar4 >> 0x20),
                                                                     CONCAT13(POPCOUNT(uVar4 >> 0x18),
                                                                              CONCAT12(POPCOUNT(uVar4 >> 0x10),
                                                                                       CONCAT11(POPCOUNT(uVar4 >> 8),
                                                                                                POPCOUNT(uVar4))))))));
                        uVar6 = ((piVar2 << 3) + 8 ^ piVar2 >> 0x20) * -0x622015f714c7d297;
                        uVar16 = NEON_uaddlv(uVar17,1);
                        uVar7 = CONCAT62(uVar17 >> 0x10,uVar16) & 0xffffffff;
                        uVar6 = (piVar2 >> 0x20 ^ uVar6 >> 0x2f ^ uVar6) * -0x622015f714c7d297;
                        uVar6 = (uVar6 ^ uVar6 >> 0x2f) * -0x622015f714c7d297;
                        if (uVar7 < 2) {
                            uVar12 = uVar4 - 1 & uVar6;
                        }
                        else {
                            uVar12 = uVar6;
                            if (uVar4 <= uVar6) {
                                uVar12 = 0;
                                if (uVar4 != 0) {
                                    uVar12 = uVar6 / uVar4;
                                }
                                uVar12 = uVar6 - uVar12 * uVar4;
                            }
                        }
                        iVar9 = *(arg1 + 0x2a8);
                        puVar8 = *(iVar9 + uVar12 * 8);
                        if ((puVar8 == NULL) || (piVar5 = *puVar8, piVar5 == NULL)) goto code_r0x077f2f54;
                        uVar10 = uVar4 - 1;
                        goto code_r0x077f2e00;
                    }
                }
                else {
                    if (uVar7 < 2) {
                        uVar10 = uVar10 & uVar4 - 1;
                    }
                    else if (uVar4 <= uVar10) {
                        uVar13 = 0;
                        if (uVar4 != 0) {
                            uVar13 = uVar10 / uVar4;
                        }
                        uVar10 = uVar10 - uVar13 * uVar4;
                    }
                    if (uVar10 != uVar12) {
                        return;
                    }
                }
                piVar15 = *piVar15;
            } while (piVar15 != NULL);
        }
    }
    return;
code_r0x077f2e00:
    uVar13 = piVar5[1];
    if (uVar13 == uVar6) {
        if (piVar5[2] == piVar2) {
            iVar11 = *piVar5;
            if (uVar7 < 2) {
                uVar6 = uVar10 & uVar6;
            }
            else if (uVar4 <= uVar6) {
                uVar12 = 0;
                if (uVar4 != 0) {
                    uVar12 = uVar6 / uVar4;
                }
                uVar6 = uVar6 - uVar12 * uVar4;
            }
            piVar3 = *(iVar9 + uVar6 * 8);
            do {
                piVar14 = piVar3;
                piVar3 = *piVar14;
            } while (*piVar14 != piVar5);
            piStack_40 = arg1 + 0x2b8;
            if (piVar14 == piStack_40) {
code_r0x077f2eac:
                if (iVar11 == 0) {
code_r0x077f2ee0:
                    *(iVar9 + uVar6 * 8) = 0;
                    iVar11 = *piVar5;
                    goto code_r0x077f2ee8;
                }
                uVar12 = *(iVar11 + 8);
                if (uVar7 < 2) {
                    uVar13 = uVar12 & uVar10;
                }
                else {
                    uVar13 = uVar12;
                    if (uVar4 <= uVar12) {
                        uVar13 = 0;
                        if (uVar4 != 0) {
                            uVar13 = uVar12 / uVar4;
                        }
                        uVar13 = uVar12 - uVar13 * uVar4;
                    }
                }
                if (uVar13 != uVar6) goto code_r0x077f2ee0;
code_r0x077f2ef0:
                if (uVar7 < 2) {
                    uVar12 = uVar12 & uVar10;
                }
                else if (uVar4 <= uVar12) {
                    uVar7 = 0;
                    if (uVar4 != 0) {
                        uVar7 = uVar12 / uVar4;
                    }
                    uVar12 = uVar12 - uVar7 * uVar4;
                }
                if (uVar12 != uVar6) {
                    *(*(arg1 + 0x2a8) + uVar12 * 8) = piVar14;
                    iVar11 = *piVar5;
                }
            }
            else {
                uVar12 = piVar14[1];
                if (uVar7 < 2) {
                    uVar12 = uVar12 & uVar10;
                }
                else if (uVar4 <= uVar12) {
                    uVar13 = 0;
                    if (uVar4 != 0) {
                        uVar13 = uVar12 / uVar4;
                    }
                    uVar12 = uVar12 - uVar13 * uVar4;
                }
                if (uVar12 != uVar6) goto code_r0x077f2eac;
code_r0x077f2ee8:
                if (iVar11 != 0) {
                    uVar12 = *(iVar11 + 8);
                    goto code_r0x077f2ef0;
                }
            }
            *piVar14 = iVar11;
            *piVar5 = 0;
            uStack_38 = 1;
            *(arg1 + 0x2c0) = *(arg1 + 0x2c0) + -1;
            piStack_48 = piVar5;
            func_0x077f6fa4(&piStack_48);
code_r0x077f2f54:
            if (*(arg1 + 0x250) == piVar2) {
                *(arg1 + 0x250) = 0;
            }
            uVar6 = *(arg1 + 0x810);
            iVar9 = *piVar15;
            uVar4 = piVar15[1];
            uVar17 = CONCAT17(POPCOUNT(uVar6 >> 0x38),
                              CONCAT16(POPCOUNT(uVar6 >> 0x30),
                                       CONCAT15(POPCOUNT(uVar6 >> 0x28),
                                                CONCAT14(POPCOUNT(uVar6 >> 0x20),
                                                         CONCAT13(POPCOUNT(uVar6 >> 0x18),
                                                                  CONCAT12(POPCOUNT(uVar6 >> 0x10),
                                                                           CONCAT11(POPCOUNT(uVar6 >> 8),
                                                                                    POPCOUNT(uVar6))))))));
            uVar16 = NEON_uaddlv(uVar17,1);
            uVar7 = CONCAT62(uVar17 >> 0x10,uVar16) & 0xffffffff;
            if (uVar7 < 2) {
                uVar4 = uVar6 - 1 & uVar4;
            }
            else if (uVar6 <= uVar4) {
                uVar12 = 0;
                if (uVar6 != 0) {
                    uVar12 = uVar4 / uVar6;
                }
                uVar4 = uVar4 - uVar12 * uVar6;
            }
            piVar2 = *(*(arg1 + 0x808) + uVar4 * 8);
            do {
                piVar5 = piVar2;
                piVar2 = *piVar5;
            } while (*piVar5 != piVar15);
            if (piVar5 == arg1 + 0x818) {
code_r0x077f2ff4:
                if (iVar9 == 0) {
code_r0x077f302c:
                    *(*(arg1 + 0x808) + uVar4 * 8) = 0;
                    iVar9 = *piVar15;
                    goto code_r0x077f3034;
                }
                uVar12 = *(iVar9 + 8);
                if (uVar7 < 2) {
                    uVar10 = uVar12 & uVar6 - 1;
                }
                else {
                    uVar10 = uVar12;
                    if (uVar6 <= uVar12) {
                        uVar10 = 0;
                        if (uVar6 != 0) {
                            uVar10 = uVar12 / uVar6;
                        }
                        uVar10 = uVar12 - uVar10 * uVar6;
                    }
                }
                if (uVar10 != uVar4) goto code_r0x077f302c;
            }
            else {
                uVar12 = piVar5[1];
                if (uVar7 < 2) {
                    uVar12 = uVar12 & uVar6 - 1;
                }
                else if (uVar6 <= uVar12) {
                    uVar10 = 0;
                    if (uVar6 != 0) {
                        uVar10 = uVar12 / uVar6;
                    }
                    uVar12 = uVar12 - uVar10 * uVar6;
                }
                if (uVar12 != uVar4) goto code_r0x077f2ff4;
code_r0x077f3034:
                if (iVar9 == 0) goto code_r0x077f3074;
                uVar12 = *(iVar9 + 8);
            }
            if (uVar7 < 2) {
                uVar12 = uVar12 & uVar6 - 1;
            }
            else if (uVar6 <= uVar12) {
                uVar7 = 0;
                if (uVar6 != 0) {
                    uVar7 = uVar12 / uVar6;
                }
                uVar12 = uVar12 - uVar7 * uVar6;
            }
            if (uVar12 != uVar4) {
                *(*(arg1 + 0x808) + uVar12 * 8) = piVar5;
                iVar9 = *piVar15;
            }
code_r0x077f3074:
            *piVar5 = iVar9;
            *piVar15 = 0;
            *(arg1 + 0x820) = *(arg1 + 0x820) + -1;
            func_0x077f4a04(piVar15 + 2);
                    (**0x79f6f50)(piVar15);
            return;
        }
    }
    else {
        if (uVar7 < 2) {
            uVar13 = uVar13 & uVar10;
        }
        else if (uVar4 <= uVar13) {
            uVar1 = 0;
            if (uVar4 != 0) {
                uVar1 = uVar13 / uVar4;
            }
            uVar13 = uVar13 - uVar1 * uVar4;
        }
        if (uVar13 != uVar12) goto code_r0x077f2f54;
    }
    piVar5 = *piVar5;
    if (piVar5 == NULL) goto code_r0x077f2f54;
    goto code_r0x077f2e00;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 