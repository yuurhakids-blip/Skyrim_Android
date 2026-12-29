void fcn.07811aa0(int64_t arg1,int64_t arg2)

{
    int *piVar1;
    char cVar2;
    int64_t *piVar3;
    int iVar4;
    int iVar5;
    int64_t *piVar6;
    uint64_t uVar7;
    uint64_t uVar8;
    ulong *puVar9;
    uint64_t uVar10;
    int64_t iVar11;
    int64_t iVar12;
    uint64_t uVar13;
    uint64_t uVar14;
    int64_t *piVar15;
    uint64_t uVar16;
    uint64_t uVar17;
    ushort uVar18;
    ulong uVar19;
    
    if (arg2 != 0) {
        uVar17 = arg2 & 0xffffffff;
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 8);
        uVar7 = *(arg1 + 0x38);
        if (uVar7 != 0) {
            uVar19 = CONCAT17(POPCOUNT(uVar7 >> 0x38),
                              CONCAT16(POPCOUNT(uVar7 >> 0x30),
                                       CONCAT15(POPCOUNT(uVar7 >> 0x28),
                                                CONCAT14(POPCOUNT(uVar7 >> 0x20),
                                                         CONCAT13(POPCOUNT(uVar7 >> 0x18),
                                                                  CONCAT12(POPCOUNT(uVar7 >> 0x10),
                                                                           CONCAT11(POPCOUNT(uVar7 >> 8),
                                                                                    POPCOUNT(uVar7))))))));
            uVar18 = NEON_uaddlv(uVar19,1);
            uVar8 = CONCAT62(uVar19 >> 0x10,uVar18) & 0xffffffff;
            if (uVar8 < 2) {
                uVar14 = uVar7 - 1 & uVar17;
            }
            else {
                uVar14 = uVar17;
                if (uVar7 <= uVar17) {
                    uVar14 = 0;
                    if (uVar7 != 0) {
                        uVar14 = uVar17 / uVar7;
                    }
                    uVar14 = uVar17 - uVar14 * uVar7;
                }
            }
            iVar11 = *(arg1 + 0x30);
            puVar9 = *(iVar11 + uVar14 * 8);
            if ((puVar9 != NULL) && (piVar6 = *puVar9, piVar6 != NULL)) {
                uVar10 = uVar7 - 1;
code_r0x07811b40:
                uVar13 = piVar6[1];
                if (uVar13 == uVar17) {
                    if (piVar6[2] != arg2) goto code_r0x07811b38;
                    iVar12 = *piVar6;
                    if (uVar8 < 2) {
                        uVar14 = uVar10 & uVar17;
                    }
                    else {
                        uVar14 = uVar17;
                        if (uVar7 <= uVar17) {
                            uVar14 = 0;
                            if (uVar7 != 0) {
                                uVar14 = uVar17 / uVar7;
                            }
                            uVar14 = uVar17 - uVar14 * uVar7;
                        }
                    }
                    piVar3 = *(iVar11 + uVar14 * 8);
                    do {
                        piVar15 = piVar3;
                        piVar3 = *piVar15;
                    } while (*piVar15 != piVar6);
                    if (piVar15 == arg1 + 0x40) {
code_r0x07811bec:
                        if (iVar12 == 0) {
code_r0x07811c20:
                            *(iVar11 + uVar14 * 8) = 0;
                            iVar12 = *piVar6;
                            goto code_r0x07811c28;
                        }
                        uVar13 = *(iVar12 + 8);
                        if (uVar8 < 2) {
                            uVar16 = uVar13 & uVar10;
                        }
                        else {
                            uVar16 = uVar13;
                            if (uVar7 <= uVar13) {
                                uVar16 = 0;
                                if (uVar7 != 0) {
                                    uVar16 = uVar13 / uVar7;
                                }
                                uVar16 = uVar13 - uVar16 * uVar7;
                            }
                        }
                        if (uVar16 != uVar14) goto code_r0x07811c20;
code_r0x07811c30:
                        if (uVar8 < 2) {
                            uVar13 = uVar13 & uVar10;
                        }
                        else if (uVar7 <= uVar13) {
                            uVar8 = 0;
                            if (uVar7 != 0) {
                                uVar8 = uVar13 / uVar7;
                            }
                            uVar13 = uVar13 - uVar8 * uVar7;
                        }
                        if (uVar13 != uVar14) {
                            *(*(arg1 + 0x30) + uVar13 * 8) = piVar15;
                            iVar12 = *piVar6;
                        }
                    }
                    else {
                        uVar13 = piVar15[1];
                        if (uVar8 < 2) {
                            uVar13 = uVar13 & uVar10;
                        }
                        else if (uVar7 <= uVar13) {
                            uVar16 = 0;
                            if (uVar7 != 0) {
                                uVar16 = uVar13 / uVar7;
                            }
                            uVar13 = uVar13 - uVar16 * uVar7;
                        }
                        if (uVar13 != uVar14) goto code_r0x07811bec;
code_r0x07811c28:
                        if (iVar12 != 0) {
                            uVar13 = *(iVar12 + 8);
                            goto code_r0x07811c30;
                        }
                    }
                    *piVar15 = iVar12;
                    *piVar6 = 0;
                    *(arg1 + 0x48) = *(arg1 + 0x48) + -1;
                    /*_ZdlPv*/operator delete(void*)();
                }
                else {
                    if (uVar8 < 2) {
                        uVar13 = uVar13 & uVar10;
                    }
                    else if (uVar7 <= uVar13) {
                        uVar16 = 0;
                        if (uVar7 != 0) {
                            uVar16 = uVar13 / uVar7;
                        }
                        uVar13 = uVar13 - uVar16 * uVar7;
                    }
                    if (uVar13 == uVar14) goto code_r0x07811b38;
                }
            }
        }
code_r0x07811c7c:
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 8);
        piVar1 = arg1 + 0x2b0;
        iVar11 = tpidr_el0;
        if (*(arg1 + 0x2b8) == iVar11) {
            *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
            cVar2 = *(arg1 + 0x268);
        }
        else {
            iVar5 = func_0x07844bc0(0,1,piVar1);
            if (iVar5 != 0) {
                func_0x07844ea0(1,arg1 + 0x2c0);
                iVar5 = 0x40;
                do {
                    if (*piVar1 == 0) {
                        iVar4 = func_0x07844bc0(0,1,piVar1);
                        if (iVar4 == 0) goto code_r0x07811d50;
                    }
                    else {
                        iVar4 = 0;
                    }
                    iVar5 = iVar5 + -1;
                    Yield();
                } while (iVar5 != 0);
                if (iVar4 != 2) goto code_r0x07811d40;
                do {
                    /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x07811d40:
                    iVar5 = func_0x07844d50(2,piVar1);
                } while (iVar5 != 0);
code_r0x07811d50:
                func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
            }
            *(arg1 + 0x2b8) = iVar11;
            *(arg1 + 0x2c4) = 1;
            cVar2 = *(arg1 + 0x268);
        }
        if (cVar2 != '\0') {
            func_0x078139e8(arg1 + 0x268);
        }
        piVar6 = *(arg1 + 0x2d0);
        iVar11 = piVar6[2];
        uVar7 = iVar11 + 0x30;
        if (piVar6[1] < uVar7) {
            piVar6 = func_0x07812908(arg1 + 0x268,0x100000);
            *(*(arg1 + 0x2d0) + 0x30) = piVar6;
            *(*(arg1 + 0x2d0) + 0x28) = 1;
            *(arg1 + 0x2d0) = piVar6;
            iVar11 = piVar6[2];
            uVar7 = iVar11 + 0x30;
        }
        piVar6[2] = uVar7;
        puVar9 = *piVar6 + iVar11;
        *(puVar9 + 1) = 0x30;
        *(puVar9 + 4) = 0x30;
        puVar9[2] = arg1;
        puVar9[3] = uVar17;
        *puVar9 = 0x7817154;
        *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
        