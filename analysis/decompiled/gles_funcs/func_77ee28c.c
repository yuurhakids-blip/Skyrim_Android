bool fcn.077ee28c(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                 int64_t arg8,int64_t arg_60h,int8_t arg_68h)

{
    uint32_t uVar1;
    int iVar2;
    int iVar3;
    char cVar4;
    uint8_t uVar5;
    int iVar6;
    uint64_t uVar7;
    int *piVar8;
    int iVar9;
    int iVar10;
    uint uVar11;
    int64_t iVar12;
    uint uVar13;
    int iVar14;
    int iVar15;
    uint64_t uVar16;
    uint64_t uVar17;
    char cVar18;
    int iVar19;
    int iVar20;
    char cVar21;
    int iVar22;
    ulong uVar23;
    uint64_t uVar24;
    uint64_t uVar25;
    int *in_stack_00000000;
    uint8_t in_stack_00000008;
    int iStack_7c;
    int iStack_78;
    uint uStack_74;
    int iStack_70;
    int iStack_6c;
    uint uStack_68;
    int iStack_64;
    int32_t var_3ch;
    int32_t var_38h;
    int32_t var_34h;
    int64_t var_30h;
    int32_t var_bp_1ch;
    int32_t var_18h;
    int32_t var_14h;
    int64_t var_ch;
    
    uVar16 = arg6 & 0xffffffff;
    uVar17 = arg2 & 0xffffffff;
    iVar6 = arg2;
    iVar15 = arg6;
    iVar9 = arg4;
    iVar10 = arg8;
    if (iVar6 == -1) {
        cVar18 = '\x01';
        uVar24 = *(arg1 + 0x470c);
    }
    else {
        uVar1 = iVar6 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) {
                return false;
            }
            iVar12 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
        }
        else {
            if (iVar6 == 0) {
                return false;
            }
            if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < uVar17) {
                return false;
            }
            iVar12 = *(arg1 + 0x8b8) + uVar17 * 0x2c + -0x2c;
        }
        if (iVar12 == 0) {
            return false;
        }
        if (*(iVar12 + 0x20) == '\0') {
            return false;
        }
        cVar18 = *(iVar12 + 9);
        uVar23 = NEON_ushl(*(iVar12 + 0xc),CONCAT44(-iVar9,-iVar9),4);
        uVar24 = NEON_umax(uVar23,0x100000001,4);
    }
    if (iVar15 == -1) {
        uVar25 = *(arg1 + 0x470c);
        cVar21 = '\x01';
    }
    else {
        uVar1 = iVar15 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) {
                return false;
            }
            iVar12 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
        }
        else {
            if (iVar15 == 0) {
                return false;
            }
            if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < uVar16) {
                return false;
            }
            iVar12 = *(arg1 + 0x8b8) + uVar16 * 0x2c + -0x2c;
        }
        if ((iVar12 == 0) || (*(iVar12 + 0x20) == '\0')) {
            return false;
        }
        cVar21 = *(iVar12 + 9);
        uVar23 = NEON_ushl(*(iVar12 + 0xc),CONCAT44(-iVar10,-iVar10),4);
        uVar25 = NEON_umax(uVar23,0x100000001,4);
    }
    func_0x077fc544();
    uVar7 = func_0x078172a0(cVar18);
    if ((uVar7 & 1) == 0) {
        uVar5 = func_0x078172a0(cVar21);
    }
    else {
        uVar5 = 1;
    }
    if (arg5 == 0) {
        iVar20 = 0;
        iVar19 = 0;
        if (in_stack_00000000 == NULL) goto code_r0x077ee514;
code_r0x077ee4e4:
        iVar14 = *in_stack_00000000;
        iVar22 = in_stack_00000000[1];
        uVar25 = *(in_stack_00000000 + 2);
        cVar4 = *(arg1 + 0xdc);
    }
    else {
        iVar19 = *arg5;
        iVar20 = *(arg5 + 4);
        uVar24 = *(arg5 + 8);
        if (in_stack_00000000 != NULL) goto code_r0x077ee4e4;
code_r0x077ee514:
        iVar22 = 0;
        iVar14 = 0;
        cVar4 = *(arg1 + 0xdc);
    }
    if (cVar4 == '\0') goto code_r0x077ee6bc;
    if (iVar6 == -1) {
code_r0x077ee5dc:
        iVar2 = iVar20 + (uVar24 >> 0x20);
        iVar20 = iVar20 >> 1;
        uVar24 = uVar24 & 0xffffffff | (iVar2 + 1 >> 1) - iVar20 << 0x20;
    }
    else {
        uVar1 = iVar6 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if (uVar1 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar12 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
                goto code_r0x077ee5c8;
            }
        }
        else if (uVar17 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
            iVar12 = *(arg1 + 0x8b8) + uVar17 * 0x2c + -0x2c;
code_r0x077ee5c8:
            if (((iVar12 != 0) && (*(iVar12 + 0x20) != '\0')) && (*(iVar12 + 0x29) != '\0')) goto code_r0x077ee5dc;
        }
    }
    if (iVar15 == -1) {
code_r0x077ee6a0:
        iVar2 = iVar22 + (uVar25 >> 0x20);
        iVar22 = iVar22 >> 1;
        uVar25 = uVar25 & 0xffffffff | (iVar2 + 1 >> 1) - iVar22 << 0x20;
    }
    else {
        uVar1 = iVar15 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if (uVar1 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar12 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
                goto code_r0x077ee68c;
            }
        }
        else if (uVar16 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
            iVar12 = *(arg1 + 0x8b8) + uVar16 * 0x2c + -0x2c;
code_r0x077ee68c:
            if (((iVar12 != 0) && (*(iVar12 + 0x20) != '\0')) && (*(iVar12 + 0x29) != '\0')) goto code_r0x077ee6a0;
        }
    }
