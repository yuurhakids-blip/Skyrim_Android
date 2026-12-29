
void fcn.10017e30(void)

{
    code *pcVar1;
    char *pcVar2;
    char cVar3;
    uint8_t extraout_AH_00;
    uint8_t extraout_AH_01;
    uint8_t extraout_AH_02;
    uint8_t extraout_AH_03;
    int16_t iVar4;
    uint8_t extraout_AH;
    HWND HVar5;
    int iVar6;
    int arg_8h;
    int *piVar7;
    int *extraout_ECX;
    int *extraout_ECX_00;
    uchar uVar8;
    uint8_t uVar9;
    uint unaff_EBX;
    int iVar10;
    uint32_t uVar11;
    char *unaff_EDI;
    int iVar12;
    ushort in_CS;
    ulong uVar13;
    int8_t var_7fh;
    ushort uVar14;
    DWORD var_20h;
    int32_t var_1ch;
    int8_t var_18h;
    unkbyte3 Stack_1b;
    int8_t var_14h;
    unkbyte3 Stack_17;
    int8_t var_eh;
    unkbyte3 Stack_11;
    int8_t var_ah;
    unkbyte3 Stack_d;
    uint16_t var_6h;
    uint16_t var_4h;
    uint16_t var_2h;
    
    pcVar1 = _sym.imp.USER32.dll_GetAsyncKeyState;
    if (((global.0x100e09b1 != 0) && (global.0x100ded0e != 0)) && (global.hWnd.0x100e0ac0 != 0)) {
        if (global.0x100e09b2 != 0) {
            iVar10 = 0;
            do {
                (*pcVar1)(iVar10);
                (&global.0x100e0ac8)[iVar10] = extraout_AH >> 7;
                iVar10 = iVar10 + 1;
            } while (iVar10 < 0x100);
            fcn.10073f70(&global.0x100e09c0,0,0x100);
            return;
        }
        HVar5 = (*_sym.imp.USER32.dll_GetForegroundWindow)();
        pcVar2 = _sym.imp.USER32.dll_GetAncestor;
        if (HVar5 != global.hWnd.0x100e0ac0) {
            iVar10 = sym.imp.USER32.dll_GetAncestor(global.hWnd.0x100e0ac0,2);
            iVar6 = sym.imp.USER32.dll_GetAncestor(HVar5,2);
            unaff_EDI = pcVar2;
            if (iVar6 != iVar10) {
                return;
            }
        }
        iVar10 = (*_sym.imp.KERNEL32.dll_GetTickCount)();
        uVar11 = global.0x100e0028;
        pcVar1 = _sym.imp.USER32.dll_GetAsyncKeyState;
        if ((global.0x100e0bf4 != 0) && (iVar10 - global.0x100e0bf4 < 0x96)) {
            if (global.0x100e0bc8 != 0) {
                if (global.0x100e0bf8 < global.0x100e0bc8) {
                    uVar11 = 1;
                    do {
                        uVar14 = unaff_EBX >> 0x10;
                        if ((&global.0x100e09c0)[uVar11] != 0) {
                            if (0xff < uVar11) {
                                uVar13 = fcn.10072295();
                                cVar3 = *(HVar5 + (uVar13 & 0xff));
                                piVar7 = CONCAT31(uVar13 >> 8,cVar3);
                                *extraout_ECX = *extraout_ECX + '\x10';
                                *piVar7 = *piVar7 + cVar3;
                                *piVar7 = *piVar7 + cVar3;
                                *piVar7 = *piVar7 + cVar3;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *piVar7 = *piVar7 + cVar3;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + cVar3;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *piVar7 = *piVar7 + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + piVar7;
                                *extraout_ECX = *extraout_ECX + cVar3;
                                *unaff_EDI = *unaff_EDI + extraout_ECX;
                                *piVar7 = *piVar7 + (uVar13 >> 0x20);
                                piVar7 = func_0x00100181(CONCAT22(uVar14,in_CS));
                                cVar3 = piVar7;
                                *piVar7 = *piVar7 + cVar3;
                                *piVar7 = *piVar7 + cVar3;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *extraout_ECX_00 = *extraout_ECX_00 + piVar7;
                                *piVar7 = *piVar7 + cVar3;
                                *piVar7 = *piVar7 + cVar3;
                                *extraout_ECX_00 = *extraout_ECX_00 + cVar3;
                                *piVar7 = *piVar7 + piVar7;
                                pcVar1 = swi(3);
                                (*pcVar1)();
                                return;
                            }
                            (&global.0x100e09c0)[uVar11] = 0;
                            fcn.10017ca0();
                        }
                        uVar11 = uVar11 + 1;
                    } while (uVar11 < 0x100);
                }
                else {
                    fcn.10073f70(&global.0x100e09c0,0,0x100);
                }
            }
            pcVar1 = _sym.imp.USER32.dll_GetAsyncKeyState;
            iVar10 = 0;
            do {
                (*pcVar1)(iVar10);
                (&global.0x100e0ac8)[iVar10] = extraout_AH_00 >> 7;
                iVar10 = iVar10 + 1;
            } while (iVar10 < 0x100);
            return;
        }
        sym.imp.USER32.dll_GetAsyncKeyState(0x11);
        _var_eh = CONCAT31(Stack_11,extraout_AH_01 >> 7);
        sym.imp.USER32.dll_GetAsyncKeyState(0x10);
        _var_14h = CONCAT31(Stack_17,extraout_AH_02 >> 7);
        sym.imp.USER32.dll_GetAsyncKeyState(0x12);
        _var_18h = CONCAT31(Stack_1b,extraout_AH_03 >> 7);
        iVar4 = sym.imp.USER32.dll_GetAsyncKeyState(0x5b);
        if ((iVar4 < 0) || (iVar4 = (*pcVar1)(0x5c), iVar4 < 0)) {
            uVar8 = 1;
        }
        else {
            uVar8 = 0;
        }
        _var_ah = CONCAT31(Stack_d,uVar8);
        if ((((*(uVar11 + 0xb9d) != '\0') && (fcn.10020420(0x1000,_var_eh), *(uVar11 + 0xb9d) != '\0')) &&
            (fcn.10020420(0x2000,_var_14h), *(uVar11 + 0xb9d) != '\0')) &&
           (fcn.10020420(0x4000,_var_18h), *(uVar11 + 0xb9d) != '\0')) {
            fcn.10020420(0x8000,_var_ah);
        }
        iVar6 = 1;
        iVar12 = -0x20;
        do {
            if (6 < iVar6) {
                iVar4 = (*_sym.imp.USER32.dll_GetAsyncKeyState)(iVar6);
                cVar3 = iVar4 >> 0xf;
                uVar9 = -cVar3;
                _var_18h = CONCAT31(Stack_1b,uVar9);
                if (uVar9 != (&global.0x100e0ae9)[iVar12]) {
                    (&global.0x100e0ae9)[iVar12] = -cVar3;
                    (*_sym.imp.USER32.dll_MapVirtualKeyA)(iVar6,0);
    //switch table (133 cases) at 0x100181b4
                    switch(iVar12) {
                    case 0:
                    case 1:
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                    case 0xc:
                    case 0xd:
                    case 0x4e:
                    case 0x6f:
                    case 0x82:
                    case 0x84:
                        break;
                    default:
                    }
                    arg_8h = fcn.1006d1d0();
                    if ((arg_8h != 0) && ((*_sym.imp.USER32.dll_MapVirtualKeyA)(iVar6,0), *(uVar11 + 0xb9d) != '\0'))
                    {
                        fcn.10020420(arg_8h,_var_18h);
                    }
                    if (((iVar4 < 0) && (-1 < extraout_AH_01)) && (-1 < extraout_AH_03)) {
                        if (((iVar6 < 0x30) || (0x39 < iVar6)) &&
                           (((iVar6 < 0x41 || (0x5a < iVar6)) && ((iVar6 != 0x20 && (0xf < iVar6 - 0x60U)))))) {
                            switch(iVar6) {
                            case 0xba:
                            case 0xbb:
                            case 0xbc:
                            case 0xbd:
                            case 0xbe:
                            case 0xbf:
                            case 0xc0:
                            case 0xdb:
                            case 0xdc:
                            case 0xdd:
                            case 0xde:
                            case 0xdf:
                            case 0xe2:
                                break;
                            default:
                                goto code_r0x1001819a;
                            }
                        }
                        if ((global.0x100e0bf8 == 0) || (0x95 < iVar10 - global.0x100e0bf8)) {
                            fcn.10017ca0();
                        }
                    }
                }
            }
code_r0x1001819a:
            iVar12 = iVar12 + 1;
            iVar6 = iVar6 + 1;
        } while (iVar12 < 0xdf);
    }
    return;
}

