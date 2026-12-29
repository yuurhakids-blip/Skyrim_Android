void fcn.077e9554(int64_t arg1)

{
    int64_t iVar1;
    ulong *puVar2;
    int64_t *piVar3;
    int64_t *piVar4;
    ulong *puVar5;
    int64_t iVar6;
    uint *puVar7;
    ulong *puVar8;
    int64_t iVar9;
    int64_t *piVar10;
    uint *puVar11;
    int64_t iVar12;
    int64_t *piVar13;
    ulong uStack_50;
    ulong uStack_48;
    
    if (*(arg1 + 0x45b0) != 0) {
        puVar5 = *(arg1 + 0x830);
        if (puVar5 != NULL) {
            uStack_48 = puVar5[1];
            uStack_50 = *puVar5;
            /*glDeleteFramebuffers*/glDeleteFramebuffers(4,&uStack_50);
            /*glDeleteVertexArrays*/glDeleteVertexArrays(1,*(arg1 + 0x830) + 0x10);
        }
        if (*(arg1 + 0x820) != 0) {
            piVar10 = *(arg1 + 0x818);
            while (piVar10 != NULL) {
                iVar9 = *piVar10;
                func_0x077f4a04(piVar10 + 2);
                /*_ZdlPv*/operator delete(void*)(piVar10);
                piVar10 = iVar9;
            }
            iVar9 = *(arg1 + 0x810);
            *(arg1 + 0x818) = 0;
            if (iVar9 != 0) {
                iVar6 = 0;
                do {
                    *(*(arg1 + 0x808) + iVar6 * 8) = 0;
                    iVar6 = iVar6 + 1;
                } while (iVar9 != iVar6);
            }
            *(arg1 + 0x820) = 0;
        }
        iVar9 = *(arg1 + 0x8b8);
        iVar6 = *(arg1 + 0x8c0);
        *(arg1 + 0x830) = 0;
        for (; iVar9 != iVar6; iVar9 = iVar9 + 0x2c) {
            if (*(iVar9 + 0x20) != '\0') {
                func_0x0784af90(1,iVar9);
            }
        }
        for (piVar10 = *(arg1 + 0xc40); piVar10 != NULL; piVar10 = *piVar10) {
            /*glDeleteSamplers*/glDeleteSamplers(1,piVar10 + 3);
        }
        iVar9 = *(arg1 + 0x8b8);
        if (iVar9 != 0) {
            *(arg1 + 0x8c0) = iVar9;
            /*_ZdlPv*/operator delete(void*)();
        }
        *(arg1 + 0x8b8) = 0;
        *(arg1 + 0x8c0) = 0;
        *(arg1 + 0x8c8) = 0;
        if (*(arg1 + 0x8d0) != 0) {
            *(arg1 + 0x8d8) = *(arg1 + 0x8d0);
            /*_ZdlPv*/operator delete(void*)();
        }
        *(arg1 + 0x8d0) = 0;
        *(arg1 + 0x8d8) = 0;
        *(arg1 + 0x8e0) = 0;
        if (*(arg1 + 0x8e8) != 0) {
            *(arg1 + 0x8f0) = *(arg1 + 0x8e8);
            /*_ZdlPv*/operator delete(void*)();
        }
        *(arg1 + 0x8e8) = 0;
        *(arg1 + 0x8f0) = 0;
        *(arg1 + 0x900) = 0;
        *(arg1 + 0x8f8) = 0;
        if (*(arg1 + 0xc48) != 0) {
            piVar10 = *(arg1 + 0xc40);
            while (piVar10 != NULL) {
                piVar10 = *piVar10;
                /*_ZdlPv*/operator delete(void*)();
            }
            iVar9 = *(arg1 + 0xc38);
            *(arg1 + 0xc40) = 0;
            if (iVar9 != 0) {
                iVar6 = 0;
                do {
                    *(*(arg1 + 0xc30) + iVar6 * 8) = 0;
                    iVar6 = iVar6 + 1;
                } while (iVar9 != iVar6);
            }
            *(arg1 + 0xc48) = 0;
        }
        iVar9 = *(arg1 + 0xd08);
        iVar6 = *(arg1 + 0xd10);
        *(arg1 + 0x920) = 0;
        *(arg1 + 0x93c) = 0;
        *(arg1 + 0x958) = 0;
        *(arg1 + 0x974) = 0;
        *(arg1 + 0x990) = 0;
        *(arg1 + 0x9ac) = 0;
        *(arg1 + 0x9c8) = 0;
        *(arg1 + 0x9e4) = 0;
        *(arg1 + 0xa00) = 0;
        *(arg1 + 0xa1c) = 0;
        *(arg1 + 0xa38) = 0;
        *(arg1 + 0xa54) = 0;
        *(arg1 + 0xa70) = 0;
        *(arg1 + 0xa8c) = 0;
        *(arg1 + 0xaa8) = 0;
        *(arg1 + 0xac4) = 0;
        *(arg1 + 0xae0) = 0;
        *(arg1 + 0xafc) = 0;
        *(arg1 + 0xb18) = 0;
        *(arg1 + 0xb34) = 0;
        for (; iVar9 != iVar6; iVar9 = iVar9 + 0x40) {
            if (*(iVar9 + 10) != '\0') {
                /*glDeleteBuffers*/glDeleteBuffers(1,iVar9);
                iVar1 = *(iVar9 + 0x18);
                for (iVar12 = *(iVar9 + 0x10); iVar12 != iVar1; iVar12 = iVar12 + 0x18) {
                    /*glDeleteBuffers*/glDeleteBuffers(1,iVar12);
                }
            }
        }
        puVar11 = *(arg1 + 0xdb0);
        for (puVar7 = *(arg1 + 0xda8); puVar7 != puVar11; puVar7 = puVar7 + 0x62) {
            if (*(puVar7 + 1) != '\0') {
                /*glDeleteProgram*/glDeleteProgram(*puVar7);
            }
        }
        if (*(arg1 + 0x2f4) != 0 || *(arg1 + 0x2fc) != 0) {
            func_0x077f4a88(0x59c37,*(arg1 + 0x2fc),*(arg1 + 0x2f4),*(arg1 + 0x2f8));
        }
        iVar9 = *(arg1 + 0x300);
        iVar6 = *(arg1 + 0x308);
        if (iVar9 != iVar6) {
            do {
                /*glDeleteSync*/glDeleteSync(*(iVar9 + 8));
                iVar9 = iVar9 + 0x10;
            } while (iVar9 != iVar6);
            iVar9 = *(arg1 + 0x300);
        }
        iVar6 = *(arg1 + 0xd08);
        *(arg1 + 0x308) = iVar9;
        if (iVar6 != 0) {
            iVar12 = *(arg1 + 0xd10);
            iVar9 = iVar6;
            if (iVar12 != iVar6) {
                do {
                    if (*(iVar12 + -0x30) != 0) {
                        *(iVar12 + -0x28) = *(iVar12 + -0x30);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    iVar12 = iVar12 + -0x40;
                } while (iVar12 != iVar6);
                iVar9 = *(arg1 + 0xd08);
            }
            *(arg1 + 0xd10) = iVar6;
            /*_ZdlPv*/operator delete(void*)(iVar9);
        }
        *(arg1 + 0xd08) = 0;
        *(arg1 + 0xd10) = 0;
        *(arg1 + 0xd18) = 0;
        if (*(arg1 + 0xd20) != 0) {
            *(arg1 + 0xd28) = *(arg1 + 0xd20);
            /*_ZdlPv*/operator delete(void*)();
        }
        iVar9 = *(arg1 + 0xd38);
        *(arg1 + 0xd20) = 0;
        *(arg1 + 0xd28) = 0;
        *(arg1 + 0xd30) = 0;
        if (iVar9 != 0) {
            iVar12 = *(arg1 + 0xd40);
            iVar6 = iVar9;
            if (iVar12 != iVar9) {
                do {
                    if (*(iVar12 + -0x30) != 0) {
                        *(iVar12 + -0x28) = *(iVar12 + -0x30);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    iVar12 = iVar12 + -0x40;
                } while (iVar12 != iVar9);
                iVar6 = *(arg1 + 0xd38);
            }
            *(arg1 + 0xd40) = iVar9;
            /*_ZdlPv*/operator delete(void*)(iVar6);
        }
        piVar10 = *(arg1 + 0xd58);
        *(arg1 + 0xd38) = 0;
        *(arg1 + 0xd40) = 0;
        *(arg1 + 0xd50) = 0;
        *(arg1 + 0xd48) = 0;
        if (piVar10 != NULL) {
            piVar3 = piVar10;
            if (*(arg1 + 0xd60) != piVar10) {
                piVar3 = *(arg1 + 0xd60);
                do {
                    piVar4 = piVar3 + -4;
                    if (*piVar4 != 0) {
                        piVar3[-3] = *piVar4;
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    piVar3 = piVar4;
                } while (piVar4 != piVar10);
                piVar3 = *(arg1 + 0xd58);
            }
            *(arg1 + 0xd60) = piVar10;
            /*_ZdlPv*/operator delete(void*)(piVar3);
        }
        *(arg1 + 0xd58) = 0;
        *(arg1 + 0xd60) = 0;
        *(arg1 + 0xd68) = 0;
        if (*(arg1 + 0xd70) != 0) {
            *(arg1 + 0xd78) = *(arg1 + 0xd70);
            /*_ZdlPv*/operator delete(void*)();
        }
        piVar3 = *(arg1 + 0xd88);
        piVar10 = arg1 + 0xda8;
        *(arg1 + 0xd70) = 0;
        *(arg1 + 0xd78) = 0;
        *(arg1 + 0xd80) = 0;
        if (piVar3 != NULL) {
            piVar4 = piVar3;
            if (*(arg1 + 0xd90) != piVar3) {
                piVar4 = *(arg1 + 0xd90);
                do {
                    piVar13 = piVar4 + -4;
                    if (*piVar13 != 0) {
                        piVar4[-3] = *piVar13;
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    piVar4 = piVar13;
                } while (piVar13 != piVar3);
                piVar4 = *(arg1 + 0xd88);
            }
            *(arg1 + 0xd90) = piVar3;
            /*_ZdlPv*/operator delete(void*)(piVar4);
        }
        iVar9 = *piVar10;
        *(arg1 + 0xd88) = 0;
        *(arg1 + 0xd90) = 0;
        *(arg1 + 0xda0) = 0;
        *(arg1 + 0xd98) = 0;
        if (iVar9 != 0) {
            iVar12 = *(arg1 + 0xdb0);
            iVar6 = iVar9;
            if (iVar12 != iVar9) {
                do {
                    iVar12 = iVar12 + -0x188;
                    func_0x077f4934(iVar12);
                } while (iVar12 != iVar9);
                iVar6 = *piVar10;
            }
            *(arg1 + 0xdb0) = iVar9;
            /*_ZdlPv*/operator delete(void*)(iVar6);
        }
        *piVar10 = 0;
        *(arg1 + 0xdb0) = 0;
        *(arg1 + 0xdb8) = 0;
        if (*(arg1 + 0xdc0) != 0) {
            *(arg1 + 0xdc8) = *(arg1 + 0xdc0);
            /*_ZdlPv*/operator delete(void*)();
        }
        iVar9 = *(arg1 + 0xdd8);
        *(arg1 + 0xdc0) = 0;
        *(arg1 + 0xdc8) = 0;
        *(arg1 + 0xdd0) = 0;
        if (iVar9 != 0) {
            iVar12 = *(arg1 + 0xde0);
            iVar6 = iVar9;
            if (iVar12 != iVar9) {
                do {
                    iVar12 = iVar12 + -0x188;
                    func_0x077f4934(iVar12);
                } while (iVar12 != iVar9);
                iVar6 = *(arg1 + 0xdd8);
            }
            *(arg1 + 0xde0) = iVar9;
            /*_ZdlPv*/operator delete(void*)(iVar6);
        }
        puVar5 = *(arg1 + 0x1e8);
        puVar2 = *(arg1 + 0x1f0);
        *(arg1 + 0x6a0) = 0;
        *(arg1 + 0xde0) = 0;
        *(arg1 + 0xde8) = 0;
        *(arg1 + 0xdd8) = 0;
        *(arg1 + 0xdf0) = 0;
        if (puVar5 != puVar2) {
            do {
                puVar8 = puVar5 + 2;
                /*glDeleteSync*/glDeleteSync(*puVar5);
                puVar5 = puVar8;
            } while (puVar8 != puVar2);
            puVar5 = *(arg1 + 0x1e8);
        }
        *(arg1 + 0x1f0) = puVar5;
        if (*(arg1 + 0x1cc) != 0) {
            /*glBindBuffer*/glBindBuffer(0x8f37);
            /*glUnmapBuffer*/glUnmapBuffer(0x8f37);
            /*glDeleteBuffers*/glDeleteBuffers(1,arg1 + 0x1cc);
            *(arg1 + 0x1cc) = 0;
            *(arg1 + 0x1d0) = 0;
        }
        *(arg1 + 0x1e0) = 0;
        *(arg1 + 0x1dc) = 0;
        if (*(arg1 + 0xec8) != 0) {
            /*glDeleteBuffers*/glDeleteBuffers(1,arg1 + 0xec8);
            *(arg1 + 0xec8) = 0;
        }
        if (*(arg1 + 0xecc) != 0) {
            /*glDeleteBuffers*/glDeleteBuffers(1,arg1 + 0xecc);
            *(arg1 + 0xecc) = 0;
        }
        if (*(arg1 + 0x4704) != 0) {
            func_0x0784af90(1,arg1 + 0x4704);
            *(arg1 + 0x4704) = 0;
        }
        if (*(arg1 + 0x4708) != 0) {
            /*glDeleteRenderbuffers*/glDeleteRenderbuffers(1,arg1 + 0x4708);
            *(arg1 + 0x4708) = 0;
        }
        /*SDL_GL_DeleteContext*/SDL_GL_DeleteContext(*(arg1 + 0x45b0));
        *(arg1 + 0x45b0) = 0;
    }
    return;
}



void 