void fcn.078091cc(int64_t arg1,int64_t arg2,int64_t arg3)

{
    ulong *puVar1;
    int *piVar2;
    uint uVar3;
    uint uVar4;
    uint uVar5;
    uint uVar6;
    uint uVar7;
    uint uVar8;
    uint uVar9;
    uint uVar10;
    char cVar11;
    int64_t iVar12;
    ulong uVar13;
    int iVar14;
    uint uVar15;
    int iVar16;
    int64_t iVar17;
    int64_t *piVar18;
    int64_t iVar19;
    ulong uVar20;
    uint64_t uVar21;
    ulong uStack_b0;
    ulong uStack_a8;
    ulong uStack_a0;
    ulong uStack_98;
    ulong uStack_80;
    uint uStack_78;
    uint32_t uStack_74;
    ushort uStack_68;
    uchar uStack_66;
    ushort uStack_64;
    uchar uStack_62;
    int64_t var_bp_30h;
    int64_t var_bp_20h;
    int64_t var_18h;
    int8_t var_6h;
    int8_t var_2h;
    
    iVar17 = (**0x79f63b8)(0x79f63b8);
    iVar19 = tpidr_el0;
    *(iVar19 + iVar17) = 1;
    if (*(arg1 + 0x8c) != '\0') {
        /*_ZNSt6__ndk15mutex4lockEv*/std::__ndk1::mutex::lock()(arg1 + 0x90);
        if ((*(arg1 + 0x1a4) != '\0') && (*(arg1 + 0x1a5) == '\0')) {
            func_0x07814648(arg1);
        }
        func_0x07812da4(arg1 + 0xb8);
        uStack_80._4_4_ = 0;
        uStack_78 = 0;
        uStack_80._0_4_ = 0xffffffff;
        uStack_74 = uStack_74 & 0xffffff00;
        func_0x07814aa0(arg1 + 0xb8,&uStack_80,0,0,0,0);
        piVar18 = *(arg1 + 0x1e0);
joined_r0x07809278:
        if (piVar18 != NULL) {
            do {
                iVar17 = piVar18[3];
                iVar19 = piVar18[4];
                if (iVar19 != iVar17) {
                    uVar21 = 0;
                    do {
                        if (*(iVar17 + uVar21 * 0x48 + 0x44) + 1U < *(arg1 + 0x1f8)) {
                            func_0x07813660(arg1 + 0xb8,iVar17 + uVar21 * 0x48,0,0,0);
                            *(arg1 + 0x164) = *(arg1 + 0x164) + 1;
                            iVar17 = piVar18[3];
                            iVar19 = iVar17 + uVar21 * 0x48;
                            iVar12 = piVar18[4] - (iVar19 + 0x48);
                            if (iVar12 != 0) {
                                func_0x078495d0(iVar19,iVar19 + 0x48,iVar12);
                                iVar17 = piVar18[3];
                            }
                            iVar19 = iVar19 + iVar12;
                            piVar18[4] = iVar19;
                        }
                        else {
                            uVar21 = uVar21 + 1;
                        }
                    } while (uVar21 < (iVar19 - iVar17 >> 3) * -0x71c71c71c71c71c7);
                    if (iVar17 != iVar19) goto code_r0x0780934c;
                }
                piVar18 = func_0x07814d04(arg1 + 0x1d0,piVar18);
                if (piVar18 == NULL) break;
            } while( true );
        }
        iVar16 = *(arg1 + 0x218) + 1;
        *(arg1 + 0x1f8) = *(arg1 + 0x1f8) + 1;
        *(arg1 + 0x218) = iVar16;
        if ((iVar16 * -0x69d0369d >> 3 | iVar16 * 0x60000000) < 0x6d3a07) {
            uVar3 = *(arg1 + 0x14c);
            uVar4 = *(arg1 + 0x148);
            uVar5 = *(arg1 + 0x160);
            uVar6 = *(arg1 + 0x164);
            uVar7 = *(arg1 + 0x158);
            uVar8 = *(arg1 + 0x150);
            uVar20 = **0x79f5e08;
            uVar9 = *(arg1 + 0x15c);
            uVar10 = *(arg1 + 0x154);
            uVar21 = func_0x07844e10(0,arg1 + 0x220);
            uVar15 = func_0x07844db0(0,arg1 + 0x230);
            func_0x078496e0((uVar21 / 600.0) / 1000000.0,uVar20,0x2b898,uVar4,uVar3,uVar8,uVar10,uVar5,uVar6,
                            uVar7,uVar9,uVar15);
            