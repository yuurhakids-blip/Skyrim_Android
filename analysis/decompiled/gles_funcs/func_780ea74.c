int fcn.0780ea74(int64_t arg1,int64_t arg2,int64_t arg3)

{
    ulong *puVar1;
    char cVar2;
    uint64_t uVar3;
    int iVar4;
    int iVar5;
    int iVar6;
    int *piVar7;
    uint64_t uVar8;
    uint64_t uVar9;
    int64_t *piVar10;
    int64_t *piVar11;
    int64_t iVar12;
    int64_t *piVar13;
    uint64_t uVar14;
    uint64_t uVar15;
    uint64_t uVar16;
    uint64_t uVar17;
    uint32_t uVar18;
    uint32_t uVar19;
    ushort uVar20;
    ulong uVar21;
    int iStack_60;
    uchar uStack_59;
    int *piStack_58;
    
    uVar16 = arg3 & 0xffffffff;
    uVar17 = arg2 & 0xffffffff;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x560);
    if (*(arg1 + 0x590) == *(arg1 + 0x598)) {
        iVar6 = *(arg1 + 0x588);
        *(arg1 + 0x588) = iVar6 + 1;
    }
    else {
        piVar7 = *(arg1 + 0x598) + -4;
        iVar6 = *piVar7;
        *(arg1 + 0x598) = piVar7;
    }
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x560);
    iStack_60 = iVar6;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x600);
    uVar8 = *(arg1 + 0x240);
    if (uVar8 == 0) {
        uVar18 = 0xfffff;
    }
    else {
        uVar21 = CONCAT17(POPCOUNT(uVar8 >> 0x38),
                          CONCAT16(POPCOUNT(uVar8 >> 0x30),
                                   CONCAT15(POPCOUNT(uVar8 >> 0x28),
                                            CONCAT14(POPCOUNT(uVar8 >> 0x20),
                                                     CONCAT13(POPCOUNT(uVar8 >> 0x18),
                                                              CONCAT12(POPCOUNT(uVar8 >> 0x10),
                                                                       CONCAT11(POPCOUNT(uVar8 >> 8),POPCOUNT(uVar8))))
                                                    ))));
        uVar20 = NEON_uaddlv(uVar21,1);
        uVar9 = CONCAT62(uVar21 >> 0x10,uVar20) & 0xffffffff;
        if (uVar9 < 2) {
            uVar15 = uVar8 - 1 & uVar17;
        }
        else {
            uVar15 = uVar17;
            if (uVar8 <= uVar17) {
                uVar15 = 0;
                if (uVar8 != 0) {
                    uVar15 = uVar17 / uVar8;
                }
                uVar15 = uVar17 - uVar15 * uVar8;
            }
        }
        iVar12 = *(arg1 + 0x238);
        piVar10 = *(iVar12 + uVar15 * 8);
        piVar11 = NULL;
        if ((piVar10 != NULL) && (piVar11 = *piVar10, piVar11 != NULL)) {
            do {
                uVar14 = piVar11[1];
                if (uVar14 == uVar17) {
                    if (piVar11[2] == arg2) break;
                }
                else {
                    if (uVar9 < 2) {
                        uVar14 = uVar14 & uVar8 - 1;
                    }
                    else if (uVar8 <= uVar14) {
                        uVar3 = 0;
                        if (uVar8 != 0) {
                            uVar3 = uVar14 / uVar8;
                        }
                        uVar14 = uVar14 - uVar3 * uVar8;
                    }
                    if (uVar14 != uVar15) {
                        piVar11 = NULL;
                        break;
                    }
                }
                piVar11 = *piVar11;
            } while (piVar11 != NULL);
        }
        if (uVar9 < 2) {
            uVar17 = uVar8 - 1 & uVar16;
        }
        else {
            uVar17 = uVar16;
            if (uVar8 <= uVar16) {
                uVar17 = 0;
                if (uVar8 != 0) {
                    uVar17 = uVar16 / uVar8;
                }
                uVar17 = uVar16 - uVar17 * uVar8;
            }
        }
        piVar13 = *(iVar12 + uVar17 * 8);
        piVar10 = NULL;
        if ((piVar13 != NULL) && (piVar10 = *piVar13, piVar10 != NULL)) {
            do {
                uVar15 = piVar10[1];
                if (uVar15 == uVar16) {
                    if (piVar10[2] == arg3) break;
                }
                else {
                    if (uVar9 < 2) {
                        uVar15 = uVar15 & uVar8 - 1;
                    }
                    else if (uVar8 <= uVar15) {
                        uVar14 = 0;
                        if (uVar8 != 0) {
                            uVar14 = uVar15 / uVar8;
                        }
                        uVar15 = uVar15 - uVar14 * uVar8;
                    }
                    if (uVar15 != uVar17) {
                        piVar10 = NULL;
                        break;
                    }
                }
                piVar10 = *piVar10;
            } while (piVar10 != NULL);
        }
        if (piVar11 == NULL) {
            uVar18 = 0xfffff;
        }
        else {
            uVar18 = *(piVar11 + 0x14);
        }
        if (piVar10 != NULL) {
            uVar19 = *(piVar10 + 0x14);
            goto code_r0x0780ec48;
        }
    }
    uVar19 = 0xfffff;
code_r0x0780ec48:
    piStack_58 = &iStack_60;
    iVar12 = func_0x077fed54(arg1 + 0x238,&iStack_60,*0x79f5fd8,&piStack_58,&uStack_59);
    *(iVar12 + 0x14) = uVar19 | uVar18;
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x600);
    iVar6 = iStack_60;
    piVar7 = arg1 + 0x2b0;
    iVar12 = tpidr_el0;
    piStack_58 = piVar7;
    if (*(arg1 + 0x2b8) == iVar12) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar2 = *(arg1 + 0x268);
    }
    else {
        iVar4 = func_0x07844bc0(0,1,piVar7);
        if (iVar4 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar4 = 0x40;
            do {
                if (*piVar7 == 0) {
                    iVar5 = func_0x07844bc0(0,1,piVar7);
                    if (iVar5 == 0) goto code_r0x0780ed60;
                }
                else {
                    iVar5 = 0;
                }
                iVar4 = iVar4 + -1;
                Yield();
            } while (iVar4 != 0);
            if (iVar5 != 2) goto code_r0x0780ed50;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar7,0x80,2,0,0,0);
code_r0x0780ed50:
                iVar4 = func_0x07844d50(2,piVar7);
            } while (iVar4 != 0);
code_r0x0780ed60:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar12;
        *(arg1 + 0x2c4) = 1;
        cVar2 = *(arg1 + 0x268);
    }
    if (cVar2 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar11 = *(arg1 + 0x2d0);
    iVar12 = piVar11[2];
    uVar16 = iVar12 + 0x30;
    if (piVar11[1] < uVar16) {
        piVar11 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar11;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar11;
        iVar12 = piVar11[2];
        uVar16 = iVar12 + 0x30;
    }
    piVar11[2] = uVar16;
    puVar1 = *piVar11 + iVar12;
    *(puVar1 + 1) = 0x30;
    *(puVar1 + 5) = 0x30;
    puVar1[2] = arg1;
    *(puVar1 + 3) = iVar6;
    *(puVar1 + 0x1c) = arg2;
    *(puVar1 + 4) = arg3;
    *puVar1 = 0x7816a98;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    