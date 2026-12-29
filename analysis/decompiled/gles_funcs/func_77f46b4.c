uint32_t fcn.077f46b4(int64_t arg1,int64_t arg2)

{
    uint32_t uVar1;
    uint32_t uVar2;
    int64_t *piVar3;
    int iVar4;
    int *piVar5;
    int64_t *piVar6;
    int64_t *piVar7;
    
    uVar1 = *(arg2 + 8);
    uVar2 = uVar1 + 0xc0000000;
    if (uVar2 < 0xbfffffff) {
        piVar5 = *(arg1 + 0x8e8) + uVar2 * 0x2c;
        if ((*(arg1 + 0x8f0) - *(arg1 + 0x8e8) >> 2) * 0x2e8ba2e8ba2e8ba3 <= uVar2) {
            piVar5 = NULL;
        }
code_r0x077f4758:
        if (piVar5 == NULL || *(arg2 + 0x3e) == '\0') {
            if (piVar5 == NULL) goto code_r0x077f47e0;
        }
        else if (piVar5[8] != '\0') {
            *(arg2 + 0xc) = *piVar5;
        }
        if ((piVar5[8] != '\0') && (iVar4 = *piVar5, iVar4 == *(arg2 + 0xc))) {
            if (*(arg1 + 0xc2c) != 0x14) {
                /*glActiveTexture*/glActiveTexture(0x84d4);
                *(arg1 + 0xc2c) = 0x14;
                iVar4 = *(arg2 + 0xc);
            }
            func_0x0784afa0(*(arg2 + 0x10),iVar4);
            uVar2 = func_0x078033fc(arg1,arg2);
            piVar6 = *(arg2 + 0x70);
            goto joined_r0x077f47e8;
        }
    }
    else if ((uVar1 != 0) && (uVar1 <= (*(arg1 + 0x8c0) - *(arg1 + 0x8b8) >> 2) * 0x2e8ba2e8ba2e8ba3)) {
        piVar5 = *(arg1 + 0x8b8) + (uVar1 - 1) * 0x2c;
        goto code_r0x077f4758;
    }
code_r0x077f47e0:
    uVar2 = 0;
    piVar6 = *(arg2 + 0x70);
joined_r0x077f47e8:
    if (piVar6 != NULL) {
        piVar3 = piVar6;
        if (*(arg2 + 0x78) != piVar6) {
            piVar3 = *(arg2 + 0x78);
            do {
                piVar7 = piVar3 + -7;
                if (*piVar7 != 0) {
                    piVar3[-6] = *piVar7;
                    /*_ZdlPv*/operator delete(void*)();
                }
                piVar3 = piVar7;
            } while (piVar7 != piVar6);
            piVar3 = *(arg2 + 0x70);
        }
        *(arg2 + 0x78) = piVar6;
        /*_ZdlPv*/operator delete(void*)(piVar3);
    }
    /*_ZdlPv*/operator delete(void*)(arg2);
    return uVar2 & 1;
}

