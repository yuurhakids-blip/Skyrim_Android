uint fcn.07812560(int64_t arg1,int64_t arg2)

{
    uint64_t uVar1;
    uint64_t uVar2;
    uint64_t uVar3;
    int64_t *piVar4;
    uint64_t uVar5;
    uint uVar6;
    uint64_t uVar7;
    ushort uVar8;
    ulong uVar9;
    uint64_t uVar10;
    
    if (arg2 == 0) {
        uVar6 = 1;
    }
    else {
        uVar7 = arg2 & 0xffffffff;
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 8);
        uVar2 = *(arg1 + 0x38);
        if (uVar2 != 0) {
            uVar9 = CONCAT17(POPCOUNT(uVar2 >> 0x38),
                             CONCAT16(POPCOUNT(uVar2 >> 0x30),
                                      CONCAT15(POPCOUNT(uVar2 >> 0x28),
                                               CONCAT14(POPCOUNT(uVar2 >> 0x20),
                                                        CONCAT13(POPCOUNT(uVar2 >> 0x18),
                                                                 CONCAT12(POPCOUNT(uVar2 >> 0x10),
                                                                          CONCAT11(POPCOUNT(uVar2 >> 8),POPCOUNT(uVar2)
                                                                                  )))))));
            uVar8 = NEON_uaddlv(uVar9,1);
            uVar10 = CONCAT62(uVar9 >> 0x10,uVar8);
            if ((uVar10 & 0xffffffff) < 2) {
                uVar3 = uVar2 - 1 & uVar7;
            }
            else {
                uVar3 = uVar7;
                if (uVar2 <= uVar7) {
                    uVar3 = 0;
                    if (uVar2 != 0) {
                        uVar3 = uVar7 / uVar2;
                    }
                    uVar3 = uVar7 - uVar3 * uVar2;
                }
            }
            piVar4 = *(*(arg1 + 0x30) + uVar3 * 8);
            if ((piVar4 != NULL) && (piVar4 = *piVar4, piVar4 != NULL)) {
                do {
                    uVar5 = piVar4[1];
                    if (uVar5 == uVar7) {
                        if (piVar4[2] == arg2) {
                            if (*(piVar4 + 0x1c) == '\0') {
                                uVar6 = 0xffffffff;
                            }
                            else {
                                uVar6 = *(piVar4 + 0x14);
                            }
                            goto code_r0x07812634;
                        }
                    }
                    else {
                        if ((uVar10 & 0xffffffff) < 2) {
                            uVar5 = uVar5 & uVar2 - 1;
                        }
                        else if (uVar2 <= uVar5) {
                            uVar1 = 0;
                            if (uVar2 != 0) {
                                uVar1 = uVar5 / uVar2;
                            }
                            uVar5 = uVar5 - uVar1 * uVar2;
                        }
                        if (uVar5 != uVar3) break;
                    }
                    piVar4 = *piVar4;
                } while (piVar4 != NULL);
            }
        }
        uVar6 = 1;
code_r0x07812634:
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 8);
    }
    return uVar6;
}

| ?== x86 `e asm.arch`  strcmp two strings
| ?== x86 `e asm.arch`  strcmp two strings
| ?== x86 `e asm.arch`  strcmp two strings


void 