code_r0x077ee6bc:
    if (*(arg1 + 0x120) == '\0') goto code_r0x077ee6dc;
    if (1 < iVar6 + 1U) {
        uVar1 = iVar6 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if (uVar1 < (*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
                iVar12 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
                goto code_r0x077eea80;
            }
        }
        else if (uVar17 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3) {
            iVar12 = *(arg1 + 0x8b8) + uVar17 * 0x2c + -0x2c;
code_r0x077eea80:
            if (((iVar12 != 0) && (*(iVar12 + 0x20) != '\0')) && (*(iVar12 + 0x2a) != '\0')) {
                iVar2 = iVar19 + uVar24;
                iVar3 = iVar20 + (uVar24 >> 0x20);
                iVar19 = iVar19 + *(arg1 + 0x124) * 0.5;
                iVar20 = iVar20 + *(arg1 + 0x128) * 0.5;
                uVar24 = CONCAT44((iVar3 + *(arg1 + 0x128) * 0.5) - iVar20,(iVar2 + *(arg1 + 0x124) * 0.5) - iVar19);
            }
        }
    }
    if (1 < iVar15 + 1U) {
        uVar1 = iVar15 + 0xc0000000;
        if (uVar1 < 0xbfffffff) {
            if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar1) goto code_r0x077ee6dc;
            iVar12 = *(arg1 + 0x8e8) + uVar1 * 0x2c;
        }
        else {
            if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < uVar16) goto code_r0x077ee6dc;
            iVar12 = *(arg1 + 0x8b8) + uVar16 * 0x2c + -0x2c;
        }
        if (((iVar12 != 0) && (*(iVar12 + 0x20) != '\0')) && (*(iVar12 + 0x2a) != '\0')) {
            iVar2 = iVar14 + uVar25;
            iVar3 = iVar22 + (uVar25 >> 0x20);
            iVar22 = iVar22 + *(arg1 + 0x128) * 0.5;
            iVar14 = iVar14 + *(arg1 + 0x124) * 0.5;
            uVar25 = CONCAT44((iVar3 + *(arg1 + 0x128) * 0.5) - iVar22,(iVar2 + *(arg1 + 0x124) * 0.5) - iVar14);
        }
    }
