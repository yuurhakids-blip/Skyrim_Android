ulong fcn.0780b508(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                  int64_t arg8)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    uint32_t uVar4;
    int iVar5;
    int iVar6;
    int64_t *piVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    ulong *puVar10;
    int64_t iVar11;
    ulong uVar12;
    ulong uStack_80;
    ulong uStack_78;
    ulong uStack_70;
    int *piStack_68;
    int64_t var_8h;
    
    uStack_80 = 0;
    uStack_78 = 0;
    uStack_70 = 0;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x5a8);
    if ((arg2 == 0) || ((*(arg1 + 0x5d8) - *(arg1 + 0x5d0) >> 3) * -0x5555555555555555 < (arg2 & 0xffffffffU))) {
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
        return 0;
    }
    uVar4 = arg2 - 1;
    puVar10 = *(arg1 + 0x5d0) + uVar4 * 0x18;
    uStack_70 = puVar10[2];
    uStack_78 = puVar10[1];
    uStack_80 = *puVar10;
    iVar6 = *(*(arg1 + 0x5e8) + uVar4 * 4);
    cVar3 = *(*(arg1 + 0x70) + uVar4);
    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
    if (uStack_70 == 0) {
        return 0;
    }
    if (iVar6 == 0) {
        return 0;
    }
    if ((*(arg1 + 0x8c) != '\0') && (uStack_70._4_1_ != '\0')) {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        if (*(arg1 + 0x1e8) != 0) {
            func_0x0781614c(arg1 + 0xb8,arg2 & 0xffffffff,0);
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
    }
    piVar7 = (**(**(arg1 + 0x260) + 0x250))
                       (*(arg1 + 0x260),arg2 & 0xffffffff,&uStack_80,arg3 & 0xffffffff,arg4 & 0xffffffff,arg5,arg6
                        ,arg7 & 0xffffffff,arg8);
    puVar10 = *0x79f5fc0;
    if (piVar7 == NULL) {
        return 0;
    }
    if (**0x79f5fc0 != NULL) {
        (***0x79f5fc0)(1);
    }
    (**(*piVar7 + 0x10))(piVar7);
    if (cVar3 != '\0') {
        piVar1 = arg1 + 0x2b0;
        iVar11 = tpidr_el0;
        piStack_68 = piVar1;
        if (*(arg1 + 0x2b8) == iVar11) {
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
                        if (iVar5 == 0) goto code_r0x0780b814;
                    }
                    else {
                        iVar5 = 0;
                    }
                    iVar6 = iVar6 + -1;
                    Yield();
                } while (iVar6 != 0);
                if (iVar5 == 2) goto code_r0x0780b7e4;
                while (iVar6 = func_0x07844d50(2,piVar1), iVar6 != 0) {
code_r0x0780b7e4:
                    /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
                }
code_r0x0780b814:
                func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
            }
            *(arg1 + 0x2b8) = iVar11;
            *(arg1 + 0x2c4) = 1;
            cVar3 = *(arg1 + 0x268);
        }
        if (cVar3 != '\0') {
            func_0x078139e8(arg1 + 0x268);
        }
        piVar8 = *(arg1 + 0x2d0);
        iVar11 = piVar8[2];
        uVar9 = iVar11 + 0x30;
        if (piVar8[1] < uVar9) {
            piVar8 = func_0x07812908(arg1 + 0x268,0x100000);
            *(*(arg1 + 0x2d0) + 0x30) = piVar8;
            *(*(arg1 + 0x2d0) + 0x28) = 1;
            *(arg1 + 0x2d0) = piVar8;
            iVar11 = piVar8[2];
            uVar9 = iVar11 + 0x30;
        }
        piVar8[2] = uVar9;
        puVar2 = *piVar8 + iVar11;
        *(puVar2 + 1) = 0x30;
        *(puVar2 + 4) = 0x30;
        puVar2[2] = arg1;
        puVar2[3] = piVar7;
        *puVar2 = 0x781628c;
        *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
        