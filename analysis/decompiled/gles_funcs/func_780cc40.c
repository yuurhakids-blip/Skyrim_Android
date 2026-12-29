ulong fcn.0780cc40(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                  int64_t arg8,int64_t arg_60h,int8_t arg_68h)

{
    int *piVar1;
    ulong *puVar2;
    bool bVar3;
    char cVar4;
    char cVar5;
    uint32_t uVar6;
    bool bVar7;
    int iVar8;
    int iVar9;
    int iVar10;
    int64_t *piVar11;
    uint64_t uVar12;
    uint uVar13;
    uint32_t uVar14;
    int64_t iVar15;
    int iVar16;
    uint uVar17;
    uint uVar18;
    bool bVar19;
    uint8_t uVar20;
    uint32_t uVar21;
    int *in_stack_00000000;
    uint8_t in_stack_00000008;
    ulong uStack_b0;
    ulong uStack_a8;
    ulong uStack_98;
    int iStack_90;
    int iStack_8c;
    ulong uStack_80;
    uint32_t uStack_78;
    uint8_t uStack_74;
    uint uStack_70;
    unkbyte3 Stack_6c;
    ushort uStack_68;
    uchar uStack_66;
    ushort uStack_64;
    uchar uStack_62;
    int32_t var_28h;
    int32_t var_24h;
    int64_t var_20h;
    int32_t var_18h;
    int32_t var_bp_10h;
    int8_t var_6h;
    int8_t var_2h;
    
    uVar14 = arg8;
    iVar10 = arg2;
    uVar13 = arg3;
    if (arg5 == 0) {
        uStack_a8 = 0;
        uStack_b0 = 0;
        if (in_stack_00000000 != NULL) goto code_r0x0780cc8c;
code_r0x0780ccb0:
        uStack_98 = 0;
        iStack_8c = 0;
        iStack_90 = 0;
    }
    else {
        uStack_a8 = *(arg5 + 8);
        uStack_b0 = *arg5;
        if (in_stack_00000000 == NULL) goto code_r0x0780ccb0;
code_r0x0780cc8c:
        iStack_90 = *in_stack_00000000;
        iStack_8c = in_stack_00000000[1];
        uStack_98 = *(in_stack_00000000 + 2);
    }
    cVar4 = *(arg1 + 0x8c);
    iVar16 = arg6;
    uVar18 = arg4;
    uVar17 = arg7;
    if (cVar4 == '\0') goto code_r0x0780cfe4;
    /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
    if ((*(arg1 + 0x1a4) != '\0') && (*(arg1 + 0x1a5) == '\0')) {
        func_0x07814648(arg1);
    }
    func_0x07812da4(arg1 + 0xb8);
    if (iVar10 + 1U < 2) {
        bVar19 = false;
    }
    else {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x5a8);
        if ((*(arg1 + 0x5d8) - *(arg1 + 0x5d0) >> 3) * -0x5555555555555555 < (arg2 & 0xffffffffU)) {
            bVar19 = false;
        }
        else {
            bVar19 = 0x18 < *(*(arg1 + 0x5d0) + (iVar10 - 1) * 0x18 + 1);
        }
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
    }
    if (iVar16 + 1U < 2) {
code_r0x0780cdd0:
        bVar7 = false;
code_r0x0780cdd4:
        bVar3 = false;
        if (iVar16 == -1) {
            bVar3 = bVar19;
        }
        uVar20 = bVar3 | bVar7;
    }
    else {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x5a8);
        if ((*(arg1 + 0x5d8) - *(arg1 + 0x5d0) >> 3) * -0x5555555555555555 < (arg6 & 0xffffffffU)) {
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
            goto code_r0x0780cdd0;
        }
        uVar20 = *(*(arg1 + 0x5d0) + (iVar16 - 1) * 0x18 + 1);
        bVar7 = 0x18 < uVar20;
        /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
        if ((iVar10 != -1) || (uVar20 < 0x19)) goto code_r0x0780cdd4;
        bVar19 = true;
        uVar20 = 1;
    }
    if (in_stack_00000000 == NULL) {
        bVar7 = true;
        iVar15 = *(arg1 + 0x1e8);
    }
    else if (iStack_90 == 0 && iStack_8c == 0) {
        uStack_80 = uStack_80._4_4_ << 0x20;
        uStack_70 = 0;
        if (iVar16 == -1) {
            (**(**(arg1 + 0x260) + 0x28))(*(arg1 + 0x260),&uStack_80,&uStack_70);
            uVar21 = uStack_70;
        }
        else {
            /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x5a8);
            if ((iVar16 == 0) || ((*(arg1 + 0x5d8) - *(arg1 + 0x5d0) >> 3) * -0x5555555555555555 < (arg6 & 0xffffffffU))
               ) {
                /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
                goto code_r0x0780ce44;
            }
            iVar15 = *(arg1 + 0x5d0) + (iVar16 - 1) * 0x18;
            uVar6 = *(iVar15 + 4) >> (uVar14 & 0x1f);
            uVar21 = *(iVar15 + 8) >> (uVar14 & 0x1f);
            if (uVar6 < 2) {
                uVar6 = 1;
            }
            if (uVar21 < 2) {
                uVar21 = 1;
            }
            /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x5a8);
            uStack_80._0_4_ = uVar6;
        }
        bVar7 = uStack_80 == uStack_98 && uVar21 == uStack_98._4_4_;
        iVar15 = *(arg1 + 0x1e8);
    }
    else {
code_r0x0780ce44:
        bVar7 = false;
        iVar15 = *(arg1 + 0x1e8);
    }
    if (iVar15 != 0) {
        uStack_80 = CONCAT44(uVar13,iVar10);
        uStack_78 = uVar18;
        uStack_74 = bVar19;
        func_0x07814aa0(arg1 + 0xb8,&uStack_80,bVar19,0,0,0);
        if (bVar19 != false) {
            uStack_80 = CONCAT44(uVar13,iVar10);
            uStack_78 = uVar18;
            uStack_74 = bVar19;
            func_0x07814aa0(arg1 + 0xb8,&uStack_80,2,0,0,0);
        }
        uStack_80 = CONCAT44(uVar17,iVar16);
        uStack_78 = uVar14;
        uStack_74 = uVar20;
        func_0x07814aa0(arg1 + 0xb8,&uStack_80,uVar20,bVar7,0,0);
        if (uVar20 != 0) {
            uStack_80 = CONCAT44(uVar17,iVar16);
            uStack_78 = uVar14;
            uStack_74 = uVar20;
            func_0x07814aa0(arg1 + 0xb8,&uStack_80,2,bVar7,0,0);
        }
    }
