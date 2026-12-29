
void __fastcall fcn.100077e0(int *param_1)

{
    char cVar1;
    int iVar2;
    int iVar3;
    int iVar4;
    int32_t var_48h;
    uint uStack_48;
    int32_t var_40h;
    uint uStack_40;
    int32_t var_38h;
    int32_t var_34h;
    int32_t var_30h;
    int32_t var_2ch;
    char *var_28h;
    int32_t var_24h;
    int32_t var_20h;
    int32_t var_1ch;
    int32_t var_18h;
    int lpRect;
    int32_t var_10h;
    int32_t var_ch;
    int32_t var_8h;
    int32_t var_4h;
    
    var_4h = global.0x100de080 ^ *0x10 - 4U;
    if (global.0x100e05d3 != 0) {
code_r0x100078d8:
        fcn.10071d85();
        return;
    }
    if (param_1 != NULL) {
        var_48h = 0;
        uStack_48 = 0;
        var_40h = 0;
        uStack_40 = 0;
        iVar2 = (**(*param_1 + 0x24))(param_1,&var_48h);
        if (-1 < iVar2) {
            global.0x100e07b4 = var_40h;
            if (var_40h != 0) {
                iVar4 = 0x500;
                iVar3 = 0x2d0;
                lpRect = 0;
                var_10h = 0;
                var_ch = 0;
                var_8h = 0;
                iVar2 = (*_sym.imp.USER32.dll_GetClientRect)(var_40h,&lpRect);
                if (iVar2 != 0) {
                    iVar4 = var_ch - lpRect;
                    iVar3 = var_8h - var_10h;
                }
                var_18h = 0x10101;
                var_38h = global.0x100e07b4;
                var_28h = &global.0x100c5c08;
                var_24h = 0x10003b20;
                var_20h = 0x10007910;
                var_1ch = 0;
                var_34h = param_1;
                var_30h = iVar4;
                var_2ch = iVar3;
                cVar1 = fcn.10018a00();
                if (cVar1 == '\0') {
                    sym.KHAOS.dll_KHAOS_ReleaseFence
                              ("[Hub] ImGui init failed hwnd=%p device=%p",global.0x100e07b4,param_1);
                    fcn.10071d85();
                    return;
                }
                global.0x100e05d3 = 1;
                sym.KHAOS.dll_KHAOS_ReleaseFence
                          ("[Hub] ImGui initialized hwnd=%p device=%p",global.0x100e07b4,param_1);
                goto code_r0x100078d8;
            }
            goto code_r0x100078f5;
        }
    }
    global.0x100e07b4 = 0;
code_r0x100078f5:
    fcn.10071d85();
    return;
}

