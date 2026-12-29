
uint sym.HyperionSuite.dll_SKSEPlugin_Load(void)

{
    char cVar1;
    char *pcVar2;
    uint *puVar3;
    int iVar4;
    uchar auStack_40 [60];
    
    cVar1 = fcn.100085d0();
    if (cVar1 != '\0') {
        return 0;
    }
    pcVar2 = fcn.100080d0(auStack_40);
    if (*pcVar2 != '\0') {
        fcn.10001e30(0x10056b48,*pcVar2 != '\0');
    }
    puVar3 = fcn.10007f10();
    while (puVar3 != NULL) {
        if ((((((*(puVar3 + 5) == '\0') && (iVar4 = fcn.10008290(), 0 < iVar4)) &&
              ((puVar3[2] == 0 || (iVar4 = fcn.10008290(), iVar4 < 1)))) &&
             ((puVar3[3] == 0 || (iVar4 = fcn.10008290(), iVar4 < 1)))) &&
            ((puVar3[4] == 0 || (iVar4 = fcn.10008290(), 0 < iVar4)))) && (*puVar3 != NULL)) {
            (**puVar3)();
        }
        puVar3 = fcn.10007f10();
    }
    fcn.100069d0();
    fcn.10006750();
    fcn.10005c10();
    return 1;
}

