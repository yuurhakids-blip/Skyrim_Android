import re

with open('runtime/d3d9_device.cpp', 'r') as f:
    content = f.read()

# Replace remaining stubs

# 1. SetStreamSourceFreq/GetStreamSourceFreq
old = '''HRESULT D3D9Device::SetStreamSourceFreq(UINT, UINT) { return D3D_OK; }
HRESULT D3D9Device::GetStreamSourceFreq(UINT, UINT*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::SetStreamSourceFreq(UINT StreamNumber, UINT Divider) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    streamSourceFreqs_[StreamNumber] = Divider;
    return D3D_OK;
}
HRESULT D3D9Device::GetStreamSourceFreq(UINT StreamNumber, UINT* Divider) {
    if (!Divider) return D3DERR_INVALIDCALL;
    if (StreamNumber >= 20) return D3DERR_INVALIDCALL;
    *Divider = streamSourceFreqs_[StreamNumber];
    return D3D_OK;
}'''
content = content.replace(old, new)

# 2. SetCurrentTexturePalette/GetCurrentTexturePalette
old = '''HRESULT D3D9Device::SetCurrentTexturePalette(UINT) { return D3D_OK; }
HRESULT D3D9Device::GetCurrentTexturePalette(UINT*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::SetCurrentTexturePalette(UINT PaletteNumber) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (PaletteNumber >= 256) return D3DERR_INVALIDCALL;
    currentTexturePalette_ = PaletteNumber;
    return D3D_OK;
}
HRESULT D3D9Device::GetCurrentTexturePalette(UINT* PaletteNumber) {
    if (!PaletteNumber) return D3DERR_INVALIDCALL;
    *PaletteNumber = currentTexturePalette_;
    return D3D_OK;
}'''
content = content.replace(old, new)

# 3. SetClipPlane/GetClipPlane
old = '''HRESULT D3D9Device::SetClipPlane(DWORD, const float*) { return D3D_OK; }
HRESULT D3D9Device::GetClipPlane(DWORD, float*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::SetClipPlane(DWORD Index, const float* pPlane) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Index >= 6) return D3DERR_INVALIDCALL;
    if (!pPlane) return D3DERR_INVALIDCALL;
    clipPlanes_[Index] = *reinterpret_cast<const D3DPLANE*>(pPlane);
    return D3D_OK;
}
HRESULT D3D9Device::GetClipPlane(DWORD Index, float* pPlane) {
    if (!pPlane) return D3DERR_INVALIDCALL;
    if (Index >= 6) return D3DERR_INVALIDCALL;
    *reinterpret_cast<D3DPLANE*>(pPlane) = clipPlanes_[Index];
    return D3D_OK;
}'''
content = content.replace(old, new)

# 4. SetClipStatus/GetClipStatus
old = '''HRESULT D3D9Device::SetClipStatus(const D3DCLIPSTATUS9*) { return D3D_OK; }
HRESULT D3D9Device::GetClipStatus(D3DCLIPSTATUS9*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::SetClipStatus(const D3DCLIPSTATUS9* pClipStatus) {
    if (!pClipStatus) return D3DERR_INVALIDCALL;
    clipStatus_ = *pClipStatus;
    return D3D_OK;
}
HRESULT D3D9Device::GetClipStatus(D3DCLIPSTATUS9* pClipStatus) {
    if (!pClipStatus) return D3DERR_INVALIDCALL;
    *pClipStatus = clipStatus_;
    return D3D_OK;
}'''
content = content.replace(old, new)

# 5. SetMaterial/GetMaterial
old = '''HRESULT D3D9Device::SetMaterial(const D3DMATERIAL9*) { return D3D_OK; }
HRESULT D3D9Device::GetMaterial(D3DMATERIAL9*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::SetMaterial(const D3DMATERIAL9* pMaterial) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pMaterial) return D3DERR_INVALIDCALL;
    material_ = *pMaterial;
    return D3D_OK;
}
HRESULT D3D9Device::GetMaterial(D3DMATERIAL9* pMaterial) {
    if (!pMaterial) return D3DERR_INVALIDCALL;
    *pMaterial = material_;
    return D3D_OK;
}'''
content = content.replace(old, new)

# 6. SetLight/GetLight
old = '''HRESULT D3D9Device::SetLight(DWORD, const D3DLIGHT9*) { return D3D_OK; }
HRESULT D3D9Device::GetLight(DWORD, D3DLIGHT9*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::SetLight(DWORD Index, const D3DLIGHT9* pLight) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (!pLight) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    lights_[Index] = *pLight;
    return D3D_OK;
}
HRESULT D3D9Device::GetLight(DWORD Index, D3DLIGHT9* pLight) {
    if (!pLight) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    *pLight = lights_[Index];
    return D3D_OK;
}'''
content = content.replace(old, new)

# 7. LightEnable/GetLightEnable
old = '''HRESULT D3D9Device::LightEnable(DWORD, WINBOOL) { return D3D_OK; }
HRESULT D3D9Device::GetLightEnable(DWORD, WINBOOL*) { return D3DERR_NOTAVAILABLE; }'''
new = '''HRESULT D3D9Device::LightEnable(DWORD Index, WINBOOL Enable) {
    if (!renderer_) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    lightEnable_[Index] = Enable ? TRUE : FALSE;
    return D3D_OK;
}
HRESULT D3D9Device::GetLightEnable(DWORD Index, WINBOOL* pEnable) {
    if (!pEnable) return D3DERR_INVALIDCALL;
    if (Index >= 8) return D3DERR_INVALIDCALL;
    *pEnable = lightEnable_[Index];
    return D3D_OK;
}'''

content = content.replace(old, new)

with open('runtime/d3d9_device.cpp', 'w') as f:
    f.write(content)

print('Done - all stubs replaced')
EOF
python3 /data/data/com.termux/files/home/Skyrim_Android/fix_stubs.py
