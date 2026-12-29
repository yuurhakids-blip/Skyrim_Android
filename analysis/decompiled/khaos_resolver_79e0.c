
void fcn.100079e0(void)

{
    code *pcVar1;
    char cVar2;
    int iVar3;
    int32_t arg_8h;
    uint uVar4;
    int32_t *piVar5;
    int32_t var_60h;
    uint32_t var_4ch;
    LPSTR lpReturnedString;
    int32_t var_4h;
    
    var_4h = global.0x100de080 ^ *0x10 - 4U;
    if (global.0x100e05d0 != 0) goto code_r0x10007ba2;
    global.0x100e05d0 = 1;
    iVar3 = (*_sym.imp.KERNEL32.dll_GetPrivateProfileIntA)
                      ("Input","BlockGameplayWhenMenusOpen",1,"Data\\SKSE\\Plugins\\KHAOS.ini");
    global.0x100deb30 = iVar3 != 0;
    fcn.10073f70(&lpReturnedString,0,0x40);
    (*_sym.imp.KERNEL32.dll_GetPrivateProfileStringA)
              ("Hotkeys","HubKey",&global.0x100c47e8,&lpReturnedString,0x40,"Data\\SKSE\\Plugins\\KHAOS.ini");
    fcn.100026f0();
    cVar2 = fcn.10001b20();
    if (cVar2 == '\0') {
        if (lpReturnedString != '\0') {
            sym.KHAOS.dll_KHAOS_ReleaseFence
                      ("[Hub] Invalid KHAOS.ini Hotkeys/HubKey=\'%s\'; using K.",&lpReturnedString);
        }
        arg_8h = 0x100c4dc4;
    }
    else {
        arg_8h = 0x100c4dcc;
    }
    fcn.10003990(arg_8h);
    fcn.10002ec0();
    uVar4 = fcn.10002240();
    piVar5 = &var_60h;
    if (0xf < var_4ch) {
        piVar5 = var_60h;
    }
    sym.KHAOS.dll_KHAOS_ReleaseFence
              ("[Hub] Start: native-contact hub, hotkey=%s VK=%d DX=%d.",piVar5,global.vKey.0x100deb34,uVar4);
    if (0xf < var_4ch) {
        iVar3 = var_60h;
        if (0xfff < var_4ch + 1) {
            iVar3 = *(var_60h + -4);
            if (0x1f < (var_60h - iVar3) - 4U) {
                fcn.10076f7d(0,0,0,0,0);
                pcVar1 = swi(3);
                (*pcVar1)();
                return;
            }
        }
        fcn.1007213c(iVar3);
    }
    if (global.0x100e1549 == 0) {
        (*_sym.imp.KERNEL32.dll_InitializeCriticalSection)(0x100e0c18);
        global.0x100e1549 = 1;
    }
    fcn.1001c780();
    if (global.0x100e0923 == 0) {
        global.0x100e0923 = 1;
        fcn.10010890();
        fcn.10011f90();
        fcn.10012190();
    }
    if (global.0x100e0921 == 0) {
        global.0x100e0921 = 1;
        cVar2 = fcn.1000f460();
        if (cVar2 != '\0') {
            iVar3 = fcn.1006e970();
            if (iVar3 == 0) {
                (*_sym.imp.KERNEL32.dll_GetCurrentThread)();
                iVar3 = fcn.1006eeb0();
                if (iVar3 == 0) {
                    iVar3 = fcn.1006ef20();
                    if (iVar3 == 0) {
                        iVar3 = fcn.1006eae0();
                        global.0x100e0917 = iVar3 == 0;
                        goto code_r0x10007b9b;
                    }
                }
            }
            fcn.1006ea00();
        }
    }
code_r0x10007b9b:
    fcn.10005130();
code_r0x10007ba2:
    fcn.10071d85();
    return;
}