code_r0x077ee6dc:
    /*glBindFramebuffer*/glBindFramebuffer(0x8ca8,*(*(arg1 + 0x830) + 8));
    /*glBindFramebuffer*/glBindFramebuffer(0x8ca9,*(*(arg1 + 0x830) + 0xc));
    *(arg1 + 0x800) = 1;
    iStack_6c = iVar6;
    uStack_68 = arg3;
    iStack_64 = iVar9;
    if ((uVar5 & 1) == 0) {
        /*glFramebufferRenderbuffer*/glFramebufferRenderbuffer(0x8ca8,0x821a,0x8d41,0);
        /*glFramebufferRenderbuffer*/glFramebufferRenderbuffer(0x8ca9,0x821a,0x8d41,0);
        func_0x077fb330(arg1,0x8ca8,0x8ce0,&iStack_6c,0);
        iStack_6c = iVar15;
        uStack_68 = arg7;
        iStack_64 = iVar10;
        func_0x077fb330(arg1,0x8ca9,0x8ce0,&iStack_6c,0);
        /*glReadBuffer*/glReadBuffer(0x8ce0);
        piVar8 = &iStack_6c;
        iStack_6c = 0x8ce0;
    }
    else {
        iStack_78 = iVar15;
        uStack_74 = arg7;
        iStack_70 = iVar10;
        /*glFramebufferTexture2D*/glFramebufferTexture2D(0x8ca8,0x8ce0,0xde1,0,0);
        /*glFramebufferTexture2D*/glFramebufferTexture2D(0x8ca9,0x8ce0,0xde1,0,0);
        func_0x077fb330(arg1,0x8ca8,0,&iStack_6c,1);
        func_0x077fb330(arg1,0x8ca9,0,&iStack_78,1);
        /*glReadBuffer*/glReadBuffer(0);
        iStack_7c = 0;
        piVar8 = &iStack_7c;
    }
    /*glDrawBuffers*/glDrawBuffers(1,piVar8);
    cVar4 = *(arg1 + 0x4714);
    func_0x0784af30(0xc11);
    if (*(arg1 + 0x15c) != 0xf) {
        /*glColorMask*/glColorMask(1,1,1,1);
        *(arg1 + 0x15c) = 0xf;
    }
    if (*(arg1 + 0x160) != 1) {
        /*glDepthMask*/glDepthMask(1);
        *(arg1 + 0x160) = 1;
    }
    if (*(arg1 + 0x164) != 0xff) {
        /*glStencilMask*/glStencilMask(0xff);
        *(arg1 + 0x164) = 0xff;
    }
    if ((uVar5 & 1) == 0) {
        uVar13 = 0x4000;
    }
    else {
        uVar13 = 0x100;
        if ((cVar18 == '\x1a') && (uVar13 = 0x500, cVar21 != '\x1a')) {
            uVar13 = 0x100;
        }
    }
    uVar11 = 0x2600;
    if ((in_stack_00000008 & (uVar5 ^ 0xff) & 1) != 0) {
        uVar11 = 0x2601;
    }
    /*glBlitFramebuffer*/glBlitFramebuffer(iVar19,iVar20,iVar19 + uVar24,iVar20 + (uVar24 >> 0x20),iVar14,iVar22,iVar14 + uVar25,
                    iVar22 + (uVar25 >> 0x20),uVar13,uVar11);
    if (cVar4 != '\0') {
        func_0x0784af40(0xc11);
    }
    uVar5 = *(arg1 + 0x858);
    uVar1 = uVar5 & 0xf;
    if (*(arg1 + 0x15c) != uVar1) {
        /*glColorMask*/glColorMask(uVar5 & 1,uVar5 >> 1 & 1,uVar5 >> 2 & 1,uVar1 >> 3);
        *(arg1 + 0x15c) = uVar1;
    }
    uVar5 = *(arg1 + 0x85d);
    if (*(arg1 + 0x160) != uVar5) {
        /*glDepthMask*/glDepthMask(uVar5);
        *(arg1 + 0x160) = uVar5;
    }
    iVar6 = *(arg1 + 0x874);
    if (*(arg1 + 0x164) != iVar6) {
        /*glStencilMask*/glStencilMask(iVar6);
        *(arg1 + 0x164) = iVar6;
    }
    iVar6 = /*glGetError*/glGetError();
    return iVar6 == 0;
}


void 