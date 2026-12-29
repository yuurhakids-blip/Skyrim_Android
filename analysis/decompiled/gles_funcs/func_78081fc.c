void fcn.078081fc(int64_t arg1)

{
    int *piVar1;
    char cVar2;
    int iVar3;
    int iVar4;
    int64_t iVar5;
    uint64_t uVar6;
    int64_t iVar7;
    int64_t *piVar8;
    ulong *puVar9;
    ulong *puVar10;
    ulong *puVar11;
    int64_t iVar12;
    int64_t var_18h;
    ulong uStack_58;
    int *piStack_50;
    int64_t iStack_48;
    int64_t iStack_28;
    
    if (*(arg1 + 800) == 0) {
        if (*(arg1 + 0x260) != NULL) {
            (**(**(arg1 + 0x260) + 8))();
        }
    }
    else {
        iStack_28 = arg1;
        iVar5 = /*SDL_ThreadID*/SDL_ThreadID();
        if (iVar5 == *(arg1 + 0x328)) {
            if (*(arg1 + 0x260) != NULL) {
                (**(**(arg1 + 0x260) + 8))();
            }
            *(arg1 + 0x260) = 0;
        }
        else {
            if (*(arg1 + 0x8c) != '\0') {
                /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
                func_0x07812c48(arg1 + 0xb8);
                /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
            }
            piVar1 = arg1 + 0x2b0;
            iVar5 = tpidr_el0;
            uStack_58 = 0;
            piStack_50 = piVar1;
            if (*(arg1 + 0x2b8) == iVar5) {
                *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
                cVar2 = *(arg1 + 0x268);
            }
            else {
                iVar4 = func_0x07844bc0(0,1,piVar1);
                if (iVar4 != 0) {
                    func_0x07844ea0(1,arg1 + 0x2c0);
                    iVar4 = 0x40;
                    do {
                        if (*piVar1 == 0) {
                            iVar3 = func_0x07844bc0(0,1,piVar1);
                            if (iVar3 == 0) goto code_r0x07808370;
                        }
                        else {
                            iVar3 = 0;
                        }
                        iVar4 = iVar4 + -1;
                        Yield();
                    } while (iVar4 != 0);
                    if (iVar3 != 2) goto code_r0x0780833c;
                    do {
                        /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780833c:
                        iVar4 = func_0x07844d50(2,piVar1);
                    } while (iVar4 != 0);
code_r0x07808370:
                    func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
                }
                *(arg1 + 0x2b8) = iVar5;
                *(arg1 + 0x2c4) = 1;
                cVar2 = *(arg1 + 0x268);
            }
            if (cVar2 != '\0') {
                func_0x078139e8(arg1 + 0x268);
            }
            piVar8 = *(arg1 + 0x2d0);
            iVar5 = piVar8[2];
            uVar6 = iVar5 + 0x30;
            if (piVar8[1] < uVar6) {
                piVar8 = func_0x07812908(arg1 + 0x268,0x100000);
                *(*(arg1 + 0x2d0) + 0x30) = piVar8;
                *(*(arg1 + 0x2d0) + 0x28) = 1;
                *(arg1 + 0x2d0) = piVar8;
                iVar5 = piVar8[2];
                uVar6 = iVar5 + 0x30;
            }
            piVar8[2] = uVar6;
            puVar9 = *piVar8 + iVar5;
            puVar9[2] = &uStack_58 + 4;
            puVar9[3] = &iStack_28;
            puVar9[4] = &uStack_58;
            *(puVar9 + 1) = 0x30;
            *(puVar9 + 5) = 0x30;
            *puVar9 = 0x7813b38;
            *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
            