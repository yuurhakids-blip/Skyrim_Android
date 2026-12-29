uint32_t fcn.077ed3d0(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                     int64_t arg8)

{
    uint32_t uVar1;
    uint32_t uVar2;
    int64_t *piVar3;
    int64_t *piVar4;
    int iVar5;
    int *piVar6;
    uint *puVar7;
    int64_t *piVar8;
    int64_t *piVar9;
    
    iVar5 = arg2;
    uVar2 = iVar5 + 0xc0000000;
    if (uVar2 < 0xbfffffff) {
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar2) {
            return 0;
        }
        puVar7 = *(arg1 + 0x8e8) + uVar2 * 0x2c;
    }
    else {
        if (iVar5 == 0) {
            return 0;
        }
        if ((*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3 < (arg2 & 0xffffffffU)) {
            return 0;
        }
        puVar7 = *(arg1 + 0x8b8) + (iVar5 - 1) * 0x2c;
    }
    if ((((puVar7 == NULL) || (arg6 == 0)) || (*(puVar7 + 8) == '\0')) || (puVar7[6] <= arg4)) {
        return 0;
    }
    piVar3 = func_0x078028bc(arg1,arg2,puVar7,arg3 & 0xffffffff,arg4 & 0xffffffff,arg5,arg6,arg7 & 0xffffffff,
                             arg8);
    *(piVar3 + 0xc) = *puVar7;
    (**(*piVar3 + 0x10))();
    uVar1 = *(piVar3 + 1);
    uVar2 = uVar1 + 0xc0000000;
    if (uVar2 < 0xbfffffff) {
        piVar6 = *(arg1 + 0x8e8) + uVar2 * 0x2c;
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar2) {
            piVar6 = NULL;
        }
code_r0x077f4758:
        if (piVar6 == NULL || *(piVar3 + 0x3e) == '\0') {
            if (piVar6 == NULL) goto code_r0x077f47e0;
        }
        else if (piVar6[8] != '\0') {
            *(piVar3 + 0xc) = *piVar6;
        }
        if ((piVar6[8] != '\0') && (iVar5 = *piVar6, iVar5 == *(piVar3 + 0xc))) {
            if (*(arg1 + 0xc2c) != 0x14) {
                /*glActiveTexture*/glActiveTexture(0x84d4);
                *(arg1 + 0xc2c) = 0x14;
                iVar5 = *(piVar3 + 0xc);
            }
            func_0x0784afa0(piVar3[2],iVar5);
            uVar2 = func_0x078033fc(arg1,piVar3);
            piVar8 = piVar3[0xe];
            goto joined_r0x077f47e8;
        }
    }
    else if ((uVar1 != 0) && (uVar1 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3)) {
        piVar6 = *(arg1 + 0x8b8) + (uVar1 - 1) * 0x2c;
        goto code_r0x077f4758;
    }
code_r0x077f47e0:
    uVar2 = 0;
    piVar8 = piVar3[0xe];
joined_r0x077f47e8:
    if (piVar8 != NULL) {
        piVar4 = piVar8;
        if (piVar3[0xf] != piVar8) {
            piVar4 = piVar3[0xf];
            do {
                piVar9 = piVar4 + -7;
                if (*piVar9 != 0) {
                    piVar4[-6] = *piVar9;
                    /*_ZdlPv*/operator delete(void*)();
                }
                piVar4 = piVar9;
            } while (piVar9 != piVar8);
            piVar4 = piVar3[0xe];
        }
        piVar3[0xf] = piVar8;
        /*_ZdlPv*/operator delete(void*)(piVar4);
    }
    /*_ZdlPv*/operator delete(void*)(piVar3);
    return uVar2 & 1;
}



bool 