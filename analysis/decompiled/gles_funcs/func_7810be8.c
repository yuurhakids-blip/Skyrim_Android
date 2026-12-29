void fcn.07810be8(int64_t arg1,int64_t arg2,int64_t arg3,int64_t arg4,int64_t arg5,int64_t arg6,int64_t arg7,
                 int64_t arg8,int32_t arg_60h)

{
    int *piVar1;
    ulong *puVar2;
    uint32_t uVar3;
    char cVar4;
    char cVar5;
    int iVar6;
    int iVar7;
    int iVar8;
    int64_t iVar9;
    ulong uVar10;
    int64_t *piVar11;
    uint64_t uVar12;
    int64_t iVar13;
    uint64_t uVar14;
    int64_t iVar15;
    uint64_t uVar16;
    int64_t iVar17;
    uint32_t in_stack_00000000;
    int iStack_a8;
    int64_t iStack_90;
    int64_t iStack_88;
    int64_t iStack_80;
    uint uStack_74;
    unkbyte3 Stack_70;
    ushort uStack_6c;
    uchar uStack_6a;
    int *piStack_68;
    int32_t var_11h;
    int8_t var_ah;
    int64_t var_bp_8h;
    
    uVar3 = arg2 & 0xff;
    iVar8 = arg5;
    if (uVar3 < 3) {
        uVar12 = arg5 & 0xffffffff;
        if (uVar3 != 1) {
            if (uVar3 == 2) {
                uVar12 = iVar8 << 1;
            }
            else {
code_r0x07810c5c:
                uVar12 = iVar8 + 2;
            }
        }
    }
    else if (uVar3 == 3) {
        uVar12 = iVar8 + 1;
    }
    else {
        if (uVar3 != 4) goto code_r0x07810c5c;
        uVar12 = iVar8 * 3;
    }
    iVar13 = 1;
    if ((arg7 & 1U) != 0) {
        iVar13 = 2;
    }
    iStack_90 = 0;
    iStack_88 = 0;
    iStack_80 = 0;
    uVar16 = (uVar12 << iVar13) + 0xf & 0xffffffff0;
    iVar15 = uVar16 + in_stack_00000000 * (arg4 & 0xffffffffU);
    if (iVar15 == 0) {
        iVar9 = 0;
    }
    else {
        if (iVar15 < 0) {
            uVar10 = func_0x07792048(&iStack_90);
            while( true ) {
                if (iStack_a8 != 0) {
                    /*_ZNSt6__ndk15mutex6unlockEv*/std::__ndk1::mutex::unlock()(arg1 + 0x90);
                }
                if (iStack_90 != 0) break;
                uVar10 = func_0x078451e4(uVar10);
            }
            goto code_r0x0784ac60;
        }
        iVar9 = /*_Znwm*/operator new(unsigned long)(iVar15);
        iStack_90 = iVar9;
        iStack_80 = iVar9 + iVar15;
        func_0x078497a0(iVar9,0,iVar15);
        iStack_88 = iVar9 + iVar15;
    }
    iVar15 = iStack_88;
    cVar4 = *(arg1 + 0x8c);
    if (cVar4 != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        func_0x07816bfc(arg1);
    }
    