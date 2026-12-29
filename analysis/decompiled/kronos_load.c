

uint sym.KronosSuite.dll_SKSEPlugin_Load(void)

{
    uint8_t uVar1;
    char cVar2;
    code *pcVar3;
    int iVar4;
    char *pcVar5;
    uint *puVar6;
    int *unaff_EDI;
    uint *puVar7;
    uint uStack_930;
    uint uStack_92c;
    uint32_t *puStack_928;
    code *pcStack_924;
    uint uStack_920;
    uint uStack_91c;
    uint auStack_918 [581];
    
    fcn.10001210();
    if ((global.0x1006e0aa != 0) && (global.stream.0x100850a4 == NULL)) {
        (*_sym.imp.api_ms_win_crt_stdio_l1_1_0.dll_fopen_s)
                  (&global.stream.0x100850a4,"Data\\SKSE\\Plugins\\KronosSuite.log",0x10068910);
        if (global.stream.0x100850a4 != NULL) {
            fcn.1000ecf0(0x10068914,unaff_EDI);
            fcn.1000ecf0(0x10068940,unaff_EDI);
        }
    }
    fcn.1000ecf0(0x10068980,unaff_EDI);
    fcn.1000ecf0(0x100689a0,unaff_EDI);
    uVar1 = global.0x1006fc76;
    LOCK();
    global.0x1006fc76 = 1;
    UNLOCK();
    if (uVar1 == 0) {
        sub.VCRUNTIME140.dll_memset(&global.0x10083e90,0,0x820);
        (*_sym.imp.KERNEL32.dll_QueryPerformanceFrequency)(&global.0x1006fe78);
        global.0x100846b0 = 1;
        global.0x100846b4 = 0x18;
        global.0x100846b8 = 0x10009e50;
        global.0x100846c0 = global.0x1006fe78;
        global.0x100846c4 = global.0x1006fe7c;
    }
    fcn.1000a6e0();
    sub.VCRUNTIME140.dll_memset(&global.0x10085000,0,0x60);
    global.0x10084ff0 = 0;
    global.0x1006fe56 = 0;
    fcn.1000b180();
    fcn.1000b1f0();
    fcn.1000a8c0();
    sub.VCRUNTIME140.dll_memset(&global.0x1006fd30,0,0x78);
    global.0x1006fd18 = 0;
    sub.VCRUNTIME140.dll_memset(auStack_918,0,0x910);
    fcn.1000abf0();
    LOCK();
    global.0x10084fe0 = global.0x10084fe0 + 1;
    UNLOCK();
    LOCK();
    UNLOCK();
    puVar6 = auStack_918;
    puVar7 = 0x100846d0;
    for (iVar4 = 0x244; iVar4 != 0; iVar4 = iVar4 + -1) {
        *puVar7 = *puVar6;
        puVar6 = puVar6 + 1;
        puVar7 = puVar7 + 1;
    }
    LOCK();
    UNLOCK();
    LOCK();
    global.0x10084fe0 = global.0x10084fe0 + 1;
    UNLOCK();
    cVar2 = fcn.10004400();
    pcVar5 = "[Display] compatibility layer unavailable; classic D3D9 continues";
    if (cVar2 != '\0') {
        pcVar5 = "[Display] compatibility layer ready";
    }
    fcn.1000ecf0(pcVar5,unaff_EDI);
    if ((global.0x1006e0ae == 0) || (global.0x1006e1b4 != 1)) {
        pcVar5 = "[D3D] Texture RAM duplication fix disabled by INI";
    }
    else {
        cVar2 = fcn.10008300();
        if (cVar2 == '\0') {
            fcn.1000ecf0(0x1006702c,global.0x1006fcf0);
            pcVar5 = "[D3D] Texture RAM duplication fix FAILED";
        }
        else {
            fcn.1000ecf0(0x10067060,global.0x1006fa85 != 0);
            pcVar5 = "[D3D] Texture RAM duplication fix installed";
        }
    }
    fcn.1000ecf0(pcVar5,unaff_EDI);
    if (global.0x1006fe57 != 0) {
        global.0x10083e8d = 1;
        fcn.1000ecf0(0x10068760,unaff_EDI);
        goto code_r0x1000f0d1;
    }
    iVar4 = (*_sym.imp.KERNEL32.dll_GetModuleHandleA)("KHAOS.dll");
    if (iVar4 == 0) {
        pcVar5 = "[KHAOSConsumer] KHAOS.dll absent; Kronos standalone renderer route selected";
code_r0x1000f0a4:
        fcn.1000ecf0(pcVar5,unaff_EDI);
        global.0x10083e8d = 0;
    }
    else {
        pcVar3 = (*_sym.imp.KERNEL32.dll_GetProcAddress)(iVar4,"KHAOS_Render_RegisterSinkV1");
        if (pcVar3 == NULL) {
            pcVar5 = 
            "[KHAOSConsumer] KHAOS.dll present but provider ABI missing; Kronos standalone renderer route selected";
            goto code_r0x1000f0a4;
        }
        uStack_930 = 1;
        uStack_92c = 0x18;
        puStack_928 = &global.0x1008507c;
        pcStack_924 = fcn.1000b680;
        uStack_920 = 0x1000b690;
        uStack_91c = 0x1000b6c0;
        iVar4 = (*pcVar3)(&uStack_930);
        global.0x1006fe57 = iVar4 != 0;
        pcVar5 = "READY";
        if (iVar4 == 0) {
            pcVar5 = "FAILED";
        }
        fcn.1000ecf0(0x100676d0,pcVar5);
        global.0x10083e8d = global.0x1006fe57;
        if (global.0x1006fe57 != 0) {
            fcn.1000ecf0(0x10068760,unaff_EDI);
            goto code_r0x1000f0d1;
        }
    }
    fcn.1000e4a0();
    fcn.1000ecf0(0x100687b0,global.0x10084fe4 != 0);
code_r0x1000f0d1:
    fcn.1000ecf0(0x10068b28,unaff_EDI);
    return 1;
}

