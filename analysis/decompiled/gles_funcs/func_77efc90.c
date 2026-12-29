void fcn.077efc90(int64_t arg1,int64_t arg2)

{
    ulong *puVar1;
    uint64_t uVar2;
    uint32_t uVar3;
    int64_t iVar4;
    int iVar5;
    uint64_t uVar6;
    int *piVar7;
    uint64_t uVar8;
    int *piVar9;
    int *piVar10;
    int64_t iVar11;
    int *piVar12;
    uchar auVar13 [12];
    
    iVar5 = arg2;
    uVar3 = iVar5 + 0xc0000000;
    if (uVar3 < 0xbfffffff) {
        if (*(arg1 + 0xd90) - *(arg1 + 0xd88) >> 5 <= uVar3) goto code_r0x077efe10;
        iVar11 = *(arg1 + 0xd88) + uVar3 * 0x20;
    }
    else {
        if ((iVar5 == 0) || (*(arg1 + 0xd60) - *(arg1 + 0xd58) >> 5 < (arg2 & 0xffffffffU))) goto code_r0x077efe10;
        iVar11 = *(arg1 + 0xd58) + (iVar5 - 1) * 0x20;
    }
    if ((((iVar11 != 0) && (iVar5 != 0)) && (*(arg1 + 0xda0) == '\0')) &&
       ((arg2 & 0xffffffffU) <= *(arg1 + 0xd60) - *(arg1 + 0xd58) >> 5)) {
        piVar9 = *(arg1 + 0xd78);
        if (piVar9 < *(arg1 + 0xd80)) {
            piVar12 = piVar9 + 1;
            *piVar9 = iVar5 + -1;
        }
        else {
            puVar1 = arg1 + 0xd70;
            piVar10 = *puVar1;
            iVar11 = piVar9 - piVar10 >> 2;
            uVar2 = iVar11 + 1;
            if (uVar2 >> 0x3e != 0) {
                func_0x07792048(puVar1);
code_r0x077efe40:
                auVar13 = func_0x07791748();
                *(auVar13._0_8_ + 0xdf8) = auVar13._8_4_;
                return;
            }
            uVar6 = *(arg1 + 0xd80) - piVar10;
            uVar8 = uVar6 >> 1;
            if (uVar8 <= uVar2) {
                uVar8 = uVar2;
            }
            if (0x7ffffffffffffffb < uVar6) {
                uVar8 = 0x3fffffffffffffff;
            }
            if (uVar8 == 0) {
                iVar4 = 0;
            }
            else {
                if (uVar8 >> 0x3e != 0) goto code_r0x077efe40;
                iVar4 = /*_Znwm*/operator new(unsigned long)(uVar8 << 2);
            }
            piVar7 = iVar4 + iVar11 * 4;
            piVar12 = piVar7 + 1;
            *piVar7 = iVar5 + -1;
            if (piVar9 != piVar10) {
                do {
                    piVar9 = piVar9 + -1;
                    piVar7 = piVar7 + -1;
                    *piVar7 = *piVar9;
                } while (piVar9 != piVar10);
                piVar9 = *puVar1;
            }
            *(arg1 + 0xd70) = piVar7;
            *(arg1 + 0xd78) = piVar12;
            *(arg1 + 0xd80) = iVar4 + uVar8 * 4;
            if (piVar9 != NULL) {
                /*_ZdlPv*/operator delete(void*)(piVar9);
            }
        }
        *(arg1 + 0xd78) = piVar12;
    }
code_r0x077efe10:
    if (*(arg1 + 0xdf8) == iVar5) {
        *(arg1 + 0xdf8) = 0;
    }
    return;
}


void 