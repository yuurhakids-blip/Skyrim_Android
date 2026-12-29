void fcn.077e741c(int64_t arg1)

{
    uchar *puVar1;
    uchar *puVar2;
    int64_t *piVar3;
    ulong *puVar4;
    int64_t iVar5;
    int64_t unaff_x19;
    ulong *unaff_x20;
    int64_t *piVar6;
    ulong *puVar7;
    int64_t *piVar8;
    ulong *puVar9;
    int64_t *piVar10;
    uchar *unaff_x29;
    ulong unaff_x30;
    
    func_0x077e9554();
    piVar8 = *(arg1 + 0xdd8);
    if (piVar8 == NULL) {
        if (*(arg1 + 0xdc0) != 0) {
            *(arg1 + 0xdc8) = *(arg1 + 0xdc0);
            /*_ZdlPv*/operator delete(void*)();
        }
        piVar8 = *(arg1 + 0xda8);
        if (piVar8 == NULL) {
            piVar8 = *(arg1 + 0xd88);
            if (piVar8 == NULL) {
                if (*(arg1 + 0xd70) != 0) {
                    *(arg1 + 0xd78) = *(arg1 + 0xd70);
                    /*_ZdlPv*/operator delete(void*)();
                }
                puVar7 = *(arg1 + 0xd58);
                if (puVar7 != NULL) {
                    puVar4 = puVar7;
                    if (*(arg1 + 0xd60) != puVar7) {
                        puVar4 = *(arg1 + 0xd60);
                        do {
                            puVar9 = puVar4 + -4;
                            piVar3 = *puVar9;
                            if (piVar3 != NULL) {
                                puVar4[-3] = piVar3;
                                goto code_r0x0784ac60;
                            }
                            puVar4 = puVar9;
                        } while (puVar9 != puVar7);
                        puVar4 = *(arg1 + 0xd58);
                    }
                    *(arg1 + 0xd60) = puVar7;
                    /*_ZdlPv*/operator delete(void*)(puVar4);
                }
                piVar8 = *(arg1 + 0xd38);
                if (piVar8 == NULL) {
                    if (*(arg1 + 0xd20) != 0) {
                        *(arg1 + 0xd28) = *(arg1 + 0xd20);
                        /*_ZdlPv*/operator delete(void*)();
                    }
                    piVar8 = *(arg1 + 0xd08);
                    if (piVar8 == NULL) {
                        piVar8 = *(arg1 + 0xc40);
                        while (piVar8 != NULL) {
                            piVar8 = *piVar8;
                            /*_ZdlPv*/operator delete(void*)();
                        }
                        piVar3 = *(arg1 + 0xc30);
                        *(arg1 + 0xc30) = 0;
                        if (piVar3 == NULL) {
                            if (*(arg1 + 0x8e8) != 0) {
                                *(arg1 + 0x8f0) = *(arg1 + 0x8e8);
                                /*_ZdlPv*/operator delete(void*)();
                            }
                            piVar3 = *(arg1 + 0x8d0);
                            if (piVar3 == NULL) {
                                if (*(arg1 + 0x8b8) != 0) {
                                    *(arg1 + 0x8c0) = *(arg1 + 0x8b8);
                                    /*_ZdlPv*/operator delete(void*)();
                                }
                                piVar3 = *(arg1 + 0x818);
                                if (piVar3 == NULL) {
                                    iVar5 = *(arg1 + 0x808);
                                    *(arg1 + 0x808) = 0;
                                    if (iVar5 != 0) {
                                        /*_ZdlPv*/operator delete(void*)();
                                    }
                                    piVar3 = *(arg1 + 0x708);
                                    if (piVar3 == NULL) {
                                        if (*(arg1 + 0x6e8) != 0) {
                                            *(arg1 + 0x6f0) = *(arg1 + 0x6e8);
                                            /*_ZdlPv*/operator delete(void*)();
                                        }
                                        piVar3 = *(arg1 + 0x6d0);
                                        if (piVar3 == NULL) {
                                            piVar8 = *(arg1 + 0x6b8);
                                            while (piVar8 != NULL) {
                                                piVar8 = *piVar8;
                                                /*_ZdlPv*/operator delete(void*)();
                                            }
                                            piVar3 = *(arg1 + 0x6a8);
                                            *(arg1 + 0x6a8) = 0;
                                            if (piVar3 == NULL) {
                                                if (*(arg1 + 0x300) != 0) {
                                                    *(arg1 + 0x308) = *(arg1 + 0x300);
                                                    /*_ZdlPv*/operator delete(void*)();
                                                }
                                                piVar8 = *(arg1 + 0x2b8);
                                                while (piVar8 != NULL) {
                                                    piVar6 = piVar8[0xe];
                                                    iVar5 = *piVar8;
                                                    if (piVar6 != NULL) {
                                                        piVar3 = piVar6;
                                                        if (piVar8[0xf] != piVar6) {
                                                            piVar3 = piVar8[0xf];
                                                            do {
                                                                piVar10 = piVar3 + -3;
                                                                if (*piVar10 != 0) {
                                                                    piVar3[-2] = *piVar10;
                                                                    /*_ZdlPv*/operator delete(void*)();
                                                                }
                                                                piVar3 = piVar10;
                                                            } while (piVar10 != piVar6);
                                                            piVar3 = piVar8[0xe];
                                                        }
                                                        piVar8[0xf] = piVar6;
                                                        goto code_r0x0784ac60;
                                                    }
                                                    if (piVar8[0xb] != 0) {
                                                        piVar8[0xc] = piVar8[0xb];
                                                        /*_ZdlPv*/operator delete(void*)();
                                                    }
                                                    piVar3 = piVar8[8];
                                                    if (piVar3 != NULL) {
                                                        piVar8[9] = piVar3;
                                                        goto code_r0x0784ac60;
                                                    }
                                                    /*_ZdlPv*/operator delete(void*)(piVar8);
                                                    piVar8 = iVar5;
                                                }
                                                piVar3 = *(arg1 + 0x2a8);
                                                *(arg1 + 0x2a8) = 0;
                                                if (piVar3 == NULL) {
                                                    piVar3 = *(arg1 + 0x280);
                                                    if (piVar3 == NULL) {
                                                        iVar5 = *(arg1 + 0x270);
                                                        *(arg1 + 0x270) = 0;
                                                        if (iVar5 != 0) {
                                                            /*_ZdlPv*/operator delete(void*)();
                                                        }
                                                        piVar3 = *(arg1 + 0x1e8);
                                                        if (piVar3 == NULL) {
                                                            puVar1 = *0x8;
                                                            puVar7 = *(arg1 + 0x138);
                                                            while (puVar4 = puVar7, puVar4 != NULL) {
                                                                puVar2 = puVar1 + -0x20;
                                                                *(puVar1 + -0x20) = unaff_x29;
                                                                *(puVar1 + -0x18) = unaff_x30;
                                                                *(puVar1 + -0x10) = unaff_x20;
                                                                *(puVar1 + -8) = unaff_x19;
                                                                func_0x07792bc8(arg1 + 0x130,*puVar4);
                                                                unaff_x30 = 0x7792bf8;
                                                                puVar1 = puVar1 + -0x20;
                                                                unaff_x19 = arg1 + 0x130;
                                                                unaff_x20 = puVar4;
                                                                unaff_x29 = puVar2;
                                                                puVar7 = puVar4[1];
                                                            }
                                                            return;
                                                        }
                                                        *(arg1 + 0x1f0) = piVar3;
                                                    }
                                                    else if ((*(piVar3 + 6) & 1) != 0) {
                                                        /*_ZdlPv*/operator delete(void*)(piVar3[8]);
                                                    }
                                                }
                                            }
                                        }
                                        else {
                                            *(arg1 + 0x6d8) = piVar3;
                                        }
                                    }
                                    else {
                                        *(arg1 + 0x710) = piVar3;
                                    }
                                }
                                else {
                                    func_0x077f4a04(piVar3 + 2);
                                }
                            }
                            else {
                                *(arg1 + 0x8d8) = piVar3;
                            }
                        }
                    }
                    else {
                        piVar6 = *(arg1 + 0xd10);
                        piVar3 = piVar8;
                        if (piVar6 != piVar8) {
                            do {
                                piVar3 = piVar6[-6];
                                if (piVar3 != NULL) {
                                    piVar6[-5] = piVar3;
                                    goto code_r0x0784ac60;
                                }
                                piVar6 = piVar6 + -8;
                            } while (piVar6 != piVar8);
                            piVar3 = *(arg1 + 0xd08);
                        }
                        *(arg1 + 0xd10) = piVar8;
                    }
                }
                else {
                    piVar6 = *(arg1 + 0xd40);
                    piVar3 = piVar8;
                    if (piVar6 != piVar8) {
                        do {
                            if (piVar6[-6] != 0) {
                                piVar6[-5] = piVar6[-6];
                                /*_ZdlPv*/operator delete(void*)();
                            }
                            piVar6 = piVar6 + -8;
                        } while (piVar6 != piVar8);
                        piVar3 = *(arg1 + 0xd38);
                    }
                    *(arg1 + 0xd40) = piVar8;
                }
            }
            else {
                piVar3 = piVar8;
                if (*(arg1 + 0xd90) != piVar8) {
                    piVar3 = *(arg1 + 0xd90);
                    do {
                        piVar6 = piVar3 + -4;
                        if (*piVar6 != 0) {
                            piVar3[-3] = *piVar6;
                            /*_ZdlPv*/operator delete(void*)();
                        }
                        piVar3 = piVar6;
                    } while (piVar6 != piVar8);
                    piVar3 = *(arg1 + 0xd88);
                }
                *(arg1 + 0xd90) = piVar8;
            }
        }
        else {
            piVar6 = *(arg1 + 0xdb0);
            piVar3 = piVar8;
            if (piVar6 != piVar8) {
                do {
                    piVar6 = piVar6 + -0x31;
                    func_0x077f4934(piVar6);
                } while (piVar6 != piVar8);
                piVar3 = *(arg1 + 0xda8);
            }
            *(arg1 + 0xdb0) = piVar8;
        }
    }
    else {
        piVar6 = *(arg1 + 0xde0);
        piVar3 = piVar8;
        if (piVar6 != piVar8) {
            do {
                piVar6 = piVar6 + -0x31;
                func_0x077f4934(piVar6);
            } while (piVar6 != piVar8);
            piVar3 = *(arg1 + 0xdd8);
        }
        *(arg1 + 0xde0) = piVar8;
    }
code_r0x0784ac60:
            (**0x79f6f50)(piVar3);
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings

void 