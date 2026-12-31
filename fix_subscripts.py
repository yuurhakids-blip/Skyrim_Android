with open('runtime/d3d9_device.cpp', 'r') as f:
    content = f.read()

replacements = [
    ('pixelShaderIntConstants_[0][StartRegister + i][0]', 'pixelShaderIntConstants_[StartRegister + i][0]'),
    ('pixelShaderIntConstants_[0][StartRegister + i][1]', 'pixelShaderIntConstants_[StartRegister + i][1]'),
    ('pixelShaderIntConstants_[0][StartRegister + i][2]', 'pixelShaderIntConstants_[StartRegister + i][2]'),
    ('vertexShaderIntConstants_[0][StartRegister + i][0]', 'vertexShaderIntConstants_[StartRegister + i][0]'),
    ('vertexShaderIntConstants_[0][StartRegister + i][1]', 'vertexShaderIntConstants_[StartRegister + i][1]'),
    ('vertexShaderIntConstants_[0][StartRegister + i][2]', 'vertexShaderIntConstants_[StartRegister + i][2]'),
    ('vertexShaderIntConstants_[0][StartRegister + i][3]', 'vertexShaderIntConstants_[StartRegister + i][3]'),
    ('pixelShaderBoolConstants_[0][StartRegister + i][0]', 'pixelShaderBoolConstants_[StartRegister + i][0]'),
    ('pixelShaderBoolConstants_[0][StartRegister + i][1]', 'pixelShaderBoolConstants_[StartRegister + i][1]'),
    ('pixelShaderBoolConstants_[0][StartRegister + i][2]', 'pixelShaderBoolConstants_[StartRegister + i][2]'),
    ('pixelShaderBoolConstants_[0][StartRegister + i][3]', 'pixelShaderBoolConstants_[StartRegister + i][3]'),
]

count = 0
for old, new in replacements:
    if old in content:
        content = content.replace(old, new)
        count += 1
        print(f'Fixed: {old[:50]}...')
    else:
        print(f'NOT FOUND: {old[:60]}...')

with open('runtime/d3d9_device.cpp', 'w') as f:
    f.write(content)

print(f'Done! Fixed {count} occurrences')
