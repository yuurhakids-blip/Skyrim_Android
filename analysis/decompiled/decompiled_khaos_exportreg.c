
//WARNING: Removing unreachable block (ram,0x10004fda)
//WARNING: Removing unreachable block (ram,0x10004f7a)
//WARNING: Removing unreachable block (ram,0x10004f20)
//WARNING: Removing unreachable block (ram,0x10004eef)
//WARNING: Removing unreachable block (ram,0x10004f4a)
//WARNING: Removing unreachable block (ram,0x10004faa)
//WARNING: Removing unreachable block (ram,0x10004ec7)
//WARNING: Removing unreachable block (ram,0x10004ecf)
//WARNING: Removing unreachable block (ram,0x10004ed2)
//WARNING: Removing unreachable block (ram,0x10005104)
//WARNING: Removing unreachable block (ram,0x1000510e)
//WARNING: Removing unreachable block (ram,0x10005111)

uint __cdecl fcn.10004e30(int32_t arg_8h)

{
    int *piVar1;
    char cVar2;
    int iVar3;
    uint uVar4;
    int in_ECX;
    char *pcVar5;
    char *in_EDX;
    char *pcVar6;
    int32_t var_28h;
    int32_t var_24h;
    int64_t var_20h;
    int64_t var_18h;
    int64_t var_10h;
    int32_t var_8h;
    int32_t var_4h;
    
    if ((in_ECX != 0) &&
       ((iVar3 = (*_sym.imp.KERNEL32.dll_GetModuleHandleA)(0x100c4f60), iVar3 == 0 || (iVar3 != in_ECX)))) {
        iVar3 = sym.imp.KERNEL32.dll_GetProcAddress();
        if ((iVar3 != 0) && (cVar2 = fcn.10003b40(), cVar2 != '\0')) {
            pcVar6 = "unknown";
            if (in_EDX != NULL) {
                pcVar6 = in_EDX;
            }
            pcVar5 = pcVar6;
            do {
                cVar2 = *pcVar5;
                pcVar5 = pcVar5 + 1;
            } while (cVar2 != '\0');
            fcn.100094a0(pcVar6,pcVar5 - (pcVar6 + 1));
            pcVar5 = pcVar6;
            do {
                cVar2 = *pcVar5;
                pcVar5 = pcVar5 + 1;
            } while (cVar2 != '\0');
            fcn.100094a0(pcVar6,pcVar5 - (pcVar6 + 1));
            pcVar6 = "Native KHA-OS Modules";
            do {
                pcVar5 = pcVar6;
                pcVar6 = pcVar5 + 1;
            } while (*pcVar5 != '\0');
            fcn.100094a0(0x100c4fd4,pcVar5 + -0x100c4fd4);
            pcVar6 = "<unknown>";
            if (in_EDX != NULL) {
                pcVar6 = in_EDX;
            }
            pcVar5 = pcVar6;
            do {
                cVar2 = *pcVar5;
                pcVar5 = pcVar5 + 1;
            } while (cVar2 != '\0');
            fcn.100094a0(pcVar6,pcVar5 - (pcVar6 + 1));
            pcVar6 = "unknown";
            do {
                pcVar5 = pcVar6;
                pcVar6 = pcVar5 + 1;
            } while (*pcVar5 != '\0');
            fcn.100094a0(0x100c482c,pcVar5 + -0x100c482c);
            pcVar6 = "KHA-OS native menu contact.";
            do {
                pcVar5 = pcVar6;
                pcVar6 = pcVar5 + 1;
            } while (*pcVar5 != '\0');
            fcn.100094a0(0x100c4fec,pcVar5 + -0x100c4fec);
            *(arg_8h + 0x90) = in_ECX;
            uVar4 = sym.imp.KERNEL32.dll_GetProcAddress(in_ECX,"KHAOS_SetHosted");
            *(arg_8h + 0x94) = uVar4;
            uVar4 = sym.imp.KERNEL32.dll_GetProcAddress(in_ECX,"KHAOS_ToggleMenu");
            *(arg_8h + 0x98) = uVar4;
            uVar4 = sym.imp.KERNEL32.dll_GetProcAddress(in_ECX,"KHAOS_IsMenuOpen");
            *(arg_8h + 0x9c) = uVar4;
            uVar4 = sym.imp.KERNEL32.dll_GetProcAddress(in_ECX,"KHAOS_RenderFrame");
            *(arg_8h + 0xa0) = uVar4;
            uVar4 = sym.imp.KERNEL32.dll_GetProcAddress(in_ECX,"KHAOS_ProcessWndProc");
            *(arg_8h + 0xa4) = uVar4;
            piVar1 = arg_8h + 0xa8;
            *piVar1 = 0;
            *(arg_8h + 0xac) = 0;
            *(arg_8h + 0xb0) = 0;
            *(arg_8h + 0xb4) = 0;
            *(arg_8h + 0xb8) = 0;
            *(arg_8h + 0xc0) = 0;
            iVar3 = sym.imp.KERNEL32.dll_GetProcAddress(in_ECX,0x100cd7dc);
            if (iVar3 != 0) {
                *(arg_8h + 0xac) = 0x1c;
                cVar2 = fcn.1000c880();
                if (((((cVar2 == '\0') || (*piVar1 != 1)) || (*(arg_8h + 0xac) < 0x1c)) ||
                    ((*(arg_8h + 0xb0) == 0 || (*(arg_8h + 0xb4) == 0)))) ||
                   ((*(arg_8h + 0xb8) == 0 || ((*(arg_8h + 0xbc) == 0 || (*(arg_8h + 0xc0) == 0)))))) {
                    *piVar1 = 0;
                    *(arg_8h + 0xac) = 0;
                    *(arg_8h + 0xb0) = 0;
                    *(arg_8h + 0xb4) = 0;
                    *(arg_8h + 0xb8) = 0;
                    *(arg_8h + 0xc0) = 0;
                }
            }
            if (*(arg_8h + 0xa0) == 0) {
                *piVar1 = 0;
                *(arg_8h + 0xac) = 0;
                *(arg_8h + 0xb0) = 0;
                *(arg_8h + 0xb4) = 0;
                *(arg_8h + 0xb8) = 0;
                *(arg_8h + 0xc0) = 0;
            }
            *(arg_8h + 0xc4) = 0x100;
            *(arg_8h + 0xc6) = 1;
            return 1;
        }
    }
    return 0;
}

