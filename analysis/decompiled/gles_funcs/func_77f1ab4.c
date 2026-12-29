void fcn.077f1ab4(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7)

{
    int *piVar1;
    int iVar2;
    uint8_t uVar3;
    uint32_t uVar4;
    int iVar5;
    int iVar6;
    uint uVar7;
    uint uVar8;
    int64_t iVar9;
    ulong uVar10;
    uint32_t uVar11;
    uint32_t uVar12;
    int iVar13;
    int iStack_64;
    int32_t var_4h;
    
    iVar6 = arg7;
    iVar13 = arg5;
    iVar5 = arg3;
    uVar4 = arg2;
    iVar9 = func_0x077ff544();
    uVar12 = *(arg1 + 0xe00);
    uVar11 = uVar12 + 0xc0000000;
    if (uVar11 < 0xbfffffff) {
        piVar1 = *(arg1 + 0xd38) + uVar11 * 0x40;
        if (*(arg1 + 0xd40) - *(arg1 + 0xd38) >> 6 <= uVar11) {
            piVar1 = NULL;
        }
    }
    else {
        if (uVar12 == 0) {
            return;
        }
        if (*(arg1 + 0xd10) - *(arg1 + 0xd08) >> 6 < uVar12) {
            return;
        }
        piVar1 = *(arg1 + 0xd08) + (uVar12 - 1) * 0x40;
    }
    if (iVar9 == 0) {
        return;
    }
    if (piVar1 == NULL) {
        return;
    }
    if (iVar13 == 0) {
        return;
    }
    if (*(piVar1 + 10) == '\0') {
        return;
    }
    iStack_64 = iVar5;
    if (*(arg1 + 0x660) == '\0') {
        uVar7 = func_0x077ffd50(arg1,iVar9,arg1 + 0xe08,arg3 & 0xffffffff,*(arg1 + 0x4298) != '\0');
        iStack_64 = 0;
    }
    else {
        uVar7 = func_0x07801830(arg1,iVar9,arg1 + 0xe08,&iStack_64);
    }
    func_0x077ffbc4(arg1,iVar9,uVar7);
    if (*(arg1 + 0x45a0) != *piVar1) {
        /*glBindBuffer*/glBindBuffer(0x8893);
        *(arg1 + 0x45a0) = *piVar1;
    }
    iVar9 = *0x79f6100;
    uVar3 = *(arg1 + 0xe04);
    iVar2 = piVar1[0xd];
    *(*0x79f6100 + 0x20) = iVar5;
    *(iVar9 + 0x24) = arg4;
    uVar11 = uVar3;
    *(iVar9 + 0x28) = iVar13;
    *(iVar9 + 0x2c) = arg6;
    uVar7 = 0x1403;
    if (uVar11 != 0) {
        uVar7 = 0x1405;
    }
    *(iVar9 + 0x30) = iVar6;
    *(iVar9 + 0x34) = uVar11;
    uVar12 = 1;
    if (uVar11 != 0) {
        uVar12 = 2;
    }
    *(iVar9 + 0x38) = piVar1[1];
    uVar11 = uVar4 & 0xff;
    iVar2 = (arg4 << uVar12) + iVar2;
    *(iVar9 + 0x3c) = piVar1[0xd];
    if (uVar11 < 3) {
        if (uVar11 == 1) goto code_r0x077f1c78;
        if (uVar11 == 2) {
            iVar13 = iVar13 << 1;
            goto code_r0x077f1c78;
        }
    }
    else {
        if (uVar11 == 3) {
            iVar13 = iVar13 + 1;
            goto code_r0x077f1c78;
        }
        if (uVar11 == 4) {
            iVar13 = iVar13 * 3;
            goto code_r0x077f1c78;
        }
    }
    iVar13 = iVar13 + 2;
code_r0x077f1c78:
    func_0x07800398(arg1,iVar13);
    if (*(arg1 + 0x4298) == '\0') {
        if ((iVar6 == 0) || (*(arg1 + 0x662) == '\0')) {
            if (iStack_64 == 0) {
                uVar10 = func_0x078004e0(arg2 & 0xffffffff);
                /*glDrawElements*/glDrawElements(uVar10,iVar13,uVar7,iVar2);
            }
            else {
                if ((uVar4 - 1 & 0xff) < 6) {
                    uVar8 = *((uVar4 - 1 & 0xff) * 4 + 0x4a7cf0);
                }
                else {
                    uVar8 = 4;
                }
                /*glDrawElementsBaseVertex*/glDrawElementsBaseVertex(uVar8,iVar13,uVar7,iVar2);
            }
        }
        else {
            iVar5 = arg6 + iVar6 + -1;
            if (iStack_64 == 0) {
                uVar10 = func_0x078004e0(arg2 & 0xffffffff);
                /*glDrawRangeElements*/glDrawRangeElements(uVar10,arg6 & 0xffffffff,iVar5,iVar13,uVar7,iVar2);
            }
            else {
                if ((uVar4 - 1 & 0xff) < 6) {
                    uVar8 = *((uVar4 - 1 & 0xff) * 4 + 0x4a7cf0);
                }
                else {
                    uVar8 = 4;
                }
                /*glDrawRangeElementsBaseVertex*/glDrawRangeElementsBaseVertex(uVar8,arg6 & 0xffffffff,iVar5,iVar13,uVar7,iVar2);
            }
        }
    }
    else {
        uVar4 = uVar4 - 1;
        if (iStack_64 == 0) {
            if ((uVar4 & 0xff) < 6) {
                uVar8 = *((uVar4 & 0xff) * 4 + 0x4a7cf0);
            }
            else {
                uVar8 = 4;
            }
            /*glDrawElementsInstanced*/glDrawElementsInstanced(uVar8,iVar13,uVar7,iVar2,*(arg1 + 0x4284));
        }
        else {
            if ((uVar4 & 0xff) < 6) {
                uVar8 = *((uVar4 & 0xff) * 4 + 0x4a7cf0);
            }
            else {
                uVar8 = 4;
            }
            /*glDrawElementsInstancedBaseVertex*/glDrawElementsInstancedBaseVertex(uVar8,iVar13,uVar7,iVar2,*(arg1 + 0x4284));
        }
    }
    return;
}

| ?== x86 `e asm.arch`  strcmp two strings

void 