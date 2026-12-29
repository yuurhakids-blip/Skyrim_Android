
void fcn.1001c290(void)

{
    int *piVar1;
    int iVar2;
    int32_t arg_8h;
    uchar auStack_48 [4];
    int32_t iStack_44;
    uint uStack_40;
    uint uStack_3c;
    uint uStack_38;
    int32_t iStack_34;
    ulong uStack_30;
    uint32_t uStack_14;
    
    uStack_14 = global.0x100de080 ^ auStack_48;
    if (global.0x100ded28 != 0) {
        (*global.0x100ded28)();
    }
    piVar1 = fcn.1001c130();
    if (piVar1 != NULL) {
        iStack_44 = 0;
        uStack_40 = 0;
        uStack_3c = 0;
        uStack_38 = 0;
        iStack_34 = 0;
        uStack_30 = 0;
        iVar2 = (**(*piVar1 + 0xc0))(piVar1,&uStack_40);
        if (iVar2 < 0) {
            arg_8h = 0;
        }
        else {
            iStack_44 = iStack_34;
            arg_8h = iStack_34;
        }
        fcn.1001c0a0(arg_8h);
        if ((global.0x100e154b != 0) && (global.0x100e154a == 0)) {
            global.0x100e28c0 = global.0x100e28c0 + 1;
            if (global.0x100e28c0 == (global.0x100e28c0 / 0x78) * 0x78) {
                fcn.1001e420();
            }
        }
        fcn.10007be0(iStack_44);
    }
    fcn.10071d85();
    return;
}

