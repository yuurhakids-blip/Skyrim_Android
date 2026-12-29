void fcn.077f1438(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    int64_t iVar1;
    uint32_t uVar2;
    bool bVar3;
    int iVar4;
    uint64_t uVar5;
    int64_t iVar6;
    ulong uVar7;
    uint32_t uVar8;
    uint64_t uVar9;
    uint32_t in_w4;
    uint32_t uVar10;
    int64_t *piVar11;
    int64_t iVar12;
    uint64_t uVar13;
    uint64_t uVar14;
    uint64_t uVar15;
    uint *puVar16;
    uchar auVar17 [16];
    uint64_t uStack_78;
    uint64_t uStack_70;
    uint64_t uStack_68;
    uchar uStack_59;
    uint64_t *puStack_58;
    int64_t var_bp_8h;
    
    uVar10 = *(arg1 + 0xdfc);
    uVar8 = uVar10 + 0xc0000000;
    if (uVar8 < 0xbfffffff) {
        if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar8) {
            return;
        }
        puVar16 = *(arg1 + 0xdd8) + uVar8 * 0x188;
    }
    else {
        if (uVar10 == 0) {
            return;
        }
        if ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < uVar10) {
            return;
        }
        puVar16 = *(arg1 + 0xda8) + (uVar10 - 1) * 0x188;
    }
    if (puVar16 == NULL) {
        return;
    }
    if (*(puVar16 + 0x5c) != '\0') {
        return;
    }
    uVar15 = arg4 & 0xffffffff;
    iVar6 = arg3;
    uVar5 = func_0x07849790(arg2);
    uVar8 = iVar6;
    if (0xffffffffffffffef < uVar5) {
code_r0x077f1670:
        uVar7 = func_0x077dde90(&uStack_78);
        if ((uStack_78 & 1) != 0) {
            /*_ZdlPv*/operator delete(void*)(uStack_68);
        }
        auVar17 = func_0x078451e4(uVar7);
        iVar6 = auVar17._0_8_;
        uVar10 = 0xe0;
        if ((auVar17._8_8_ & 0xff) == 0) {
            uVar10 = 0x100;
        }
        if (uVar10 < uVar8 || uVar10 - uVar8 == 0) {
            return;
        }
        if (in_w4 == 0) {
            return;
        }
        uVar5 = (auVar17._8_8_ & 0xff) != 0;
        uVar2 = uVar10 - uVar8;
        if (in_w4 + uVar8 <= uVar10) {
            uVar2 = in_w4;
        }
        iVar1 = iVar6 + uVar5 * 0x1000 + (uVar8 << 2) * 4;
        iVar4 = func_0x07849a50(iVar1 + 0xedc,arg4,uVar2 << 4);
        if (iVar4 == 0) {
            *(iVar6 + 0x230) = *(iVar6 + 0x230) + 1;
            return;
        }
        func_0x07849610(iVar1 + 0xedc,arg4,uVar2 << 4);
        iVar1 = iVar6 + uVar5 * 4;
        *(iVar1 + 17000) = *(iVar1 + 17000) + 1;
        if (uVar8 << 4 < *(iVar1 + 0x67c)) {
            *(iVar1 + 0x67c) = uVar8 << 4;
        }
        uVar2 = uVar2 + uVar8;
        iVar1 = *(iVar6 + 12000) + 1;
        *(iVar6 + 12000) = iVar1;
        if (uVar8 < uVar2) {
            uVar15 = uVar8;
            uVar14 = uVar2 - uVar15;
            if (3 < uVar14) {
                iVar12 = uVar15 * 8;
                uVar13 = uVar14 & 0xfffffffffffffffc;
                uVar15 = uVar13 + uVar15;
                piVar11 = uVar5 * 0x800 + iVar12 + iVar6 + 0x2ef8;
                uVar9 = uVar13;
                do {
                    piVar11[-1] = iVar1;
                    piVar11[-2] = iVar1;
                    piVar11[1] = iVar1;
                    *piVar11 = iVar1;
                    uVar9 = uVar9 - 4;
                    piVar11 = piVar11 + 4;
                } while (uVar9 != 0);
                if (uVar14 == uVar13) goto code_r0x077f17d0;
            }
            iVar12 = uVar2 - uVar15;
            piVar11 = uVar5 * 0x800 + uVar15 * 8 + iVar6 + 0x2ee8;
            do {
                iVar12 = iVar12 + -1;
                *piVar11 = iVar1;
                piVar11 = piVar11 + 1;
            } while (iVar12 != 0);
        }
code_r0x077f17d0:
        uVar15 = uVar8 >> 4;
        uVar2 = uVar2 - 1;
        if (uVar8 >> 4 <= uVar2 >> 4) {
            uVar14 = ((uVar2 >> 4) + 1) - uVar15;
            if (3 < uVar14) {
                iVar12 = uVar15 * 8;
                uVar13 = uVar14 & 0xfffffffffffffffc;
                uVar15 = uVar13 + uVar15;
                piVar11 = uVar5 * 0x80 + iVar12 + iVar6 + 0x3ef8;
                uVar9 = uVar13;
                do {
                    piVar11[-1] = iVar1;
                    piVar11[-2] = iVar1;
                    piVar11[1] = iVar1;
                    *piVar11 = iVar1;
                    uVar9 = uVar9 - 4;
                    piVar11 = piVar11 + 4;
                } while (uVar9 != 0);
                if (uVar14 == uVar13) {
                    return;
                }
            }
            iVar12 = (uVar2 >> 4 ^ 0xffffffffffffffff) + uVar15;
            piVar11 = uVar5 * 0x80 + uVar15 * 8 + iVar6 + 0x3ee8;
            do {
                bVar3 = iVar12 != -1;
                iVar12 = iVar12 + 1;
                *piVar11 = iVar1;
                piVar11 = piVar11 + 1;
            } while (bVar3);
        }
        return;
    }
    if (uVar5 < 0x17) {
        uVar14 = &uStack_78 | 1;
        uStack_78 = CONCAT71(uStack_78._1_7_,uVar5 << 1);
        if (uVar5 != 0) goto code_r0x077f1550;
    }
    else {
        uVar14 = /*_Znwm*/operator new(unsigned long)((uVar5 | 0xf) + 1);
        uStack_78 = (uVar5 | 0xf) + 2;
        uStack_70 = uVar5;
        uStack_68 = uVar14;
code_r0x077f1550:
        uVar9 = uVar5;
        func_0x07849610(uVar14,arg2);
        uVar8 = uVar9;
    }
    *(uVar14 + uVar5) = 0;
    iVar6 = func_0x077ff01c(puVar16 + 0x36,&uStack_78);
    if ((uStack_78 & 1) != 0) {
        /*_ZdlPv*/operator delete(void*)(uStack_68);
    }
    if (iVar6 != 0) {
        iVar4 = *(iVar6 + 0x28);
        goto code_r0x077f1640;
    }
    iVar4 = /*glGetUniformLocation*/glGetUniformLocation(*puVar16,arg2);
    uVar5 = func_0x07849790(arg2);
    if (0xffffffffffffffef < uVar5) goto code_r0x077f1670;
    if (uVar5 < 0x17) {
        uVar14 = &uStack_78 | 1;
        uStack_78 = CONCAT71(uStack_78._1_7_,uVar5 << 1);
        if (uVar5 != 0) goto code_r0x077f15f4;
    }
    else {
        uVar14 = /*_Znwm*/operator new(unsigned long)((uVar5 | 0xf) + 1);
        uStack_78 = (uVar5 | 0xf) + 2;
        uStack_70 = uVar5;
        uStack_68 = uVar14;
code_r0x077f15f4:
        func_0x07849610(uVar14,arg2,uVar5);
    }
    puStack_58 = &uStack_78;
    *(uVar14 + uVar5) = 0;
    iVar6 = func_0x077ff1b0(puVar16 + 0x36,&uStack_78,*0x79f5fd8,&puStack_58,&uStack_59);
    *(iVar6 + 0x28) = iVar4;
    if ((uStack_78 & 1) != 0) {
        /*_ZdlPv*/operator delete(void*)(uStack_68);
    }
code_r0x077f1640:
    if (-1 < iVar4) {
        /*glUniform4fv*/glUniform4fv(iVar4,uVar15,arg3);
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings


void 