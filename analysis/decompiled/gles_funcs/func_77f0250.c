uint fcn.077f0250(int64_t arg1,int64_t arg2,int64_t arg3)

{
    uint32_t uVar1;
    uint64_t uVar2;
    uint uVar3;
    uint64_t uVar4;
    uint *puVar5;
    int64_t iVar6;
    uchar auVar7 [16];
    uint uStack_340;
    uchar uStack_33c;
    ulong uStack_338;
    ulong uStack_330;
    ulong uStack_328;
    uint uStack_320;
    ulong uStack_318;
    ulong uStack_310;
    ulong uStack_308;
    ulong uStack_300;
    ulong uStack_2f8;
    ulong uStack_2f0;
    ulong uStack_2e8;
    ulong uStack_2e0;
    ulong uStack_2d8;
    ulong uStack_2d0;
    ulong uStack_2c8;
    ulong uStack_2c0;
    ulong uStack_2b8;
    ulong uStack_2b0;
    ulong uStack_2a8;
    ulong uStack_2a0;
    ulong uStack_298;
    ulong uStack_290;
    ulong uStack_288;
    ulong uStack_280;
    ulong uStack_278;
    uint uStack_270;
    int64_t iStack_268;
    uint64_t uStack_260;
    int64_t iStack_258;
    int64_t iStack_250;
    uint uStack_248;
    ulong uStack_240;
    ulong uStack_238;
    ulong uStack_230;
    ulong uStack_228;
    ulong uStack_220;
    ulong uStack_218;
    ulong uStack_210;
    ulong uStack_208;
    ulong uStack_200;
    ulong uStack_1f8;
    ulong uStack_1f0;
    ulong uStack_1e8;
    ulong uStack_1e0;
    ulong uStack_1d8;
    uint uStack_1d0;
    int iStack_1cc;
    int iStack_1c8;
    int iStack_1c4;
    ulong uStack_1c0;
    uint uStack_1b8;
    uchar uStack_1b4;
    ulong uStack_1b0;
    ulong uStack_1a8;
    ulong uStack_1a0;
    uint uStack_198;
    ulong uStack_190;
    ulong uStack_188;
    ulong uStack_180;
    ulong uStack_178;
    ulong uStack_170;
    ulong uStack_168;
    ulong uStack_160;
    ulong uStack_158;
    ulong uStack_150;
    ulong uStack_148;
    ulong uStack_140;
    ulong uStack_138;
    ulong uStack_130;
    ulong uStack_128;
    ulong uStack_120;
    ulong uStack_118;
    ulong uStack_110;
    ulong uStack_108;
    ulong uStack_100;
    uint32_t uStack_f8;
    uint uStack_f4;
    uint uStack_f0;
    uint uStack_ec;
    uint uStack_e8;
    int64_t iStack_e0;
    uint64_t uStack_d8;
    int64_t iStack_d0;
    int64_t iStack_c8;
    uint uStack_c0;
    ulong uStack_b8;
    ulong uStack_b0;
    ulong uStack_a8;
    ulong uStack_a0;
    ulong uStack_98;
    ulong uStack_90;
    ulong uStack_88;
    ulong uStack_80;
    ulong uStack_78;
    ulong uStack_70;
    ulong uStack_68;
    ulong uStack_60;
    ulong uStack_58;
    ulong uStack_50;
    uint uStack_48;
    int iStack_44;
    int iStack_40;
    int iStack_3c;
    uint uStack_38;
    uint uStack_34;
    
    iStack_44 = arg2;
    uVar1 = iStack_44 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        puVar5 = *(arg1 + 0xdd8) + uVar1 * 0x188;
        if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar1) {
            puVar5 = NULL;
        }
    }
    else if ((iStack_44 == 0) || ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < (arg2 & 0xffffffffU)))
    {
        puVar5 = NULL;
    }
    else {
        puVar5 = *(arg1 + 0xda8) + (iStack_44 - 1) * 0x188;
    }
    iStack_40 = arg3;
    uVar1 = iStack_40 + 0xc0000000;
    if (uVar1 < 0xbfffffff) {
        iVar6 = *(arg1 + 0xdd8) + uVar1 * 0x188;
        if ((*(arg1 + 0xde0) - *(arg1 + 0xdd8) >> 3) * 0x7d6343eb1a1f58d1 <= uVar1) {
            iVar6 = 0;
        }
    }
    else {
        if (iStack_40 == 0) {
            return 0;
        }
        if ((*(arg1 + 0xdb0) - *(arg1 + 0xda8) >> 3) * 0x7d6343eb1a1f58d1 < (arg3 & 0xffffffffU)) {
            return 0;
        }
        iVar6 = *(arg1 + 0xda8) + (iStack_40 - 1) * 0x188;
    }
    if ((((iVar6 == 0 || puVar5 == NULL) || *(arg1 + 0x2e9) == '\0') || (*(puVar5 + 1) == '\0')) ||
       (*(iVar6 + 4) == '\0')) {
        return 0;
    }
    uStack_338 = 0;
    uStack_330 = 0;
    uStack_178 = 0xffffffffffffffff;
    uStack_170 = 0xffffffffffffffff;
    uStack_168 = 0xffffffffffffffff;
    uStack_110 = 0xffffffffffffffff;
    uStack_118 = 0xffffffffffffffff;
    uStack_100 = 0xffffffffffffffff;
    uStack_108 = 0xffffffffffffffff;
    auVar7 = NEON_fmov(0xbf800000,4);
    uStack_130 = 0xffffffffffffffff;
    uStack_128 = 0xffffffffffffffff;
    iStack_3c = 0;
    uStack_38 = 0;
    uStack_1b8 = 0;
    uStack_1b0 = 0;
    uStack_198 = 0xffffffff;
    uStack_1a0 = 0;
    uStack_1a8 = 0;
    uStack_180 = 0;
    uStack_188 = 0;
    uStack_190 = 0;
    uStack_158 = 0;
    uStack_160 = 0;
    uStack_148 = 0;
    uStack_150 = 0;
    uStack_138 = 0;
    uStack_140 = 0;
    uStack_120 = 0xffffffff;
    uStack_f8 = uStack_f8 & 0xffffff00;
    uStack_ec = auVar7._8_4_;
    uStack_e8 = auVar7._12_4_;
    uStack_f4 = auVar7._0_4_;
    uStack_f0 = auVar7._4_4_;
    iStack_c8 = 0;
    iStack_d0 = 0;
    uStack_d8 = 0;
    iStack_e0 = 0;
    uStack_c0 = 0x3f800000;
    uStack_a0 = 0;
    uStack_a8 = 0;
    uStack_90 = 0;
    uStack_98 = 0;
    uStack_80 = 0;
    uStack_88 = 0;
    uStack_70 = 0;
    uStack_78 = 0;
    uStack_60 = 0;
    uStack_68 = 0;
    uStack_50 = 0;
    uStack_58 = 0;
    uStack_b0 = 0;
    uStack_b8 = 0;
    uStack_34 = 0;
    uStack_1b4 = 1;
    uStack_48 = CONCAT31(uStack_48._1_3_,1);
    if (&uStack_1b8 == puVar5) {
        uStack_260 = 0;
        iStack_268 = 0;
        uStack_308 = 0;
        uStack_318 = 0;
        uStack_310 = 0;
        uStack_328 = 0;
    }
    else {
        func_0x077fded4(&uStack_1b0,*(puVar5 + 2),*(puVar5 + 4),(*(puVar5 + 4) - *(puVar5 + 2)) * -0x5555555555555555
                       );
        iStack_268 = iStack_e0;
        uStack_260 = uStack_d8;
        uStack_308 = uStack_180;
        uStack_328 = uStack_1a0;
        uStack_338 = uStack_1b0;
        uStack_330 = uStack_1a8;
        uStack_318 = uStack_190;
        uStack_310 = uStack_188;
    }
    uStack_1d8 = uStack_50;
    uStack_1e0 = uStack_58;
    uStack_230 = uStack_a8;
    iStack_250 = iStack_c8;
    iStack_258 = iStack_d0;
    iStack_3c = *(arg1 + 0x2f0) + 1;
    uStack_340 = uStack_1b8;
    *(arg1 + 0x2f0) = iStack_3c;
    uStack_2f8 = uStack_170;
    uStack_300 = uStack_178;
    uStack_2e8 = uStack_160;
    uStack_2f0 = uStack_168;
    *(arg1 + 0x2f8) = *(arg1 + 0x2f8) + 1;
    uStack_2b8 = uStack_130;
    uStack_2c0 = uStack_138;
    uStack_2a8 = uStack_120;
    uStack_2b0 = uStack_128;
    uStack_33c = uStack_1b4;
    uStack_2d8 = uStack_150;
    uStack_2e0 = uStack_158;
    uStack_2c8 = uStack_140;
    uStack_2d0 = uStack_148;
    uStack_278 = CONCAT44(uStack_ec,uStack_f0);
    uStack_280 = CONCAT44(uStack_f4,uStack_f8);
    uStack_1a8 = 0;
    uStack_1a0 = 0;
    uStack_1b0 = 0;
    uStack_288 = uStack_100;
    uStack_290 = uStack_108;
    uStack_190 = 0;
    uStack_188 = 0;
    uStack_180 = 0;
    uStack_270 = uStack_e8;
    uStack_298 = uStack_110;
    uStack_2a0 = uStack_118;
    uStack_d8 = 0;
    iStack_e0 = 0;
    if (iStack_c8 != 0) {
        uVar4 = *(iStack_d0 + 8);
        if ((uStack_260 & uStack_260 - 1) == 0) {
            uVar4 = uVar4 & uStack_260 - 1;
        }
        else if (uStack_260 <= uVar4) {
            uVar2 = 0;
            if (uStack_260 != 0) {
                uVar2 = uVar4 / uStack_260;
            }
            uVar4 = uVar4 - uVar2 * uStack_260;
        }
        *(iStack_268 + uVar4 * 8) = &iStack_258;
        iStack_d0 = 0;
        iStack_c8 = 0;
    }
    uStack_a8 = 0;
    uStack_238 = uStack_b0;
    uStack_240 = uStack_b8;
    uStack_228 = uStack_a0;
    uStack_220 = uStack_98;
    uStack_218 = uStack_90;
    uStack_a0 = 0;
    uStack_208 = uStack_80;
    uStack_210 = uStack_88;
    uStack_1f8 = uStack_70;
    uStack_200 = uStack_78;
    iStack_1cc = iStack_44;
    uStack_1d0 = uStack_48;
    uStack_1f0 = uStack_68;
    uStack_1e8 = uStack_60;
    uStack_1c0 = CONCAT44(uStack_34,uStack_38);
    uStack_90 = 0;
    uStack_98 = 0;
    uStack_88 = 0;
    uStack_80 = 0;
    uStack_70 = 0;
    uStack_78 = 0;
    uStack_68 = 0;
    uStack_60 = 0;
    uStack_50 = 0;
    uStack_58 = 0;
    iStack_1c8 = iStack_40;
    uStack_320 = uStack_198;
    uStack_248 = uStack_c0;
    iStack_1c4 = iStack_3c;
    uVar3 = func_0x077fd940(arg1 + 0xda8,&uStack_340);
    func_0x077f4934(&uStack_340);
    func_0x077f4934(&uStack_1b8);
    return uVar3;
}

| ?== x86 `e asm.arch`  strcmp two strings


uint64_t 