bool fcn.0780f374(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    bool bVar1;
    int iVar2;
    uint64_t uVar3;
    int64_t iVar4;
    uint64_t uVar5;
    uint64_t uVar6;
    uint64_t uVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    uint64_t uVar10;
    ushort uVar11;
    ulong uVar12;
    int64_t var_1ch;
    uint uStack_44;
    uint32_t uStack_28;
    uint32_t uStack_24;
    
    uVar10 = arg2 & 0xffffffff;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x600);
    uVar5 = *(arg1 + 0x630);
    if (uVar5 != 0) {
        uVar12 = CONCAT17(POPCOUNT(uVar5 >> 0x38),
                          CONCAT16(POPCOUNT(uVar5 >> 0x30),
                                   CONCAT15(POPCOUNT(uVar5 >> 0x28),
                                            CONCAT14(POPCOUNT(uVar5 >> 0x20),
                                                     CONCAT13(POPCOUNT(uVar5 >> 0x18),
                                                              CONCAT12(POPCOUNT(uVar5 >> 0x10),
                                                                       CONCAT11(POPCOUNT(uVar5 >> 8),POPCOUNT(uVar5))))
                                                    ))));
        uVar11 = NEON_uaddlv(uVar12,1);
        uVar6 = CONCAT62(uVar12 >> 0x10,uVar11) & 0xffffffff;
        if (uVar6 < 2) {
            uVar7 = uVar5 - 1 & uVar10;
        }
        else {
            uVar7 = uVar10;
            if (uVar5 <= uVar10) {
                uVar7 = 0;
                if (uVar5 != 0) {
                    uVar7 = uVar10 / uVar5;
                }
                uVar7 = uVar10 - uVar7 * uVar5;
            }
        }
        piVar8 = *(*(arg1 + 0x628) + uVar7 * 8);
        if ((piVar8 != NULL) && (piVar8 = *piVar8, piVar8 != NULL)) {
            do {
                uVar9 = piVar8[1];
                if (uVar9 == uVar10) {
                    if (piVar8[2] == arg2) {
                        iVar2 = *(piVar8 + 0x14);
                        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x600);
                        if (iVar2 == 0) {
                            return false;
                        }
                        iVar4 = /*SDL_ThreadID*/SDL_ThreadID();
                        if (iVar4 != *(arg1 + 0x328)) {
                            /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x650);
                            if (*0x8b01158 == 0) {
                                arg1 = arg1 + 0x650;
                                goto code_r0x0780f450;
                            }
                            uVar5 = func_0x07807cb4();
                            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
                            if ((uVar5 & 1) == 0) {
                                return false;
                            }
                        }
                        uStack_24 = 0;
                        