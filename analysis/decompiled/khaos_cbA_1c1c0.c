
uint32_t fcn.1001c1c0(void)

{
    uint32_t uVar1;
    int *unaff_FS_OFFSET;
    int32_t var_1ch;
    int32_t var_18h;
    int32_t var_10h;
    uint uStack_10;
    int32_t var_8h;
    int32_t var_4h;
    
    var_4h = -2;
    uStack_10 = 0x100733b0;
    var_10h = *unaff_FS_OFFSET;
    var_8h = global.0x100de080 ^ 0x100dae68;
    *unaff_FS_OFFSET = &var_10h;
    fcn.1001bf70();
    if (global.0x100ded2c == 0) {
        uVar1 = 0;
    }
    else {
        uVar1 = (*global.0x100ded2c)();
    }
    global.0x100e0c04 = 0;
    if (uVar1 != 0) {
        global.0x100e0c04 = *(uVar1 + 0x38);
    }
    var_4h = -2;
    global.0x100e0c10 = uVar1;
    sym.KHAOS.dll_KHAOS_ReleaseFence
              ("[RenderProvider] standalone InitializeRenderer renderer=%p device=%p",uVar1,global.0x100e0c04);
    fcn.1001c000();
    *unaff_FS_OFFSET = var_10h;
    return uVar1;
}

