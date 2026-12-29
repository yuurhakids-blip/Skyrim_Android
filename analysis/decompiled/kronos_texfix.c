
uint fcn.10008300(void)

{
    int iVar1;
    uint uVar2;
    uint32_t uVar3;
    uint32_t *puVar4;
    code *pcVar5;
    uint32_t *puVar6;
    uint32_t *puVar7;
    int32_t var_8h;
    DWORD lpflOldProtect;
    
    if (global.0x1006fa85 != 0) {
        return 1;
    }
    iVar1 = sym.imp.KERNEL32.dll_GetModuleHandleA(0);
    puVar4 = -(iVar1 != 0) & iVar1 + 0xc6b3e8U;
    iVar1 = sym.imp.KERNEL32.dll_GetModuleHandleA(0);
    puVar7 = -(iVar1 != 0) & iVar1 + 0xc6b3ecU;
    iVar1 = sym.imp.KERNEL32.dll_GetModuleHandleA(0);
    puVar6 = -(iVar1 != 0) & iVar1 + 0xc6b3f0U;
    if (puVar4 == NULL) {
code_r0x1000837d:
        uVar3 = 0;
    }
    else {
        uVar3 = *puVar4;
        lpflOldProtect = 0;
        iVar1 = (*_sym.imp.KERNEL32.dll_VirtualProtect)(puVar4,4,0x40,&lpflOldProtect);
        if (iVar1 == 0) goto code_r0x1000837d;
        *puVar4 = 0x10007fa0;
        (*_sym.imp.KERNEL32.dll_VirtualProtect)(puVar4,4,lpflOldProtect,&lpflOldProtect);
        uVar2 = (*_sym.imp.KERNEL32.dll_GetCurrentProcess)(puVar4,4);
        (*_sym.imp.KERNEL32.dll_FlushInstructionCache)(uVar2);
    }
    global.0x1006fcf0 = uVar3;
    if (puVar7 == NULL) {
code_r0x1000840a:
        uVar3 = 0;
        pcVar5 = _sym.imp.KERNEL32.dll_VirtualProtect;
    }
    else {
        uVar3 = *puVar7;
        lpflOldProtect = 0;
        iVar1 = (*_sym.imp.KERNEL32.dll_VirtualProtect)(puVar7,4,0x40,&lpflOldProtect);
        pcVar5 = _sym.imp.KERNEL32.dll_VirtualProtect;
        if (iVar1 == 0) goto code_r0x1000840a;
        *puVar7 = 0x100080c0;
        (*pcVar5)(puVar7,4,lpflOldProtect,&lpflOldProtect);
        uVar2 = (*_sym.imp.KERNEL32.dll_GetCurrentProcess)(puVar7,4);
        (*_sym.imp.KERNEL32.dll_FlushInstructionCache)(uVar2);
    }
    global.0x1006fd10 = uVar3;
    if (puVar6 != NULL) {
        uVar3 = *puVar6;
        lpflOldProtect = 0;
        iVar1 = (*pcVar5)(puVar6,4,0x40,&lpflOldProtect);
        if (iVar1 != 0) {
            *puVar6 = 0x100081e0;
            (*pcVar5)(puVar6,4,lpflOldProtect,&lpflOldProtect);
            uVar2 = (*_sym.imp.KERNEL32.dll_GetCurrentProcess)(puVar6,4);
            (*_sym.imp.KERNEL32.dll_FlushInstructionCache)(uVar2);
            goto code_r0x10008453;
        }
    }
    uVar3 = 0;
code_r0x10008453:
    global.0x1006fd0c = uVar3;
    if (((global.0x1006fcf0 == 0) || (global.0x1006fd10 == 0)) || (uVar3 == 0)) {
        return 0;
    }
    global.0x1006fa85 = 1;
    return 1;
}

