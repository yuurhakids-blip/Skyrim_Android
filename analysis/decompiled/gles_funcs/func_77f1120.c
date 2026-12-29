bool fcn.077f1120(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4)

{
    bool bVar1;
    uint32_t uVar2;
    int iVar3;
    uint64_t uVar4;
    int64_t iVar5;
    uint64_t uVar6;
    uint *puVar7;
    uint uStack_3c;
    uint32_t uStack_38;
    uint32_t uStack_34;
    int32_t var_4h;
    
    iVar3 = arg2;
    uVar2 = iVar3 + 0xc0000000;
    if (uVar2 < 0xbfffffff) {
        if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar2) {
            return false;
        }
        puVar7 = *(arg1 + 0xdd8) + uVar2 * 0x188;
    }
    else {
        if (iVar3 == 0) {
            return false;
        }
        if ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < (arg2 & 0xffffffffU)) {
            return false;
        }
        puVar7 = *(arg1 + 0xda8) + (iVar3 - 1) * 0x188;
    }
    if (((puVar7 != NULL) && (*(puVar7 + 1) != '\0')) && (*(puVar7 + 0x5c) == '\0')) {
        uStack_34 = 0;
        /*glGetProgramiv*/glGetProgramiv(*puVar7,0x8741,&uStack_34);
        uVar4 = uStack_34;
        if (0 < uStack_34) {
            iVar5 = *arg3;
            uVar6 = *(arg3 + 8) - iVar5;
            if (uVar4 < uVar6 || uVar4 - uVar6 == 0) {
                if (uVar4 < uVar6) {
                    *(arg3 + 8) = iVar5 + uVar4;
                }
            }
            else {
                func_0x077d3704(arg3,uVar4 - uVar6);
                uVar4 = uStack_34;
                iVar5 = *arg3;
            }
            uStack_3c = 0;
            uStack_38 = 0;
            /*glGetProgramBinary*/glGetProgramBinary(*puVar7,uVar4,&uStack_38,&uStack_3c,iVar5);
            uVar4 = uStack_38;
            bVar1 = 0 < uStack_38;
            if (uStack_38 < 1) {
                return bVar1;
            }
            uVar6 = *(arg3 + 8) - *arg3;
            if (uVar4 < uVar6 || uVar4 - uVar6 == 0) {
                if (uVar4 < uVar6) {
                    *(arg3 + 8) = *arg3 + uVar4;
                }
            }
            else {
                func_0x077d3704(arg3,uVar4 - uVar6);
            }
            *arg4 = uStack_3c;
            return bVar1;
        }
    }
    return false;
}

| ?== x86 `e asm.arch`  strcmp two strings

uint64_t 