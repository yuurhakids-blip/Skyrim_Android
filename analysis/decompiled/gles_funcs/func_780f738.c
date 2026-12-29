void fcn.0780f738(int64_t arg1,int64_t arg2)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    uint64_t uVar4;
    int iVar5;
    int iVar6;
    uint64_t uVar7;
    int64_t iVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    int64_t *piVar11;
    uint64_t uVar12;
    uint uVar13;
    uint64_t uVar14;
    ushort uVar15;
    ulong uVar16;
    
    uVar14 = arg2 & 0xffffffff;
    if (*(arg1 + 0x8c) != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x600);
        uVar7 = *(arg1 + 0x240);
        if (uVar7 != 0) {
            uVar16 = CONCAT17(POPCOUNT(uVar7 >> 0x38),
                              CONCAT16(POPCOUNT(uVar7 >> 0x30),
                                       CONCAT15(POPCOUNT(uVar7 >> 0x28),
                                                CONCAT14(POPCOUNT(uVar7 >> 0x20),
                                                         CONCAT13(POPCOUNT(uVar7 >> 0x18),
                                                                  CONCAT12(POPCOUNT(uVar7 >> 0x10),
                                                                           CONCAT11(POPCOUNT(uVar7 >> 8),
                                                                                    POPCOUNT(uVar7))))))));
            uVar15 = NEON_uaddlv(uVar16,1);
            uVar9 = CONCAT62(uVar16 >> 0x10,uVar15) & 0xffffffff;
            if (uVar9 < 2) {
                uVar10 = uVar7 - 1 & uVar14;
            }
            else {
                uVar10 = uVar14;
                if (uVar7 <= uVar14) {
                    uVar10 = 0;
                    if (uVar7 != 0) {
                        uVar10 = uVar14 / uVar7;
                    }
                    uVar10 = uVar14 - uVar10 * uVar7;
                }
            }
            piVar11 = *(*(arg1 + 0x238) + uVar10 * 8);
            if ((piVar11 != NULL) && (piVar11 = *piVar11, piVar11 != NULL)) {
                do {
                    uVar12 = piVar11[1];
                    if (uVar12 == uVar14) {
                        if (piVar11[2] == arg2) {
                            uVar13 = *(piVar11 + 0x14);
                            goto code_r0x0780f824;
                        }
                    }
                    else {
                        if (uVar9 < 2) {
                            uVar12 = uVar12 & uVar7 - 1;
                        }
                        else if (uVar7 <= uVar12) {
                            uVar4 = 0;
                            if (uVar7 != 0) {
                                uVar4 = uVar12 / uVar7;
                            }
                            uVar12 = uVar12 - uVar4 * uVar7;
                        }
                        if (uVar12 != uVar10) break;
                    }
                    piVar11 = *piVar11;
                } while (piVar11 != NULL);
            }
        }
        uVar13 = 0xfffff;
code_r0x0780f824:
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x600);
        *(arg1 + 0x144) = uVar13;
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
    }
    piVar1 = arg1 + 0x2b0;
    iVar8 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar8) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar3 = *(arg1 + 0x268);
    }
    else {
        iVar6 = func_0x07844bc0(0,1,piVar1);
        if (iVar6 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar6 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar5 = func_0x07844bc0(0,1,piVar1);
                    if (iVar5 == 0) goto code_r0x0780f924;
                }
                else {
                    iVar5 = 0;
                }
                iVar6 = iVar6 + -1;
                Yield();
            } while (iVar6 != 0);
            if (iVar5 != 2) goto code_r0x0780f914;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780f914:
                iVar6 = func_0x07844d50(2,piVar1);
            } while (iVar6 != 0);
code_r0x0780f924:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar8;
        *(arg1 + 0x2c4) = 1;
        cVar3 = *(arg1 + 0x268);
    }
    if (cVar3 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar11 = *(arg1 + 0x2d0);
    iVar8 = piVar11[2];
    uVar7 = iVar8 + 0x30;
    if (piVar11[1] < uVar7) {
        piVar11 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar11;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar11;
        iVar8 = piVar11[2];
        uVar7 = iVar8 + 0x30;
    }
    piVar11[2] = uVar7;
    puVar2 = *piVar11 + iVar8;
    *(puVar2 + 1) = 0x30;
    *(puVar2 + 4) = 0x30;
    puVar2[2] = arg1;
    puVar2[3] = uVar14;
    *puVar2 = 0x7816b00;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    