void fcn.07812124(int64_t arg1,int64_t arg2)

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
    uint64_t uVar13;
    ushort uVar14;
    ulong uVar15;
    
    if (arg2 != 0) {
        uVar13 = arg2 & 0xffffffff;
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 8);
        uVar7 = *(arg1 + 0x38);
        if (uVar7 != 0) {
            uVar15 = CONCAT17(POPCOUNT(uVar7 >> 0x38),
                              CONCAT16(POPCOUNT(uVar7 >> 0x30),
                                       CONCAT15(POPCOUNT(uVar7 >> 0x28),
                                                CONCAT14(POPCOUNT(uVar7 >> 0x20),
                                                         CONCAT13(POPCOUNT(uVar7 >> 0x18),
                                                                  CONCAT12(POPCOUNT(uVar7 >> 0x10),
                                                                           CONCAT11(POPCOUNT(uVar7 >> 8),
                                                                                    POPCOUNT(uVar7))))))));
            uVar14 = NEON_uaddlv(uVar15,1);
            uVar9 = CONCAT62(uVar15 >> 0x10,uVar14) & 0xffffffff;
            if (uVar9 < 2) {
                uVar10 = uVar7 - 1 & uVar13;
            }
            else {
                uVar10 = uVar13;
                if (uVar7 <= uVar13) {
                    uVar10 = 0;
                    if (uVar7 != 0) {
                        uVar10 = uVar13 / uVar7;
                    }
                    uVar10 = uVar13 - uVar10 * uVar7;
                }
            }
            piVar11 = *(*(arg1 + 0x30) + uVar10 * 8);
            if ((piVar11 != NULL) && (piVar11 = *piVar11, piVar11 != NULL)) {
                do {
                    uVar12 = piVar11[1];
                    if (uVar12 == uVar13) {
                        if (piVar11[2] == arg2) {
                            *(piVar11 + 3) = piVar11[3] + 1;
                            break;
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
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 8);
        