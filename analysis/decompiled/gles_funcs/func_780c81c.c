uint8_t fcn.0780c81c(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7)

{
    int *piVar1;
    ulong *puVar2;
    char cVar3;
    uint8_t uVar4;
    int iVar5;
    int iVar6;
    int64_t iVar7;
    int64_t *piVar8;
    uint64_t uVar9;
    int64_t iVar10;
    int64_t iVar11;
    int32_t var_bp_18h;
    int8_t var_1ch;
    int64_t iStack_a0;
    uint uStack_98;
    uint uStack_94;
    uint uStack_90;
    uchar uStack_8c;
    ulong uStack_88;
    ulong uStack_80;
    ulong uStack_78;
    int64_t iStack_70;
    uint uStack_68;
    int *piStack_60;
    int64_t iStack_58;
    int iStack_38;
    uint32_t uStack_34;
    int64_t var_10h;
    int64_t var_bp_8h;
    
    uStack_68 = arg7;
    uStack_90 = arg4;
    uStack_94 = arg3;
    uStack_98 = arg2;
    if (arg5 == 0) {
        uStack_88 = 0;
        uStack_80 = 0;
        uStack_78 = 0;
    }
    else {
        uStack_80 = *(arg5 + 8);
        uStack_88 = *arg5;
        uStack_78 = *(arg5 + 0x10);
    }
    uStack_8c = arg5 != 0;
    iStack_a0 = arg1;
    iStack_70 = arg6;
    iVar7 = /*SDL_ThreadID*/SDL_ThreadID();
    if (iVar7 == *(arg1 + 0x328)) {
        puVar2 = &uStack_88;
        if (arg5 == 0) {
            puVar2 = NULL;
        }
        uVar4 = (**(**(arg1 + 0x260) + 200))
                          (*(arg1 + 0x260),arg2 & 0xffffffff,arg3 & 0xffffffff,arg4 & 0xffffffff,puVar2,arg6,
                           arg7 & 0xffffffff);
    }
    else {
        if (*(arg1 + 0x8c) != '\0') {
            /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
            func_0x07812c48(arg1 + 0xb8);
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
        }
        piVar1 = arg1 + 0x2b0;
        uStack_34 = uStack_34 & 0xffffff00;
        iVar7 = tpidr_el0;
        iStack_38 = 0;
        piStack_60 = piVar1;
        if (*(arg1 + 0x2b8) == iVar7) {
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
                        if (iVar5 == 0) goto code_r0x0780c9e8;
                    }
                    else {
                        iVar5 = 0;
                    }
                    iVar6 = iVar6 + -1;
                    Yield();
                } while (iVar6 != 0);
                if (iVar5 == 2) goto code_r0x0780c9b8;
                while (iVar6 = func_0x07844d50(2,piVar1), iVar6 != 0) {
code_r0x0780c9b8:
                    /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
                }
code_r0x0780c9e8:
                func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
            }
            *(arg1 + 0x2b8) = iVar7;
            *(arg1 + 0x2c4) = 1;
            cVar3 = *(arg1 + 0x268);
        }
        if (cVar3 != '\0') {
            func_0x078139e8(arg1 + 0x268);
        }
        piVar8 = *(arg1 + 0x2d0);
        iVar7 = piVar8[2];
        uVar9 = iVar7 + 0x30;
        if (piVar8[1] < uVar9) {
            piVar8 = func_0x07812908(arg1 + 0x268,0x100000);
            *(*(arg1 + 0x2d0) + 0x30) = piVar8;
            *(*(arg1 + 0x2d0) + 0x28) = 1;
            *(arg1 + 0x2d0) = piVar8;
            iVar7 = piVar8[2];
            uVar9 = iVar7 + 0x30;
        }
        piVar8[2] = uVar9;
        puVar2 = *piVar8 + iVar7;
        puVar2[2] = &uStack_34;
        puVar2[3] = &iStack_a0;
        puVar2[4] = &iStack_38;
        *(puVar2 + 1) = 0x30;
        *(puVar2 + 5) = 0x30;
        *puVar2 = 0x7816338;
        *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
        