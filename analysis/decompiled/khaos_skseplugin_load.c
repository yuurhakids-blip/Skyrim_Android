
void sym.KHAOS.dll_SKSEPlugin_Load(void)

{
    bool bVar1;
    char cVar2;
    int iVar3;
    char *pcVar4;
    char *pcVar5;
    uint uStack_ec;
    uint uStack_e8;
    uint uStack_e4;
    uint uStack_e0;
    uint ****ppppuStack_dc;
    uint uStack_d8;
    ulong uStack_d4;
    uint uStack_cc;
    uint uStack_c8;
    ulong uStack_c4;
    uint ****appppuStack_bc [5];
    uint32_t uStack_a8;
    uint uStack_a4;
    uint uStack_a0;
    int aiStack_9c [36];
    uint32_t uStack_c;
    
    uStack_c = global.0x100de080 ^ &uStack_ec;
    if (global.0x100e05c0 != 0 || global.0x100e05c4 != 0) {
        (*_sym.imp.KERNEL32.dll_GetTickCount64)();
    }
    LOCK();
    if (*0x100e05c8 == 0) {
        *0x100e05c8 = 0;
    }
    UNLOCK();
    sym.KHAOS.dll_KHAOS_ReleaseFence("[KHAOS] startupProbe=%s","release-disabled");
    cVar2 = fcn.1001d2d0();
    pcVar5 = "ready";
    pcVar4 = "ready";
    if (cVar2 == '\0') {
        pcVar4 = "offline";
    }
    cVar2 = sym.KHAOS.dll_KHAOS_ReleaseFence("[KHAOS] resourceHost64=%s",pcVar4);
    if (cVar2 != '\0') {
        cVar2 = fcn.1001dad0();
        pcVar4 = 0x100c473c;
        if (cVar2 == '\0') {
            pcVar4 = "FAILED";
        }
        sym.KHAOS.dll_KHAOS_ReleaseFence("[KHAOS] resourceHost64 ping=%s",pcVar4);
    }
    fcn.1001e420();
    (*_sym.imp.KERNEL32.dll_AcquireSRWLockExclusive)(0x100e3340);
    iVar3 = fcn.1001e7f0();
    global.0x100dedba = iVar3 != 0;
    iVar3 = fcn.1001e7f0();
    global.0x100dedb9 = iVar3 != 0;
    iVar3 = fcn.1001e7f0();
    global.0x100e154c = iVar3 != 0;
    iVar3 = fcn.1001e7f0();
    global.0x100e2894 = iVar3 != 0;
    iVar3 = fcn.1001e7f0();
    global.0x100dedb8 = iVar3 != 0;
    iVar3 = fcn.1001e7f0();
    global.0x100e2895 = iVar3 != 0;
    iVar3 = fcn.1001e7f0();
    global.0x100e2867 = iVar3 != 0;
    fcn.10073f70(aiStack_9c,0,0x88);
    uStack_a4 = 2;
    uStack_a0 = 0x90;
    fcn.1001dbb0();
    if (aiStack_9c[0] == 0) {
        global.0x100e154b = 1;
    }
    else {
        if (global.0x100e2895 != 0) {
            global.0x100dedb8 = 1;
        }
        global.0x100e154b = 1;
        if (global.0x100dedb8 != 0) {
            fcn.1001e550();
            uStack_c8 = 0;
            ppppuStack_dc = appppuStack_bc;
            if (7 < uStack_a8) {
                ppppuStack_dc = appppuStack_bc[0];
            }
            uStack_ec = 2;
            uStack_e8 = 0x30;
            uStack_e4 = 9;
            uStack_e0 = 2;
            uStack_d8 = 0;
            uStack_d4 = 0;
            uStack_cc = 0;
            uStack_c4 = 0;
            cVar2 = fcn.1001d450();
            if (cVar2 != '\0') {
                global.0x100e2865 = 1;
            }
            fcn.1001e0c0();
        }
        if (global.0x100e2894 != 0) {
            fcn.1001e9d0();
        }
    }
    (*_sym.imp.KERNEL32.dll_ReleaseSRWLockExclusive)(0x100e3340);
    fcn.100079e0();
    if (global.0x100e0ac6 == 0) {
        iVar3 = fcn.1006e970();
        if (iVar3 == 0) {
            (*_sym.imp.KERNEL32.dll_GetCurrentThread)();
            uStack_e4 = 0x10001580;
            iVar3 = fcn.1006eeb0();
            if (((iVar3 == 0) && (iVar3 = fcn.1006ef20(), iVar3 == 0)) && (iVar3 = fcn.1006ef20(), iVar3 == 0)) {
                iVar3 = fcn.1006eae0();
                global.0x100e0ac6 = iVar3 == 0;
                bVar1 = global.0x100e0ac6;
                goto code_r0x100015c8;
            }
        }
        fcn.1006ea00();
        bVar1 = false;
    }
    else {
        bVar1 = true;
    }
code_r0x100015c8:
    if (!bVar1) {
        pcVar5 = "FAILED_FAIL_OPEN";
    }
    sym.KHAOS.dll_KHAOS_ReleaseFence("[KHAOS] standaloneRenderer=%s KronosRequired=0",pcVar5);
    fcn.10071d85();
    return;
}