code_r0x0780cfe4:
    piVar1 = arg1 + 0x2b0;
    iVar15 = tpidr_el0;
    uStack_80 = piVar1;
    if (*(arg1 + 0x2b8) == iVar15) {
        *(arg1 + 0x2c4) = *(arg1 + 0x2c4) + 1;
        cVar5 = *(arg1 + 0x268);
    }
    else {
        iVar8 = func_0x07844bc0(0,1,piVar1);
        if (iVar8 != 0) {
            func_0x07844ea0(1,arg1 + 0x2c0);
            iVar8 = 0x40;
            do {
                if (*piVar1 == 0) {
                    iVar9 = func_0x07844bc0(0,1,piVar1);
                    if (iVar9 == 0) goto code_r0x0780d0b8;
                }
                else {
                    iVar9 = 0;
                }
                iVar8 = iVar8 + -1;
                Yield();
            } while (iVar8 != 0);
            if (iVar9 == 2) goto code_r0x0780d2dc;
            while (iVar8 = func_0x07844d50(2,piVar1), iVar8 != 0) {
code_r0x0780d2dc:
                /*syscall@LIBC*/syscall(0x62,piVar1,0x80,2,0,0,0);
            }
code_r0x0780d0b8:
            func_0x07844ea0(0xffffffff,arg1 + 0x2c0);
        }
        *(arg1 + 0x2b8) = iVar15;
        *(arg1 + 0x2c4) = 1;
        cVar5 = *(arg1 + 0x268);
    }
    if (cVar5 != '\0') {
        func_0x078139e8(arg1 + 0x268);
    }
    piVar11 = *(arg1 + 0x2d0);
    iVar15 = piVar11[2];
    uVar12 = iVar15 + 0x70;
    if (piVar11[1] < uVar12) {
        piVar11 = func_0x07812908(arg1 + 0x268,0x100000);
        *(*(arg1 + 0x2d0) + 0x30) = piVar11;
        *(*(arg1 + 0x2d0) + 0x28) = 1;
        *(arg1 + 0x2d0) = piVar11;
        iVar15 = piVar11[2];
        uVar12 = iVar15 + 0x70;
    }
    piVar11[2] = uVar12;
    puVar2 = *piVar11 + iVar15;
    *(puVar2 + 3) = iVar10;
    *(puVar2 + 0x1c) = uVar13;
    *(puVar2 + 0x24) = arg5 != 0;
    *(puVar2 + 0x25) = uStack_64;
    *(puVar2 + 0x27) = uStack_62;
    *(puVar2 + 8) = uVar14;
    *(puVar2 + 0x44) = in_stack_00000000 != NULL;
    *(puVar2 + 0x45) = uStack_68;
    *(puVar2 + 0x47) = uStack_66;
    *(puVar2 + 9) = iStack_90;
    *(puVar2 + 0x4c) = iStack_8c;
    *(puVar2 + 10) = uStack_98;
    puVar2[2] = arg1;
    *(puVar2 + 4) = uVar18;
    *(puVar2 + 7) = iVar16;
    *(puVar2 + 0x3c) = uVar17;
    *(puVar2 + 0x54) = uStack_98._4_4_;
    *(puVar2 + 0xb) = in_stack_00000008 & 1;
    puVar2[6] = uStack_a8;
    puVar2[5] = uStack_b0;
    *(puVar2 + 0x59) = uStack_70;
    *(puVar2 + 1) = 0x70;
    *(puVar2 + 0x5c) = CONCAT31(Stack_6c,uStack_70._3_1_);
    *(puVar2 + 0xc) = 0x70;
    *puVar2 = 0x78163c0;
    *(*(arg1 + 0x2d0) + 0x20) = *(*(arg1 + 0x2d0) + 0x10);
    