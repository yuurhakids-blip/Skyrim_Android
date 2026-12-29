int64_t fcn.077e7824(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    uint8_t *puVar1;
    uint8_t *puVar2;
    char cVar3;
    uchar auVar4 [16];
    unkuint6 Var5;
    unkuint3 Var6;
    uint uVar7;
    uint32_t uVar8;
    bool bVar9;
    char cVar10;
    bool bVar11;
    int iVar12;
    int iVar13;
    int64_t iVar14;
    int64_t iVar15;
    int64_t iVar16;
    ulong uVar17;
    ulong uVar18;
    ulong uVar19;
    int64_t iVar20;
    uint64_t uVar21;
    uint64_t uVar22;
    uint8_t *puVar23;
    uint32_t *puVar24;
    int64_t iVar25;
    code *pcVar26;
    int64_t *piVar27;
    int64_t *piVar28;
    uchar uVar29;
    uint uVar30;
    uint64_t *puVar31;
    ulong *puVar32;
    uint64_t uVar33;
    uint64_t *puVar34;
    uint32_t *puVar35;
    uint32_t *puVar36;
    uint64_t uVar37;
    uint64_t *puVar38;
    uint *puVar39;
    int64_t *piVar40;
    uint *puVar41;
    ulong *puVar42;
    int64_t *piVar43;
    char cVar44;
    ulong *puVar45;
    char *pcVar46;
    uint8_t uVar47;
    uint8_t uVar48;
    uint8_t uVar49;
    uint8_t uVar50;
    uint8_t uVar51;
    uint8_t uVar52;
    uint8_t uVar53;
    uint8_t uVar54;
    uint8_t uVar55;
    uint8_t uVar56;
    uint8_t uVar57;
    uint8_t uVar58;
    uint8_t uVar59;
    uint8_t uVar60;
    uint8_t uVar61;
    uint8_t uVar62;
    uint8_t uVar63;
    uint8_t uVar64;
    uint8_t uVar65;
    uint8_t uVar66;
    uint8_t uVar67;
    uint8_t uVar68;
    uint8_t uVar69;
    uint8_t uVar70;
    uint8_t uVar71;
    uint8_t uVar72;
    uint8_t uVar73;
    uint8_t uVar74;
    uint8_t uVar75;
    uint8_t uVar76;
    uint8_t uVar77;
    uint8_t uVar78;
    int64_t var_bp_48h;
    int64_t var_bp_40h;
    int64_t var_38h;
    int32_t var_2ch;
    int64_t var_28h;
    int64_t var_bp_20h;
    int64_t var_18h;
    int64_t var_ch;
    ulong uStack_160;
    ulong uStack_158;
    uint *puStack_150;
    ulong uStack_148;
    ulong uStack_140;
    ulong *puStack_130;
    int64_t iStack_128;
    uint64_t uStack_120;
    ulong uStack_118;
    uint32_t uStack_110;
    uint32_t uStack_108;
    char *pcStack_100;
    ulong *puStack_f8;
    ulong *puStack_f0;
    ulong *puStack_e8;
    uint uStack_e0;
    uint uStack_dc;
    uint64_t uStack_d8;
    int64_t iStack_d0;
    int64_t iStack_c8;
    uint32_t auStack_c0 [2];
    uint64_t uStack_b8;
    uint64_t uStack_b0;
    uint64_t uStack_a8;
    uint64_t uStack_a0;
    uint64_t uStack_98;
    int iStack_8c;
    ulong uStack_88;
    uint64_t *puStack_80;
    uint64_t *puStack_78;
    uint auStack_6c [3];
    int64_t var_38h_2;
    int32_t var_2ch_2;
    int64_t var_28h_2;
    int64_t var_18h_2;
    int64_t var_ch_2;
    
    *(arg1 + 0x45a8) = arg2;
    uStack_e0 = arg4;
    uStack_dc = arg3;
    iVar14 = /*getenv@LIBC*/getenv(0x2a376);
    *(arg1 + 0xdc) = iVar14 != 0;
    iStack_c8 = arg1;
    iVar15 = /*getenv@LIBC*/getenv(0x3027f);
    iVar16 = /*getenv@LIBC*/getenv(0x368f4);
    if (iVar15 == 0) {
        iVar12 = 0;
    }
    else {
        iVar12 = func_0x07849a40(iVar15);
    }
    iVar15 = iStack_c8;
    *(iStack_c8 + 0x118) = iVar12;
    if (iVar16 == 0) {
        *(iStack_c8 + 0x11c) = 0;
code_r0x077e78dc:
        *(iStack_c8 + 0x118) = 0;
    }
    else {
        iVar13 = func_0x07849a40(iVar16);
        *(iVar15 + 0x11c) = iVar13;
        if (((iVar14 != 0) || (iVar12 < 1)) || (iVar13 < 1)) goto code_r0x077e78dc;
    }
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x15,4);
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x11,3);
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x12,1);
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(6,0);
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(7,0);
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(5,1);
    iVar14 = /*getenv@LIBC*/getenv(0x2f195);
    /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x1a,iVar14 == 0);
    iVar14 = /*getenv@LIBC*/getenv(0x2f195);
    uVar17 = 0x483ec;
    if (iVar14 != 0) {
        uVar17 = 0x31e61;
    }
    func_0x077f4a88(0x35137,uVar17);
    iVar14 = iStack_c8;
    iVar15 = /*SDL_GL_CreateContext*/SDL_GL_CreateContext(*(iStack_c8 + 0x45a8));
    *(iVar14 + 0x45b0) = iVar15;
    if (iVar15 == 0) {
        uVar17 = /*SDL_GetError*/SDL_GetError(0,0);
        func_0x077f4a88(0x3c506,uVar17);
        /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x1a,0);
        iVar15 = /*SDL_GL_CreateContext*/SDL_GL_CreateContext(*(iVar14 + 0x45a8));
        *(iVar14 + 0x45b0) = iVar15;
        if (iVar15 == 0) {
            uVar17 = /*SDL_GetError*/SDL_GetError(0,0);
            func_0x077f4a88(0x59c0e,uVar17);
            /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x12,0);
            iVar15 = /*SDL_GL_CreateContext*/SDL_GL_CreateContext(*(iVar14 + 0x45a8));
            *(iVar14 + 0x45b0) = iVar15;
            if (iVar15 == 0) {
                uVar17 = /*SDL_GetError*/SDL_GetError(0,0);
                func_0x078496d0(*0x79f60e0,0x100,0x43153,uVar17);
                uVar17 = /*SDL_GetError*/SDL_GetError();
                func_0x077f4a88(0x2e9a3,uVar17);
                return 0;
            }
        }
    }
    /*SDL_GL_MakeCurrent*/SDL_GL_MakeCurrent(*(iVar14 + 0x45a8));
    uVar17 = func_0x0784af10(0x1f00);
    uVar18 = func_0x0784af10(0x1f01);
    uVar19 = func_0x0784af10(0x1f02);
    func_0x077f4a88(0x50eed,uVar17,uVar18,uVar19);
    uStack_88 = uStack_88._4_4_ << 0x20;
    /*SDL_GL_GetAttribute*/SDL_GL_GetAttribute(0x1a,&uStack_88);
    iVar15 = func_0x0784af10(0x1f01);
    if (((uStack_88 != 0) && ((iVar15 == 0 || (iVar16 = func_0x078497e0(iVar15,0x397e8), iVar16 == 0)))) &&
       (iVar16 = /*getenv@LIBC*/getenv(0x46934), iVar16 == 0)) {
        /*SDL_GL_MakeCurrent*/SDL_GL_MakeCurrent(*(iVar14 + 0x45a8),0);
        /*SDL_GL_DeleteContext*/SDL_GL_DeleteContext(*(iVar14 + 0x45b0));
        /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x1a,0);
        iVar16 = /*SDL_GL_CreateContext*/SDL_GL_CreateContext(*(iVar14 + 0x45a8));
        *(iVar14 + 0x45b0) = iVar16;
        if (iVar16 == 0) {
            /*SDL_GL_SetAttribute*/SDL_GL_SetAttribute(0x12,0);
            iVar16 = /*SDL_GL_CreateContext*/SDL_GL_CreateContext(*(iVar14 + 0x45a8));
            *(iVar14 + 0x45b0) = iVar16;
            if (iVar16 == 0) {
                uVar17 = /*SDL_GetError*/SDL_GetError(0,0);
                func_0x078496d0(*0x79f60e0,0x100,0x43153,uVar17);
                return 0;
            }
        }
        /*SDL_GL_MakeCurrent*/SDL_GL_MakeCurrent(*(iVar14 + 0x45a8));
        iVar16 = 0x2bb8d;
        if (iVar15 != 0) {
            iVar16 = iVar15;
        }
        func_0x077f4a88(0x3c539,iVar16);
    }
    iVar15 = iVar14 + 0x4000;
    iVar16 = /*getenv@LIBC*/getenv(0x2f1c3);
    /*SDL_GL_SetSwapInterval*/SDL_GL_SetSwapInterval(iVar16 != 0);
    puVar32 = iVar14 + 0x45b8;
    *(iVar14 + 0x46fc) = 0;
    *(iVar14 + 0x46f4) = 0;
    *(iVar14 + 0x45c0) = 0;
    *puVar32 = 0;
    *(iVar14 + 0x45d0) = 0;
    *(iVar14 + 0x45c8) = 0;
    *(iVar14 + 0x45e0) = 0;
    *(iVar14 + 0x45d8) = 0;
    *(iVar14 + 0x45f0) = 0;
    *(iVar14 + 0x45e8) = 0;
    *(iVar14 + 0x4610) = 0;
    *(iVar14 + 0x4608) = 0;
    *(iVar14 + 0x4620) = 0;
    *(iVar14 + 0x4618) = 0;
    *(iVar14 + 0x4630) = 0;
    *(iVar14 + 0x4628) = 0;
    *(iVar14 + 0x4640) = 0;
    *(iVar14 + 0x4638) = 0;
    *(iVar14 + 18000) = 0;
    *(iVar14 + 0x4648) = 0;
    *(iVar14 + 0x4660) = 0;
    *(iVar14 + 0x4658) = 0;
    *(iVar14 + 0x4670) = 0;
    *(iVar14 + 0x4668) = 0;
    *(iVar14 + 0x4690) = 0;
    *(iVar14 + 0x4688) = 0;
    *(iVar14 + 0x46a0) = 0;
    *(iVar14 + 0x4698) = 0;
    *(iVar14 + 0x46b0) = 0;
    *(iVar14 + 0x46a8) = 0;
    *(iVar14 + 0x46c0) = 0;
    *(iVar14 + 0x46b8) = 0;
    *(iVar14 + 0x46d0) = 0;
    *(iVar14 + 0x46c8) = 0;
    *(iVar14 + 0x46e0) = 0;
    *(iVar14 + 0x46d8) = 0;
    *(iVar14 + 0x46f0) = 0;
    *(iVar14 + 0x46e8) = 0;
    puVar45 = iVar14 + 0x4678;
    *(iVar14 + 0x4680) = 0;
    *puVar45 = 0;
    puVar42 = iVar14 + 0x45f8;
    *(iVar14 + 0x4600) = 0;
    *puVar42 = 0;
    iVar20 = func_0x0784af10(0x1f00);
    uVar37 = 0x3b0ec;
    iVar16 = 0x2bb8d;
    if (iVar20 != 0) {
        iVar16 = iVar20;
    }
    puStack_e8 = puVar32;
    func_0x078496d0(puVar32,0x40,0x3b0ec,iVar16);
    iVar20 = func_0x0784af10(0x1f01);
    iVar16 = 0x2bb8d;
    if (iVar20 != 0) {
        iVar16 = iVar20;
    }
    func_0x078496d0(puVar42,0x80,0x3b0ec,iVar16);
    iVar20 = func_0x0784af10(0x1f02);
    iVar16 = 0x2bb8d;
    if (iVar20 != 0) {
        iVar16 = iVar20;
    }
    puStack_f0 = puVar45;
    func_0x078496d0(puVar45,0x60,0x3b0ec,iVar16);
    auStack_6c[0] = 0;
    func_0x0784af20(0xd33,auStack_6c);
    *(iVar14 + 0x46d8) = auStack_6c[0];
    func_0x0784af20(0x851c,auStack_6c);
    *(iVar14 + 0x46dc) = auStack_6c[0];
    func_0x0784af20(0x8869,auStack_6c);
    *(iVar14 + 0x46e0) = auStack_6c[0];
    func_0x0784af20(0x8cdf,auStack_6c);
    *(iVar14 + 0x46e4) = auStack_6c[0];
    func_0x0784af20(0x8872,auStack_6c);
    *(iVar14 + 0x46e8) = auStack_6c[0];
    func_0x0784af20(0x8dfb,auStack_6c);
    *(iVar14 + 0x46ec) = auStack_6c[0];
    func_0x0784af20(0x8dfd,auStack_6c);
    uStack_88 = NULL;
    puStack_80 = NULL;
    puStack_78 = NULL;
    *(iVar14 + 0x46f0) = auStack_6c[0];
    iStack_8c = 0;
    func_0x0784af20(0x821d,&iStack_8c);
    if (0 < iStack_8c) {
        iVar12 = 0;
        do {
            uVar17 = /*glGetStringi*/glGetStringi(0x1f03,iVar12);
            uVar21 = func_0x07849790();
            if (0xffffffffffffffef < uVar21) {
                uVar17 = func_0x077dde90(&uStack_a8);
                func_0x077f5390(&uStack_88);
                iVar16 = func_0x078451e4(uVar17);
                iVar14 = iVar16;
                if (*(iVar16 + 0x45b0) != 0) {
                    uStack_148 = 0x77e9554;
                    uStack_140 = 0x31e61;
                    puVar32 = *(iVar16 + 0x830);
                    puStack_150 = auStack_6c + 3;
                    puStack_130 = puVar42;
                    iStack_128 = iVar15;
                    uStack_120 = uVar37;
                    uStack_118 = uVar17;
                    if (puVar32 != NULL) {
                        uStack_158 = puVar32[1];
                        uStack_160 = *puVar32;
                        /*glDeleteFramebuffers*/glDeleteFramebuffers(4,&uStack_160);
                        /*glDeleteVertexArrays*/glDeleteVertexArrays(1,*(iVar16 + 0x830) + 0x10);
                    }
                    if (*(iVar16 + 0x820) != 0) {
                        piVar40 = *(iVar16 + 0x818);
                        while (piVar40 != NULL) {
                            iVar14 = *piVar40;
                            func_0x077f4a04(piVar40 + 2);
                            /*_ZdlPv*/operator delete(void*)(piVar40);
                            piVar40 = iVar14;
                        }
                        iVar14 = *(iVar16 + 0x810);
                        *(iVar16 + 0x818) = 0;
                        if (iVar14 != 0) {
                            iVar15 = 0;
                            do {
                                *(*(iVar16 + 0x808) + iVar15 * 8) = 0;
                                iVar15 = iVar15 + 1;
                            } while (iVar14 != iVar15);
                        }
                        *(iVar16 + 0x820) = 0;
                    }
                    iVar14 = *(iVar16 + 0x8b8);
                    iVar15 = *(iVar16 + 0x8c0);
                    *(iVar16 + 0x830) = 0;
                    for (; iVar14 != iVar15; iVar14 = iVar14 + 0x2c) {
                        if (*(iVar14 + 0x20) != '\0') {
                            func_0x0784af90(1,iVar14);
                        }
                    }
                    for (piVar40 = *(iVar16 + 0xc40); piVar40 != NULL; piVar40 = *piVar40) {
                        /*glDeleteSamplers*/glDeleteSamplers(1,piVar40 + 3);
                    }
                    iVar14 = *(iVar16 + 0x8b8);
                    if (iVar14 != 0) {
                        *(iVar16 + 0x8c0) = iVar14;
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    *(iVar16 + 0x8b8) = 0;
                    *(iVar16 + 0x8c0) = 0;
                    *(iVar16 + 0x8c8) = 0;
                    if (*(iVar16 + 0x8d0) != 0) {
                        *(iVar16 + 0x8d8) = *(iVar16 + 0x8d0);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    *(iVar16 + 0x8d0) = 0;
                    *(iVar16 + 0x8d8) = 0;
                    *(iVar16 + 0x8e0) = 0;
                    if (*(iVar16 + 0x8e8) != 0) {
                        *(iVar16 + 0x8f0) = *(iVar16 + 0x8e8);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    *(iVar16 + 0x8e8) = 0;
                    *(iVar16 + 0x8f0) = 0;
                    *(iVar16 + 0x900) = 0;
                    *(iVar16 + 0x8f8) = 0;
                    if (*(iVar16 + 0xc48) != 0) {
                        piVar40 = *(iVar16 + 0xc40);
                        while (piVar40 != NULL) {
                            piVar40 = *piVar40;
                            /*_ZdlPv*/operator delete(void*)();
                        }
                        iVar14 = *(iVar16 + 0xc38);
                        *(iVar16 + 0xc40) = 0;
                        if (iVar14 != 0) {
                            iVar15 = 0;
                            do {
                                *(*(iVar16 + 0xc30) + iVar15 * 8) = 0;
                                iVar15 = iVar15 + 1;
                            } while (iVar14 != iVar15);
                        }
                        *(iVar16 + 0xc48) = 0;
                    }
                    iVar14 = *(iVar16 + 0xd08);
                    iVar15 = *(iVar16 + 0xd10);
                    *(iVar16 + 0x920) = 0;
                    *(iVar16 + 0x93c) = 0;
                    *(iVar16 + 0x958) = 0;
                    *(iVar16 + 0x974) = 0;
                    *(iVar16 + 0x990) = 0;
                    *(iVar16 + 0x9ac) = 0;
                    *(iVar16 + 0x9c8) = 0;
                    *(iVar16 + 0x9e4) = 0;
                    *(iVar16 + 0xa00) = 0;
                    *(iVar16 + 0xa1c) = 0;
                    *(iVar16 + 0xa38) = 0;
                    *(iVar16 + 0xa54) = 0;
                    *(iVar16 + 0xa70) = 0;
                    *(iVar16 + 0xa8c) = 0;
                    *(iVar16 + 0xaa8) = 0;
                    *(iVar16 + 0xac4) = 0;
                    *(iVar16 + 0xae0) = 0;
                    *(iVar16 + 0xafc) = 0;
                    *(iVar16 + 0xb18) = 0;
                    *(iVar16 + 0xb34) = 0;
                    for (; iVar14 != iVar15; iVar14 = iVar14 + 0x40) {
                        if (*(iVar14 + 10) != '\0') {
                            /*glDeleteBuffers*/glDeleteBuffers(1,iVar14);
                            iVar25 = *(iVar14 + 0x18);
                            for (iVar20 = *(iVar14 + 0x10); iVar20 != iVar25; iVar20 = iVar20 + 0x18) {
                                /*glDeleteBuffers*/glDeleteBuffers(1,iVar20);
                            }
                        }
                    }
                    puVar41 = *(iVar16 + 0xdb0);
                    for (puVar39 = *(iVar16 + 0xda8); puVar39 != puVar41; puVar39 = puVar39 + 0x62) {
                        if (*(puVar39 + 1) != '\0') {
                            /*glDeleteProgram*/glDeleteProgram(*puVar39);
                        }
                    }
                    if (*(iVar16 + 0x2f4) != 0 || *(iVar16 + 0x2fc) != 0) {
                        func_0x077f4a88(0x59c37,*(iVar16 + 0x2fc),*(iVar16 + 0x2f4),*(iVar16 + 0x2f8));
                    }
                    iVar14 = *(iVar16 + 0x300);
                    iVar15 = *(iVar16 + 0x308);
                    if (iVar14 != iVar15) {
                        do {
                            /*glDeleteSync*/glDeleteSync(*(iVar14 + 8));
                            iVar14 = iVar14 + 0x10;
                        } while (iVar14 != iVar15);
                        iVar14 = *(iVar16 + 0x300);
                    }
                    iVar15 = *(iVar16 + 0xd08);
                    *(iVar16 + 0x308) = iVar14;
                    if (iVar15 != 0) {
                        iVar20 = *(iVar16 + 0xd10);
                        iVar14 = iVar15;
                        if (iVar20 != iVar15) {
                            do {
                                if (*(iVar20 + -0x30) != 0) {
                                    *(iVar20 + -0x28) = *(iVar20 + -0x30);
                                    /*_ZdlPv*/operator delete(void*)();
                                }
                                iVar20 = iVar20 + -0x40;
                            } while (iVar20 != iVar15);
                            iVar14 = *(iVar16 + 0xd08);
                        }
                        *(iVar16 + 0xd10) = iVar15;
                        /*_ZdlPv*/operator delete(void*)(iVar14);
                    }
                    *(iVar16 + 0xd08) = 0;
                    *(iVar16 + 0xd10) = 0;
                    *(iVar16 + 0xd18) = 0;
                    if (*(iVar16 + 0xd20) != 0) {
                        *(iVar16 + 0xd28) = *(iVar16 + 0xd20);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    iVar14 = *(iVar16 + 0xd38);
                    *(iVar16 + 0xd20) = 0;
                    *(iVar16 + 0xd28) = 0;
                    *(iVar16 + 0xd30) = 0;
                    if (iVar14 != 0) {
                        iVar20 = *(iVar16 + 0xd40);
                        iVar15 = iVar14;
                        if (iVar20 != iVar14) {
                            do {
                                if (*(iVar20 + -0x30) != 0) {
                                    *(iVar20 + -0x28) = *(iVar20 + -0x30);
                                    /*_ZdlPv*/operator delete(void*)();
                                }
                                iVar20 = iVar20 + -0x40;
                            } while (iVar20 != iVar14);
                            iVar15 = *(iVar16 + 0xd38);
                        }
                        *(iVar16 + 0xd40) = iVar14;
                        /*_ZdlPv*/operator delete(void*)(iVar15);
                    }
                    piVar40 = *(iVar16 + 0xd58);
                    *(iVar16 + 0xd38) = 0;
                    *(iVar16 + 0xd40) = 0;
                    *(iVar16 + 0xd50) = 0;
                    *(iVar16 + 0xd48) = 0;
                    if (piVar40 != NULL) {
                        piVar27 = piVar40;
                        if (*(iVar16 + 0xd60) != piVar40) {
                            piVar27 = *(iVar16 + 0xd60);
                            do {
                                piVar28 = piVar27 + -4;
                                if (*piVar28 != 0) {
                                    piVar27[-3] = *piVar28;
                                    /*_ZdlPv*/operator delete(void*)();
                                }
                                piVar27 = piVar28;
                            } while (piVar28 != piVar40);
                            piVar27 = *(iVar16 + 0xd58);
                        }
                        *(iVar16 + 0xd60) = piVar40;
                        /*_ZdlPv*/operator delete(void*)(piVar27);
                    }
                    *(iVar16 + 0xd58) = 0;
                    *(iVar16 + 0xd60) = 0;
                    *(iVar16 + 0xd68) = 0;
                    if (*(iVar16 + 0xd70) != 0) {
                        *(iVar16 + 0xd78) = *(iVar16 + 0xd70);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    piVar27 = *(iVar16 + 0xd88);
                    piVar40 = iVar16 + 0xda8;
                    *(iVar16 + 0xd70) = 0;
                    *(iVar16 + 0xd78) = 0;
                    *(iVar16 + 0xd80) = 0;
                    if (piVar27 != NULL) {
                        piVar28 = piVar27;
                        if (*(iVar16 + 0xd90) != piVar27) {
                            piVar28 = *(iVar16 + 0xd90);
                            do {
                                piVar43 = piVar28 + -4;
                                if (*piVar43 != 0) {
                                    piVar28[-3] = *piVar43;
                                    /*_ZdlPv*/operator delete(void*)();
                                }
                                piVar28 = piVar43;
                            } while (piVar43 != piVar27);
                            piVar28 = *(iVar16 + 0xd88);
                        }
                        *(iVar16 + 0xd90) = piVar27;
                        /*_ZdlPv*/operator delete(void*)(piVar28);
                    }
                    iVar14 = *piVar40;
                    *(iVar16 + 0xd88) = 0;
                    *(iVar16 + 0xd90) = 0;
                    *(iVar16 + 0xda0) = 0;
                    *(iVar16 + 0xd98) = 0;
                    if (iVar14 != 0) {
                        iVar20 = *(iVar16 + 0xdb0);
                        iVar15 = iVar14;
                        if (iVar20 != iVar14) {
                            do {
                                iVar20 = iVar20 + -0x188;
                                func_0x077f4934(iVar20);
                            } while (iVar20 != iVar14);
                            iVar15 = *piVar40;
                        }
                        *(iVar16 + 0xdb0) = iVar14;
                        /*_ZdlPv*/operator delete(void*)(iVar15);
                    }
                    *piVar40 = 0;
                    *(iVar16 + 0xdb0) = 0;
                    *(iVar16 + 0xdb8) = 0;
                    if (*(iVar16 + 0xdc0) != 0) {
                        *(iVar16 + 0xdc8) = *(iVar16 + 0xdc0);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    iVar14 = *(iVar16 + 0xdd8);
                    *(iVar16 + 0xdc0) = 0;
                    *(iVar16 + 0xdc8) = 0;
                    *(iVar16 + 0xdd0) = 0;
                    if (iVar14 != 0) {
                        iVar20 = *(iVar16 + 0xde0);
                        iVar15 = iVar14;
                        if (iVar20 != iVar14) {
                            do {
                                iVar20 = iVar20 + -0x188;
                                func_0x077f4934(iVar20);
                            } while (iVar20 != iVar14);
                            iVar15 = *(iVar16 + 0xdd8);
                        }
                        *(iVar16 + 0xde0) = iVar14;
                        /*_ZdlPv*/operator delete(void*)(iVar15);
                    }
                    puVar32 = *(iVar16 + 0x1e8);
                    puVar42 = *(iVar16 + 0x1f0);
                    *(iVar16 + 0x6a0) = 0;
                    *(iVar16 + 0xde0) = 0;
                    *(iVar16 + 0xde8) = 0;
                    *(iVar16 + 0xdd8) = 0;
                    *(iVar16 + 0xdf0) = 0;
                    if (puVar32 != puVar42) {
                        do {
                            puVar45 = puVar32 + 2;
                            /*glDeleteSync*/glDeleteSync(*puVar32);
                            puVar32 = puVar45;
                        } while (puVar45 != puVar42);
                        puVar32 = *(iVar16 + 0x1e8);
                    }
                    *(iVar16 + 0x1f0) = puVar32;
                    if (*(iVar16 + 0x1cc) != 0) {
                        /*glBindBuffer*/glBindBuffer(0x8f37);
                        /*glUnmapBuffer*/glUnmapBuffer(0x8f37);
                        /*glDeleteBuffers*/glDeleteBuffers(1,iVar16 + 0x1cc);
                        *(iVar16 + 0x1cc) = 0;
                        *(iVar16 + 0x1d0) = 0;
                    }
                    *(iVar16 + 0x1e0) = 0;
                    *(iVar16 + 0x1dc) = 0;
                    if (*(iVar16 + 0xec8) != 0) {
                        /*glDeleteBuffers*/glDeleteBuffers(1,iVar16 + 0xec8);
                        *(iVar16 + 0xec8) = 0;
                    }
                    if (*(iVar16 + 0xecc) != 0) {
                        /*glDeleteBuffers*/glDeleteBuffers(1,iVar16 + 0xecc);
                        *(iVar16 + 0xecc) = 0;
                    }
                    if (*(iVar16 + 0x4704) != 0) {
                        func_0x0784af90(1,iVar16 + 0x4704);
                        *(iVar16 + 0x4704) = 0;
                    }
                    if (*(iVar16 + 0x4708) != 0) {
                        /*glDeleteRenderbuffers*/glDeleteRenderbuffers(1,iVar16 + 0x4708);
                        *(iVar16 + 0x4708) = 0;
                    }
                    iVar14 = /*SDL_GL_DeleteContext*/SDL_GL_DeleteContext(*(iVar16 + 0x45b0));
                    *(iVar16 + 0x45b0) = 0;
                }
                return iVar14;
            }
            if (uVar21 < 0x17) {
                uStack_a8 = CONCAT71(uStack_a8._1_7_,uVar21 << 1);
                uVar22 = &uStack_a8 | 1;
                if (uVar21 != 0) goto code_r0x077e7d18;
            }
            else {
                uVar37 = (uVar21 | 0xf) + 1;
                uVar22 = /*_Znwm*/operator new(unsigned long)(uVar37);
                uStack_a8 = uVar37 | 1;
                uStack_a0 = uVar21;
                uStack_98 = uVar22;
code_r0x077e7d18:
                func_0x078495d0(uVar22,uVar17,uVar21);
            }
            *(uVar22 + uVar21) = 0;
            if (puStack_80 < puStack_78) {
                puStack_80[2] = uStack_98;
                puStack_80[1] = uStack_a0;
                *puStack_80 = uStack_a8;
                puStack_80 = puStack_80 + 3;
            }
            else {
                puStack_80 = func_0x077f540c(&uStack_88,&uStack_a8);
                if ((uStack_a8 & 1) != 0) {
                    /*_ZdlPv*/operator delete(void*)(uStack_98);
                }
            }
            iVar12 = iVar12 + 1;
        } while (iVar12 < iStack_8c);
    }
    puVar34 = puStack_80;
    puStack_f8 = puVar42;
    iStack_d0 = iVar15;
    if (uStack_88 != puStack_80) {
        puVar31 = uStack_88 + 2;
        do {
            uVar47 = puVar31[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar31[-1];
            }
            if (uVar37 == 0x1f) {
                puVar2 = puVar31 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar31;
                }
                if (((*puVar2 == 0x745f5458455f4c47 && *(puVar2 + 8) == 0x635f657275747865) &&
                    *(puVar2 + 0x10) == 0x6973736572706d6f) && *(puVar2 + 0x17) == 0x637433735f6e6f69)
                goto code_r0x077e7eb4;
            }
            puVar38 = puVar31 + 1;
            puVar31 = puVar31 + 3;
        } while (puVar38 != puStack_80);
        puVar31 = uStack_88 + 2;
        do {
            uVar47 = puVar31[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar31[-1];
            }
            if (uVar37 == 0x1e) {
                puVar2 = puVar31 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar31;
                }
                if (((*puVar2 == 0x65745f564e5f4c47 && *(puVar2 + 8) == 0x6f635f6572757478) &&
                    *(puVar2 + 0x10) == 0x6f6973736572706d) && *(puVar2 + 0x16) == 0x637433735f6e6f69)
                goto code_r0x077e7eb4;
            }
            puVar38 = puVar31 + 1;
            puVar31 = puVar31 + 3;
        } while (puVar38 != puStack_80);
        puVar31 = uStack_88 + 2;
        do {
            uVar47 = puVar31[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar31[-1];
            }
            if (uVar37 == 0x1f) {
                puVar2 = puVar31 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar31;
                }
                if (((*puVar2 == 0x745f5458455f4c47 && *(puVar2 + 8) == 0x635f657275747865) &&
                    *(puVar2 + 0x10) == 0x6973736572706d6f) && *(puVar2 + 0x17) == 0x317478645f6e6f69) {
                    puVar31 = uStack_88 + 2;
                    goto code_r0x077e7fa4;
                }
            }
            puVar38 = puVar31 + 1;
            puVar31 = puVar31 + 3;
        } while (puVar38 != puStack_80);
        goto code_r0x077e806c;
    }
    pcVar46 = iVar14 + 0x46f8;
    *(iVar14 + 0x46f8) = 0;
    uStack_a8 = 0;
    uStack_a0 = 0;
    uStack_98 = 0;
    goto code_r0x077e82e8;
code_r0x077e7fa4:
    do {
        uVar47 = puVar31[-2];
        uVar37 = uVar47 >> 1;
        if ((uVar47 & 1) != 0) {
            uVar37 = puVar31[-1];
        }
        if (uVar37 == 0x21) {
            puVar2 = puVar31 + -0xf;
            if ((uVar47 & 1) != 0) {
                puVar2 = *puVar31;
            }
            if ((((*puVar2 == 0x454c474e415f4c47 && *(puVar2 + 8) == 0x657275747865745f) &&
                 *(puVar2 + 0x10) == 0x736572706d6f635f) && *(puVar2 + 0x18) == 0x7478645f6e6f6973) &&
                puVar2[0x20] == 0x33) {
                puVar31 = uStack_88 + 2;
                goto code_r0x077e8014;
            }
        }
        puVar38 = puVar31 + 1;
        puVar31 = puVar31 + 3;
    } while (puVar38 != puStack_80);
    goto code_r0x077e806c;
code_r0x077e7eb4:
    uVar29 = 1;
    goto code_r0x077e8070;
code_r0x077e8014:
    do {
        uVar47 = puVar31[-2];
        uVar37 = uVar47 >> 1;
        if ((uVar47 & 1) != 0) {
            uVar37 = puVar31[-1];
        }
        if (uVar37 == 0x21) {
            puVar2 = puVar31 + -0xf;
            if ((uVar47 & 1) != 0) {
                puVar2 = *puVar31;
            }
            if ((((*puVar2 == 0x454c474e415f4c47 && *(puVar2 + 8) == 0x657275747865745f) &&
                 *(puVar2 + 0x10) == 0x736572706d6f635f) && *(puVar2 + 0x18) == 0x7478645f6e6f6973) &&
                puVar2[0x20] == 0x35) goto code_r0x077e7eb4;
        }
        puVar38 = puVar31 + 1;
        puVar31 = puVar31 + 3;
    } while (puVar38 != puStack_80);
code_r0x077e806c:
    uVar29 = 0;
code_r0x077e8070:
    *(iVar14 + 0x46f8) = uVar29;
    pcStack_100 = iVar14 + 0x46f8;
    uStack_d8 = auStack_c0 | 1;
    uStack_a8 = 0;
    uStack_a0 = 0;
    uStack_98 = 0;
    puVar31 = uStack_88;
    do {
        uVar37 = puVar31[1];
        puVar2 = puVar31[2];
        if ((*puVar31 & 1) == 0) {
            puVar2 = puVar31 + 1;
            uVar37 = *puVar31 >> 1;
        }
        puVar1 = puVar2 + uVar37;
        if (10 < uVar37) {
            puVar23 = puVar2;
            uVar21 = uVar37;
            while (puVar23 = func_0x07849880(puVar23,99,uVar21 - 10), puVar23 != NULL) {
                if (*puVar23 == 0x73736572706d6f63 && *(puVar23 + 3) == 0x6e6f697373657270) {
                    if ((puVar23 != puVar1) && (puVar23 - puVar2 != -1)) goto code_r0x077e825c;
                    break;
                }
                puVar23 = puVar23 + 1;
                uVar21 = puVar1 - puVar23;
                if (uVar21 < 0xb) break;
            }
        }
        if (4 < uVar37) {
            puVar23 = puVar2;
            uVar21 = uVar37;
            while (puVar23 = func_0x07849880(puVar23,0x5f,uVar21 - 4), puVar23 != NULL) {
                if (*puVar23 == 0x7433735f && puVar23[4] == 99) {
                    if ((puVar23 != puVar1) && (puVar23 - puVar2 != -1)) goto code_r0x077e825c;
                    break;
                }
                puVar23 = puVar23 + 1;
                uVar21 = puVar1 - puVar23;
                if (uVar21 < 5) break;
            }
        }
        if (3 < uVar37) {
            puVar23 = puVar2;
            uVar21 = uVar37;
            while (puVar23 = func_0x07849880(puVar23,0x5f,uVar21 - 3), puVar23 != NULL) {
                if (*puVar23 == 0x7478645f) {
                    if ((puVar23 != puVar1) && (puVar23 - puVar2 != -1)) goto code_r0x077e825c;
                    break;
                }
                puVar23 = puVar23 + 1;
                uVar21 = puVar1 - puVar23;
                if (uVar21 < 4) break;
            }
            if (4 < uVar37) {
                puVar23 = puVar2;
                while (puVar23 = func_0x07849880(puVar23,0x5f,uVar37 - 4), puVar23 != NULL) {
                    if (*puVar23 == 0x7470625f && puVar23[4] == 99) {
                        if ((puVar23 != puVar1) && (puVar23 - puVar2 != -1)) {
code_r0x077e825c:
                            /*_ZNSt6__ndk1plIcNS_11char_traitsIcEENS_9allocatorIcEEEENS_12basic_stringIT_T0_T1_EEPKS6_RKS9_*/std::__ndk1::basic_string<char, std::__ndk1::char_traits<char>, std::__ndk1::allocator<char>> std::__ndk1::operator+<char, std::__ndk1::char_traits<char>, std::__ndk1::allocator<char>>(char const*, std::__ndk1::basic_string<char, std::__ndk1::char_traits<char>, std::__ndk1::allocator<char>> const&)(auStack_c0,0x2a069,puVar31);
                            uVar37 = auStack_c0[0] >> 1;
                            uVar21 = uStack_d8;
                            if ((auStack_c0[0] & 1) != 0) {
                                uVar37 = uStack_b8;
                                uVar21 = uStack_b0;
                            }
                            /*_ZNSt6__ndk112basic_stringIcNS_11char_traitsIcEENS_9allocatorIcEEE6appendEPKcm*/std::__ndk1::basic_string<char, std::__ndk1::char_traits<char>, std::__ndk1::allocator<char>>::append(char const*, unsigned long)(&uStack_a8,uVar21,uVar37);
                            if ((auStack_c0[0] & 1) != 0) {
                                /*_ZdlPv*/operator delete(void*)(uStack_b0);
                            }
                        }
                        break;
                    }
                    puVar23 = puVar23 + 1;
                    uVar37 = puVar1 - puVar23;
                    if (uVar37 < 5) break;
                }
            }
        }
        puVar31 = puVar31 + 3;
    } while (puVar31 != puVar34);
    iVar14 = iStack_c8;
    pcVar46 = pcStack_100;
code_r0x077e82e8:
    iVar15 = iStack_d0;
    auStack_c0[0] = 0;
    func_0x0784af20(0x86a2,auStack_c0);
    puVar32 = puStack_f8;
    uVar37 = auStack_c0[0];
    if (auStack_c0[0] < 1) {
        uVar47 = 0;
        puVar24 = NULL;
    }
    else {
        iVar16 = uVar37 * 4;
        puVar24 = /*_Znwm*/operator new(unsigned long)(iVar16);
        func_0x078497a0(puVar24,0,iVar16);
        func_0x0784af20(0x86a3,puVar24);
        uVar21 = iVar16 - 4;
        if (uVar21 < 0x1c) {
            uVar47 = 0;
            puVar35 = puVar24;
code_r0x077e84d0:
            do {
                puVar36 = puVar35 + 1;
                uVar47 = *puVar35 >> 2 == 0x20fc | uVar47;
                puVar35 = puVar36;
            } while (puVar36 != puVar24 + uVar37);
        }
        else {
            uVar22 = (uVar21 >> 2) + 1;
            if (uVar21 < 0x7c) {
                uVar47 = 0;
                uVar33 = 0;
code_r0x077e842c:
                uVar21 = uVar22 & 0x7ffffffffffffff8;
                puVar35 = puVar24 + uVar21;
                iVar16 = uVar33 - uVar21;
                puVar36 = puVar24 + uVar33;
                uVar48 = uVar47;
                uVar49 = uVar47;
                uVar50 = uVar47;
                uVar51 = uVar47;
                uVar52 = uVar47;
                uVar53 = uVar47;
                uVar54 = uVar47;
                do {
                    iVar16 = iVar16 + 8;
                    uVar47 = -((*puVar36 & 0xfffffffc) == 0x83f0) | uVar47;
                    uVar48 = -((*puVar36 >> 0x20 & 0xfffffffc) == 0x83f0) | uVar48;
                    uVar49 = -((*(puVar36 + 2) & 0xfffffffc) == 0x83f0) | uVar49;
                    uVar50 = -((*(puVar36 + 2) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar50;
                    uVar51 = -((*(puVar36 + 4) & 0xfffffffc) == 0x83f0) | uVar51;
                    uVar52 = -((*(puVar36 + 4) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar52;
                    uVar53 = -((*(puVar36 + 6) & 0xfffffffc) == 0x83f0) | uVar53;
                    uVar54 = -((*(puVar36 + 6) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar54;
                    puVar36 = puVar36 + 8;
                } while (iVar16 != 0);
                uVar47 = NEON_umaxv(CONCAT17(-(uVar54 << 7 < '\0'),
                                             CONCAT16(-(uVar53 << 7 < '\0'),
                                                      CONCAT15(-(uVar52 << 7 < '\0'),
                                                               CONCAT14(-(uVar51 << 7 < '\0'),
                                                                        CONCAT13(-(uVar50 << 7 < '\0'),
                                                                                 CONCAT12(-(uVar49 << 7 < '\0'),
                                                                                          CONCAT11(-(uVar48 << 7 < '\0')
                                                                                                   ,-(uVar47 << 7 <
                                                                                                      '\0')))))))),1);
                uVar47 = uVar47 & 1;
                if (uVar22 != uVar21) goto code_r0x077e84d0;
            }
            else {
                uVar47 = 0;
                uVar48 = 0;
                uVar49 = 0;
                uVar50 = 0;
                uVar51 = 0;
                uVar52 = 0;
                uVar53 = 0;
                uVar54 = 0;
                uVar55 = 0;
                uVar56 = 0;
                uVar57 = 0;
                uVar58 = 0;
                uVar59 = 0;
                uVar60 = 0;
                uVar61 = 0;
                uVar62 = 0;
                uVar17 = 0;
                uVar18 = 0;
                uVar33 = uVar22 & 0x7fffffffffffffe0;
                puVar35 = puVar24 + 0x10;
                uVar21 = uVar33;
                do {
                    uVar21 = uVar21 - 0x20;
                    Var5 = CONCAT14(-((*(puVar35 + -4) >> 0x20 & 0xfffffffc) == 0x83f0),
                                    -((*(puVar35 + -4) & 0xfffffffc) == 0x83f0)) & 0xffff0000ffff;
                    Var6 = CONCAT12(-((*(puVar35 + -0x10) >> 0x20 & 0xfffffffc) == 0x83f0),
                                    -((*(puVar35 + -0x10) & 0xfffffffc) == 0x83f0)) & 0xff00ff;
                    uVar47 = Var6 | uVar47;
                    uVar48 = Var6 >> 0x10 | uVar48;
                    uVar49 = -((*(puVar35 + -0xe) & 0xfffffffc) == 0x83f0) | uVar49;
                    uVar50 = -((*(puVar35 + -0xe) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar50;
                    uVar51 = -((*(puVar35 + -0xc) & 0xfffffffc) == 0x83f0) | uVar51;
                    uVar52 = -((*(puVar35 + -0xc) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar52;
                    uVar53 = -((*(puVar35 + -10) & 0xfffffffc) == 0x83f0) | uVar53;
                    uVar54 = -((*(puVar35 + -10) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar54;
                    uVar55 = -((*(puVar35 + -8) & 0xfffffffc) == 0x83f0) | uVar55;
                    uVar56 = -((*(puVar35 + -8) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar56;
                    uVar57 = -((*(puVar35 + -6) & 0xfffffffc) == 0x83f0) | uVar57;
                    uVar58 = -((*(puVar35 + -6) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar58;
                    uVar59 = Var5 | uVar59;
                    uVar60 = Var5 >> 0x20 | uVar60;
                    uVar61 = -((*(puVar35 + -2) & 0xfffffffc) == 0x83f0) | uVar61;
                    uVar62 = -((*(puVar35 + -2) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar62;
                    uVar63 = -((*puVar35 & 0xfffffffc) == 0x83f0) | uVar17;
                    uVar64 = -((*puVar35 >> 0x20 & 0xfffffffc) == 0x83f0) | uVar17 >> 8;
                    uVar65 = -((*(puVar35 + 2) & 0xfffffffc) == 0x83f0) | uVar17 >> 0x10;
                    uVar66 = -((*(puVar35 + 2) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar17 >> 0x18;
                    uVar67 = -((*(puVar35 + 4) & 0xfffffffc) == 0x83f0) | uVar17 >> 0x20;
                    uVar68 = -((*(puVar35 + 4) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar17 >> 0x28;
                    uVar69 = -((*(puVar35 + 6) & 0xfffffffc) == 0x83f0) | uVar17 >> 0x30;
                    uVar70 = -((*(puVar35 + 6) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar17 >> 0x38;
                    uVar17 = CONCAT17(uVar70,CONCAT16(uVar69,CONCAT15(uVar68,CONCAT14(uVar67,CONCAT13(uVar66,
                                                            CONCAT12(uVar65,CONCAT11(uVar64,uVar63)))))));
                    uVar71 = -((*(puVar35 + 8) & 0xfffffffc) == 0x83f0) | uVar18;
                    uVar72 = -((*(puVar35 + 8) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar18 >> 8;
                    uVar73 = -((*(puVar35 + 10) & 0xfffffffc) == 0x83f0) | uVar18 >> 0x10;
                    uVar74 = -((*(puVar35 + 10) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar18 >> 0x18;
                    uVar75 = -((*(puVar35 + 0xc) & 0xfffffffc) == 0x83f0) | uVar18 >> 0x20;
                    uVar76 = -((*(puVar35 + 0xc) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar18 >> 0x28;
                    uVar77 = -((*(puVar35 + 0xe) & 0xfffffffc) == 0x83f0) | uVar18 >> 0x30;
                    uVar78 = -((*(puVar35 + 0xe) >> 0x20 & 0xfffffffc) == 0x83f0) | uVar18 >> 0x38;
                    uVar18 = CONCAT17(uVar78,CONCAT16(uVar77,CONCAT15(uVar76,CONCAT14(uVar75,CONCAT13(uVar74,
                                                            CONCAT12(uVar73,CONCAT11(uVar72,uVar71)))))));
                    puVar35 = puVar35 + 0x20;
                } while (uVar21 != 0);
                auVar4[1] = -((uVar48 | uVar64) << 7 < '\0');
                auVar4[0] = -((uVar47 | uVar63) << 7 < '\0');
                auVar4[2] = -((uVar49 | uVar65) << 7 < '\0');
                auVar4[3] = -((uVar50 | uVar66) << 7 < '\0');
                auVar4[4] = -((uVar51 | uVar67) << 7 < '\0');
                auVar4[5] = -((uVar52 | uVar68) << 7 < '\0');
                auVar4[6] = -((uVar53 | uVar69) << 7 < '\0');
                auVar4[7] = -((uVar54 | uVar70) << 7 < '\0');
                auVar4[8] = -((uVar55 | uVar71) << 7 < '\0');
                auVar4[9] = -((uVar56 | uVar72) << 7 < '\0');
                auVar4[10] = -((uVar57 | uVar73) << 7 < '\0');
                auVar4[0xb] = -((uVar58 | uVar74) << 7 < '\0');
                auVar4[0xc] = -((uVar59 | uVar75) << 7 < '\0');
                auVar4[0xd] = -((uVar60 | uVar76) << 7 < '\0');
                auVar4[0xe] = -((uVar61 | uVar77) << 7 < '\0');
                auVar4[0xf] = -((uVar62 | uVar78) << 7 < '\0');
                uVar47 = NEON_umaxv(auVar4,1);
                uVar47 = uVar47 & 1;
                if (uVar22 != uVar33) {
                    if ((uVar22 & 0x18) == 0) {
                        puVar35 = puVar24 + uVar33;
                        goto code_r0x077e84d0;
                    }
                    goto code_r0x077e842c;
                }
            }
        }
        if ((uVar47 != 0) && (*pcVar46 == '\0')) {
            uVar47 = 1;
            *pcVar46 = '\x01';
        }
    }
    uVar37 = &uStack_a8 | 1;
    uVar21 = uStack_a8 >> 1 & 0x7f;
    if ((uStack_a8 & 1) != 0) {
        uVar37 = uStack_98;
        uVar21 = uStack_a0;
    }
    uVar22 = 0x32143;
    if (uVar21 != 0) {
        uVar22 = uVar37;
    }
    uVar17 = 0x50f34;
    if (uVar47 == 0) {
        uVar17 = 0x31e61;
    }
    func_0x077f4a88(0x3af3a,uVar22,auStack_c0[0],uVar17);
    if (puVar24 != NULL) {
        /*_ZdlPv*/operator delete(void*)(puVar24);
    }
    if ((uStack_a8 & 1) != 0) {
        /*_ZdlPv*/operator delete(void*)(uStack_98);
    }
    if (uStack_88 == puStack_80) {
        *(iVar15 + 0x702) = 0;
        *(iVar15 + 0x6f9) = 0x100;
        *(iVar15 + 0x6fb) = 0;
        *(iVar15 + 0x6ff) = 0;
    }
    else {
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x23) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if ((((*puVar2 == 0x745f52484b5f4c47 && *(puVar2 + 8) == 0x635f657275747865) &&
                     *(puVar2 + 0x10) == 0x6973736572706d6f) && *(puVar2 + 0x18) == 0x5f637473615f6e6f) &&
                    *(puVar2 + 0x1b) == 0x72646c5f63747361) {
                    uVar29 = 1;
                    goto code_r0x077e8634;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e8634:
        *(iVar15 + 0x6f9) = uVar29;
        *(iVar15 + 0x6fa) = 1;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x1e) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if (((*puVar2 == 0x745f5458455f4c47 && *(puVar2 + 8) == 0x665f657275747865) &&
                    *(puVar2 + 0x10) == 0x47425f74616d726f) && *(puVar2 + 0x16) == 0x3838383841524742) {
                    uVar29 = 1;
                    goto code_r0x077e86e0;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e86e0:
        *(iVar15 + 0x6fb) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x18) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if ((*puVar2 == 0x765f5458455f4c47 && *(puVar2 + 8) == 0x72615f7865747265) &&
                    *(puVar2 + 0x10) == 0x617267625f796172) {
                    uVar29 = 1;
                    goto code_r0x077e8780;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e8780:
        *(iVar15 + 0x6fc) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x13) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if ((*puVar2 == 0x635f5458455f4c47 && *(puVar2 + 8) == 0x746e6f635f70696c) &&
                    *(puVar2 + 0xb) == 0x6c6f72746e6f635f) {
                    uVar29 = 1;
                    goto code_r0x077e8810;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e8810:
        *(iVar15 + 0x6fd) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x15) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if ((*puVar2 == 0x625f5458455f4c47 && *(puVar2 + 8) == 0x74735f7265666675) &&
                    *(puVar2 + 0xd) == 0x656761726f74735f) {
                    uVar29 = 1;
                    goto code_r0x077e88b0;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e88b0:
        *(iVar15 + 0x702) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x19) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if (((*puVar2 == 0x635f5458455f4c47 && *(puVar2 + 8) == 0x6675625f726f6c6f) &&
                    *(puVar2 + 0x10) == 0x616f6c665f726566) && puVar2[0x18] == 0x74) {
                    uVar29 = 1;
                    goto code_r0x077e894c;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e894c:
        *(iVar15 + 0x6fe) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x1e) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if (((*puVar2 == 0x635f5458455f4c47 && *(puVar2 + 8) == 0x6675625f726f6c6f) &&
                    *(puVar2 + 0x10) == 0x666c61685f726566) && *(puVar2 + 0x16) == 0x74616f6c665f666c) {
                    uVar29 = 1;
                    goto code_r0x077e89e4;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e89e4:
        *(iVar15 + 0x6ff) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x1b) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if (((*puVar2 == 0x745f53454f5f4c47 && *(puVar2 + 8) == 0x665f657275747865) &&
                    *(puVar2 + 0x10) == 0x6e696c5f74616f6c) && *(puVar2 + 0x13) == 0x7261656e696c5f74) {
                    uVar29 = 1;
                    goto code_r0x077e8a8c;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
        uVar29 = 0;
code_r0x077e8a8c:
        *(iVar15 + 0x700) = uVar29;
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x21) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if ((((*puVar2 == 0x745f5458455f4c47 && *(puVar2 + 8) == 0x665f657275747865) &&
                     *(puVar2 + 0x10) == 0x6e615f7265746c69) && *(puVar2 + 0x18) == 0x69706f72746f7369) &&
                    puVar2[0x20] == 99) {
                    *(iVar15 + 0x701) = 1;
                    uStack_a8 = CONCAT44(uStack_a8._4_4_,0x3f800000);
                    /*glGetFloatv*/glGetFloatv(0x84ff,&uStack_a8);
                    *(iVar15 + 0x6f4) = uStack_a8;
                    if (uStack_88 != puStack_80) goto code_r0x077e8b84;
                    goto code_r0x077e8c40;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
    }
    *(iVar15 + 0x701) = 0;
    *(iVar15 + 0x6f4) = 0x3f800000;
    if (uStack_88 != puStack_80) {
code_r0x077e8b84:
        puVar34 = uStack_88 + 2;
        do {
            uVar47 = puVar34[-2];
            uVar37 = uVar47 >> 1;
            if ((uVar47 & 1) != 0) {
                uVar37 = puVar34[-1];
            }
            if (uVar37 == 0x19) {
                puVar2 = puVar34 + -0xf;
                if ((uVar47 & 1) != 0) {
                    puVar2 = *puVar34;
                }
                if (((*puVar2 == 0x635f5458455f4c47 && *(puVar2 + 8) == 0x6c6c75635f70696c) &&
                    *(puVar2 + 0x10) == 0x636e61747369645f) && puVar2[0x18] == 0x65) {
                    iVar16 = /*getenv@LIBC*/getenv(0x31b2c);
                    if (iVar16 == 0) {
                        uStack_a8 = uStack_a8 & 0xffffffff00000000;
                        func_0x0784af20(0xd32,&uStack_a8);
                        *(iVar14 + 8) = 5 < uStack_a8;
                    }
                    break;
                }
            }
            puVar31 = puVar34 + 1;
            puVar34 = puVar34 + 3;
        } while (puVar31 != puStack_80);
    }
code_r0x077e8c40:
    iVar16 = /*getenv@LIBC*/getenv(0x32280);
    if ((iVar16 == 0) && (iVar16 = /*getenv@LIBC*/getenv(0x335a4), iVar16 != 0)) {
        uVar30 = 1;
        if (*(iVar14 + 8) == '\0') {
            uVar30 = 2;
        }
    }
    else {
        uVar30 = 0;
        *(iVar14 + 8) = 0;
    }
    func_0x0781bea4(uVar30);
    func_0x077f4a88(0x4b6c3,puStack_e8,puVar32,puStack_f0);
    iVar12 = func_0x0781beb0();
    uVar17 = 0x586ae;
    if (*(iVar14 + 8) != '\0') {
        uVar17 = 0x50f41;
    }
    uVar18 = 0x286d4;
    if (iVar12 != 0) {
        uVar18 = uVar17;
    }
    func_0x077f4a88(0x4cd7a,uVar18);
    uStack_110 = *(iVar15 + 0x6fe);
    uStack_108 = *(iVar15 + 0x700);
    func_0x077f4a88(SUB81(*(iVar15 + 0x6f4),0),0x4f29b,*(iVar15 + 0x6d8),*(iVar15 + 0x6e0),*(iVar15 + 0x6f8),
                    *(iVar15 + 0x6f9),*(iVar15 + 0x6fb),*(iVar15 + 0x6fc),*(iVar15 + 0x6fd));
    puVar34 = uStack_88;
    if (uStack_88 != NULL) {
        if (puStack_80 != uStack_88) {
            puVar31 = puStack_80;
            do {
                puVar38 = puVar31 + -3;
                if ((*puVar38 & 1) != 0) {
                    /*_ZdlPv*/operator delete(void*)(puVar31[-1]);
                }
                puVar31 = puVar38;
            } while (puVar38 != puVar34);
        }
        puStack_80 = puVar34;
        /*_ZdlPv*/operator delete(void*)(uStack_88);
    }
    iVar15 = /*getenv@LIBC*/getenv(0x55d0a);
    *(iVar14 + 0xc59) = iVar15 != 0;
    if (((iVar15 == 0) && (iVar15 = func_0x078497e0(puVar32,0x58673), iVar15 != 0)) &&
       (iVar15 = /*getenv@LIBC*/getenv(0x36900), iVar15 == 0)) {
        *(iVar14 + 0xc59) = 1;
        func_0x077f4a88(0x418ba);
    }
    iVar15 = /*getenv@LIBC*/getenv(0x44c1a);
    *(iVar14 + 0xc5a) = iVar15 != 0;
    iVar15 = /*getenv@LIBC*/getenv(0x48d77);
    *(iVar14 + 0xc5b) = iVar15 != 0;
    iVar15 = /*getenv@LIBC*/getenv(0x26f7f);
    if (iVar15 != 0) {
        iVar15 = func_0x0784af10(0x1f03);
        iVar16 = /*SDL_GL_GetProcAddress*/SDL_GL_GetProcAddress(0x58679);
        *(iVar14 + 0x2a0) = iVar16;
        if (iVar15 == 0) {
            bVar11 = false;
        }
        else {
            iVar15 = func_0x078497e0(iVar15,0x2b851);
            bVar11 = iVar15 != 0 && iVar16 != 0;
        }
        *(iVar14 + 0x248) = bVar11;
        /*getenv@LIBC*/getenv(0x26f7f);
        iVar12 = func_0x07849a40();
        if (9 < iVar12) {
            *(iVar14 + 0x260) = iVar12;
        }
        *(iVar14 + 0x249) = bVar11 ^ 1;
        uVar17 = 0x4bbef;
        if (!bVar11) {
            uVar17 = 0x3ffbc;
        }
        func_0x077f4a88(0x54374,uVar17);
    }
    uStack_88 = uStack_88 & 0xffffffff00000000;
    uStack_a8 = uStack_a8 & 0xffffffff00000000;
    func_0x0784af20(0x821b,&uStack_88);
    func_0x0784af20(0x821c,&uStack_a8);
    iVar12 = uStack_88;
    if (uStack_88 < 4) {
        bVar11 = (uStack_88 == 3 && uStack_a8 != 0) && (uStack_88 != 3 || -1 < uStack_a8);
    }
    else {
        bVar11 = true;
    }
    *(iVar14 + 0x2e8) = bVar11;
    iVar15 = /*getenv@LIBC*/getenv(0x46947);
    if (iVar15 == 0) {
code_r0x077e8efc:
        uVar18 = 0x31e61;
        uVar17 = 0x483f7;
        *(iVar14 + 0x660) = 0;
    }
    else {
        iVar15 = /*getenv@LIBC*/getenv(0x3d15d);
        bVar9 = iVar15 == 0;
        if (iVar12 < 4) {
            cVar10 = false;
            if (((iVar12 == 3) && (1 < uStack_a8)) && (iVar15 == 0)) goto code_r0x077e8f3c;
        }
        else {
            if (iVar15 != 0) goto code_r0x077e8efc;
            bVar9 = true;
code_r0x077e8f3c:
            iVar15 = /*getenv@LIBC*/getenv(0x2f1a3);
            cVar10 = iVar15 == 0;
        }
        uVar17 = 0x483f7;
        *(iVar14 + 0x661) = cVar10;
        *(iVar14 + 0x660) = bVar11 & bVar9;
        if (bVar11 & bVar9) {
            func_0x0784af20(0x82d9,iVar14 + 0x664);
            cVar10 = *(iVar14 + 0x661);
            uVar17 = 0x483f7;
            if (*(iVar14 + 0x660) != '\0') {
                uVar17 = 0x58692;
            }
        }
        uVar18 = 0x31e61;
        if (cVar10 != '\0') {
            uVar18 = 0x35160;
        }
    }
    iVar15 = iStack_d0;
    func_0x077f4a88(0x40012,uVar17,uVar18);
    iVar16 = func_0x0784af10(0x1f01);
    iVar20 = func_0x0784af10(0x1f02);
    iVar25 = /*getenv@LIBC*/getenv(0x49d6b);
    if (iVar25 == 0) {
        if ((iVar16 == 0) || (iVar16 = func_0x078497e0(iVar16,0x36915), iVar16 == 0)) {
            if (iVar20 != 0) {
                iVar16 = func_0x078497e0(iVar20,0x44c26);
                bVar11 = iVar16 == 0;
                goto code_r0x077e8fe8;
            }
            bVar11 = false;
        }
        else {
            bVar11 = true;
        }
    }
    else {
        iVar12 = func_0x07849a40();
        bVar11 = iVar12 == 0;
code_r0x077e8fe8:
        bVar11 = !bVar11;
    }
    *(iVar14 + 0x662) = bVar11;
    iVar12 = func_0x07672910(0x4b6b4,0);
    if (iVar12 == 0) {
        if (*(iVar14 + 0x662) == '\0') goto code_r0x077e9008;
        uVar17 = 0x4cd2a;
    }
    else {
        *(iVar14 + 0x662) = 0;
code_r0x077e9008:
        uVar17 = 0x29d4b;
    }
    func_0x077f4a88(0x4840a,uVar17);
    auStack_c0[0] = 0;
    func_0x0784af20(0x8dfc,auStack_c0);
    uVar8 = auStack_c0[0];
    uVar17 = 0x3af0b;
    *(iVar14 + 0x2ec) = auStack_c0[0];
    bVar11 = false;
    if (*(iVar14 + 0x2e8) != '\0') {
        iVar16 = /*getenv@LIBC*/getenv(0x3028b);
        bVar11 = iVar16 != 0;
        uVar17 = 0x3691e;
        if (!bVar11) {
            uVar17 = 0x3af0b;
        }
    }
    *(iVar14 + 0x2e9) = bVar11;
    func_0x077f4a88(0x3aeea,uVar17,uVar8);
    uVar37 = uStack_88;
    cVar10 = *(iVar15 + 0x6f9);
    cVar3 = *(iVar14 + 0xc59);
    if (cVar10 == '\0') {
        cVar44 = *(iVar15 + 0x6f8);
        bVar11 = false;
    }
    else {
        cVar44 = *(iVar15 + 0x6f8);
        bVar11 = false;
        if (((cVar3 != '\0' || cVar44 == '\0') && (*(iStack_c8 + 0xc5a) == '\0')) &&
           ((3 < uStack_88 || ((bVar11 = false, uStack_88 == 3 && (0 < uStack_a8)))))) {
            iVar14 = /*getenv@LIBC*/getenv(0x38665);
            bVar11 = iVar14 == 0;
        }
    }
    iVar14 = iStack_c8;
    uVar30 = uStack_e0;
    *(iStack_c8 + 0xc5c) = bVar11;
    if ((cVar44 == '\0') || (cVar3 != '\0')) {
        uVar17 = 0x302a0;
        if (bVar11 == false) {
            uVar17 = 0x4cd59;
        }
        if (*(iStack_c8 + 0xc5a) != '\0' || cVar10 == '\0') {
            uVar17 = 0x4841c;
        }
    }
    else {
        uVar17 = 0x52a3a;
    }
    func_0x077f4a88(0x55d1f,uVar37 & 0xffffffff,uStack_a8 & 0xffffffff,uVar17);
    if (*(iStack_d0 + 0x6fe) == '\0') {
        if ((3 < uStack_88) || ((uStack_88 == 3 && (1 < uStack_a8)))) goto code_r0x077e91bc;
code_r0x077e91fc:
        *(iVar14 + 0xc58) = 0;
        uVar17 = 0x4317f;
    }
    else {
code_r0x077e91bc:
        iVar15 = /*getenv@LIBC*/getenv(0x36ef3);
        if (iVar15 == 0) goto code_r0x077e91fc;
        iVar15 = /*getenv@LIBC*/getenv(0x4fa4e);
        *(iVar14 + 0xc58) = iVar15 == 0;
        uVar17 = 0x3c566;
        if (iVar15 != 0) {
            uVar17 = 0x4317f;
        }
    }
    func_0x077f4a88(0x5b536,uVar17);
    if ((*(iStack_d0 + 0x6f8) == '\0') || (*(iVar14 + 0xc59) != '\0')) {
        uVar17 = 0x4cd59;
        if (*(iVar14 + 0xc5c) != '\0') {
            uVar17 = 0x302a0;
        }
        if (*(iStack_d0 + 0x6f9) == '\0' || (*(iVar14 + 0xc5a) != '\0' || *(iVar14 + 0xc5b) != '\0')) {
            uVar17 = 0x4841c;
        }
        func_0x077f4a88(0x55d43,uVar17);
    }
    func_0x077f4b3c(iVar14,*(iVar14 + 0x45b0));
    uVar7 = uStack_dc;
    func_0x077f4a88(0x2b86d,uStack_dc,uVar30);
    uVar37 = func_0x077f4ff8(iVar14,uVar7,uVar30);
    if ((uVar37 & 1) == 0) {
        func_0x077f4a88(0x3e411);
        return 0;
    }
    *(iVar14 + 0x7c4) = 0xffffffff;
    /*glBindVertexArray*/glBindVertexArray(*(*(iVar14 + 0x830) + 0x10));
    func_0x0784af30(0xb71);
    func_0x0784af30(0xb44);
    func_0x0784af30(0xbe2);
    /*glGenBuffers*/glGenBuffers(1,iVar14 + 0xec8);
    /*glBindBuffer*/glBindBuffer(0x8892,*(iVar14 + 0xec8));
    /*glBufferData*/glBufferData(0x8892,0x400000,0,0x88e0);
    /*glGenBuffers*/glGenBuffers(1,iVar14 + 0xecc);
    /*glBindBuffer*/glBindBuffer(0x8893,*(iVar14 + 0xecc));
    /*glBufferData*/glBufferData(0x8893,0x400000,0,0x88e0);
    iVar15 = /*getenv@LIBC*/getenv(0x44c2b);
    if (iVar15 == 0) {
        if ((*(iStack_d0 + 0x702) == '\0') || (pcVar26 = /*SDL_GL_GetProcAddress*/SDL_GL_GetProcAddress(0x52a46), pcVar26 == NULL)) {
            uVar17 = 0x3af6d;
        }
        else {
            puVar39 = iVar14 + 0x1cc;
            /*glGenBuffers*/glGenBuffers(1,puVar39);
            /*glBindBuffer*/glBindBuffer(0x8f37,*(iVar14 + 0x1cc));
            (*pcVar26)(0x8f37,0x3000000,0,0xc2);
            iVar15 = /*glMapBufferRange*/glMapBufferRange(0x8f37,0,0x3000000,0xc2);
            *(iVar14 + 0x1d0) = iVar15;
            if (iVar15 != 0) {
                *(iVar14 + 0x1d8) = 0x3000000;
                func_0x077f4a88(0x50f6a,0x30);
                goto code_r0x077e93f4;
            }
            /*glDeleteBuffers*/glDeleteBuffers(1,puVar39);
            uVar17 = 0x49d9d;
            *puVar39 = 0;
        }
        func_0x077f4a88(uVar17);
    }
code_r0x077e93f4:
    iVar15 = iStack_d0;
    bVar11 = false;
    if (*(iVar14 + 0x1d0) != 0) {
        iVar16 = /*getenv@LIBC*/getenv(0x50f14);
        bVar11 = iVar16 == 0;
    }
    *(iVar15 + 0x703) = bVar11;
    func_0x0784af20(0x8a34,iVar14 + 0x684);
    if (*(iVar14 + 0x684) < 0x10) {
        *(iVar14 + 0x684) = 0x10;
    }
    uVar17 = 0x40025;
    if (*(iVar15 + 0x703) != '\0') {
        uVar17 = 0x3c580;
    }
    func_0x077f4a88(0x50f1f,uVar17);
    return 1;
}

| ?== x86 `e asm.arch`  strcmp two strings


int64_t 