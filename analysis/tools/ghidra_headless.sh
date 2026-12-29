#!/usr/bin/env bash
#
# ghidra_headless.sh — Decompile functions using Ghidra headless mode
#
# Usage: ./ghidra_headless.sh <libmain.so> <output_dir> <offsets_csv>
#
# Example:
#   ./ghidra_headless.sh /tmp/libmain.so /tmp/decompile_output "0x78040e0,0x77c826c"
#

set -euo pipefail

LIBMAIN="${1:?missing libmain.so path}"
OUT_DIR="${2:?missing output dir}"
OFFSETS_CSV="${3:?missing offsets csv}"

# Find Ghidra installation directory
GHIDRA_DIR=""
for d in /opt/ghidra_*; do
  if [ -d "$d" ]; then
    GHIDRA_DIR="$d"
    break
  fi
done

if [ -z "$GHIDRA_DIR" ]; then
  echo "ERROR: Ghidra installation not found in /opt/"
  exit 1
fi

echo "=== Ghidra Headless Decompilation ==="
echo "libmain:  $LIBMAIN"
echo "output:   $OUT_DIR"
echo "ghidra:   $GHIDRA_DIR"
echo "offsets:  $OFFSETS_CSV"
echo ""

# Verify libmain.so exists and is valid
if [ ! -f "$LIBMAIN" ]; then
  echo "ERROR: libmain.so not found at $LIBMAIN"
  exit 1
fi

if ! file "$LIBMAIN" | grep -q "ELF"; then
  echo "ERROR: libmain.so is not a valid ELF file"
  file "$LIBMAIN"
  exit 1
fi

echo "File info:"
file "$LIBMAIN"
ls -lh "$LIBMAIN"
echo ""

mkdir -p "$OUT_DIR"

# Convert comma-separated offsets to array
IFS=',' read -ra OFFSETS <<< "$OFFSETS_CSV"

# Create Ghidra script to decompile functions
cat > /tmp/decompile_functions.py << 'EOF'
# @category Decompilation
# @brief Decompile specific functions by address

from ghidra.app.decompiler import DecompInterface
from ghidra.util.task import ConsoleTaskMonitor

def decompile_function(addr_str, output_dir):
    """Decompile function at given address and save to file"""
    addr = addr_str
    
    # Get the function at this address
    fm = currentProgram.getFunctionManager()
    func = fm.getFunctionContaining(toAddr(addr))
    
    if func is None:
        print(f"No function found at {addr}")
        return
    
    # Decompile
    decomp = DecompInterface()
    decomp.openProgram(currentProgram)
    results = decomp.decompileFunction(func, 60, ConsoleTaskMonitor())
    
    if results.decompileCompleted():
        c_code = results.getDecompiledFunction().getC()
        
        # Save to file
        filename = f"func_{addr}.c"
        filepath = f"{output_dir}/{filename}"
        
        with open(filepath, 'w') as f:
            f.write(f"// Function at {addr}: {func.getName()}\n")
            f.write(f"// {func.getSignature()}\n\n")
            f.write(c_code)
        
        print(f"Decompiled {addr} -> {filename}")
    else:
        print(f"Decompilation failed for {addr}")

# Get addresses from command line
import sys
args = getScriptArgs()
if len(args) >= 2:
    addr = args[0]
    output_dir = args[1]
    decompile_function(addr, output_dir)
EOF

# Run Ghidra headless for each function
for off in "${OFFSETS[@]}"; do
  off=$(echo "$off" | xargs)  # trim whitespace
  
  echo ">>> Decompiling $off..."
  
  # Run Ghidra headless - let Ghidra auto-detect architecture
  "$GHIDRA_DIR/support/analyzeHeadless" \
    /tmp \
    decompile_project \
    -import "$LIBMAIN" \
    -postScript /tmp/decompile_functions.py "$off" "$OUT_DIR" \
    2>&1 | tee "$OUT_DIR/func_${off#0x}.log" || true
  
  if [ -s "$OUT_DIR/func_${off#0x}.c" ]; then
    echo "    OK: func_${off#0x}.c ($(wc -c < "$OUT_DIR/func_${off#0x}.c") bytes)"
  else
    echo "    WARN: func_${off#0x}.c empty, check log"
  fi
done

echo ""
echo "=== Decompilation complete ==="
ls -la "$OUT_DIR"