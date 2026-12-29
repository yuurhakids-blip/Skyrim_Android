uint32_t fcn.0780adc8(int64_t arg1,int64_t arg2)

{
    int *piVar1;
    char cVar2;
    int iVar3;
    int iVar4;
    int iVar5;
    int64_t iVar6;
    uint64_t uVar7;
    int64_t *piVar8;
    uint32_t *puVar9;
    int64_t iVar10;
    ulong uVar11;
    uint64_t uVar12;
    ulong *puVar13;
    uint32_t uVar14;
    ulong uVar15;
    ulong uVar16;
    int64_t var_18h;
    
    iVar6 = /*SDL_ThreadID*/SDL_ThreadID();
    if (iVar6 != *(arg1 + 0x328)) {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x650);
        if (*0x8b01158 == 0) {
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
            return 0;
        }
        uVar7 = func_0x07807cb4();
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x650);
        if ((uVar7 & 1) == 0) {
            return 0;
        }
    }
    iVar3 = (**(**(arg1 + 0x260) + 0x268))(*(arg1 + 0x260),arg2);
    if (iVar3 == 0) {
        return 0;
    }
    func_0x07815c4c(arg1,0);
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x4d0);
    if (*(arg1 + 0x500) == *(arg1 + 0x508)) {
        uVar14 = *(arg1 + 0x4f8);
        *(arg1 + 0x4f8) = uVar14 + 1;
    }
    else {
        puVar9 = *(arg1 + 0x508) + -4;
        uVar14 = *puVar9;
        *(arg1 + 0x508) = puVar9;
    }
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x4d0);
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x5a8);
    uVar7 = uVar14;
    iVar10 = *(arg1 + 0x5d8) - *(arg1 + 0x5d0) >> 3;
    iVar6 = uVar7 + iVar10 * 0x5555555555555555;
    if (iVar10 * -0x5555555555555555 <= uVar7 && iVar6 != 0) {
        func_0x07815f2c(arg1 + 0x5d0,iVar6);
        uVar12 = *(arg1 + 0x5f0) - *(arg1 + 0x5e8) >> 2;
        if (uVar7 < uVar12 || uVar7 - uVar12 == 0) {
            if (uVar7 < uVar12) {
                *(arg1 + 0x5f0) = *(arg1 + 0x5e8) + uVar7 * 4;
            }
        }
        else {
            func_0x077d35bc(arg1 + 0x5e8,uVar7 - uVar12);
        }
        iVar6 = *(arg1 + 0x70);
        uVar12 = *(arg1 + 0x78) - iVar6;
        if (uVar7 < uVar12 || uVar7 - uVar12 == 0) {
            if (uVar7 < uVar12) {
                *(arg1 + 0x78) = iVar6 + uVar7;
            }
        }
        else {
            func_0x077d3704(arg1 + 0x70,uVar7 - uVar12);
        }
    }
    uVar7 = uVar14 - 1;
    puVar13 = *(arg1 + 0x5d0) + uVar7 * 0x18;
    uVar15 = *(arg2 + 8);
    uVar11 = *arg2;
    puVar13[2] = *(arg2 + 0x10);
    puVar13[1] = uVar15;
    *puVar13 = uVar11;
    *(*(arg1 + 0x5e8) + uVar7 * 4) = iVar3;
    *(*(arg1 + 0x70) + uVar7) = 0;
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
    uVar16 = *(arg2 + 8);
    uVar15 = *arg2;
    uVar11 = *(arg2 + 0x10);
    piVar1 = arg1 + 0x2b0;
    iVar6 = tpidr_el0;
    if (*(arg1 + 0x2b8) == iVar6) {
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
                    iVar5 = func_0x07844bc0(0,1,piVar1);
                    if (iVar5 == 0) goto code_r0x0780b060;
                }
                else {
                    iVar5 = 0;
                }
                iVar4 = iVar4 + -1;
                Yield();
            } while (iVar4 != 0);
            if (iVar5 != 2) goto code_r0x0780b050;
            do {
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
code_r0x0780b050:
                iVar4 = func_0x07844d50(2,piVar1);
            } while (iVar4 != 0);
code_r0x0780b060:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar6;
        *(arg1 + 0x2c4) = 1;
        cVar2 = *(arg1 + 0x268);
    }
    if (cVar2 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar8 = *(arg1 + 0x2d0);
    iVar6 = piVar8[2];
    uVar7 = iVar6 + 0x40;
    if (piVar8[1] < uVar7) {
        piVar8 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar8;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar8;
        iVar6 = piVar8[2];
        uVar7 = iVar6 + 0x40;
    }
    piVar8[2] = uVar7;
    puVar13 = *piVar8 + iVar6;
    *(puVar13 + 0x2c) = uVar11;
    *(puVar13 + 1) = 0x40;
    *(puVar13 + 0x34) = iVar3;
    *(puVar13 + 7) = 0x40;
    puVar13[2] = arg1;
    *(puVar13 + 3) = uVar14;
    *(puVar13 + 0x24) = uVar16;
    *(puVar13 + 0x1c) = uVar15;
    *puVar13 = 0x78160e0;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    