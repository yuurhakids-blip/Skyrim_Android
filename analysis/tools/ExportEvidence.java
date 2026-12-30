// Export selected Ghidra decompilations and direct function-entry references.
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.mem.MemoryBlock;
import ghidra.program.model.listing.Function;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.listing.InstructionIterator;
import ghidra.program.model.symbol.Reference;
import java.io.FileWriter;
import java.io.PrintWriter;
import java.nio.ByteBuffer;
import java.nio.ByteOrder;

public class ExportEvidence extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        if (args.length < 2) throw new IllegalArgumentException("usage: output-file address...");
        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        try (PrintWriter out = new PrintWriter(new FileWriter(args[0]))) {
            out.println("IMAGE_BASE " + currentProgram.getImageBase());
            for (int i = 1; i < args.length; i++) {
                Address requested = toAddr(args[i]);
                Address mapped = requested.add(currentProgram.getImageBase().getOffset());
                Function function = getFunctionAt(mapped);
                if (function == null) function = getFunctionContaining(mapped);
                out.println("===== requested " + requested + " mapped " + mapped + " =====");
                MemoryBlock block = currentProgram.getMemory().getBlock(mapped);
                out.println("BLOCK " + (block == null ? "NONE" : block.getName() + " " + block.getStart() + ".." + block.getEnd()));
                byte[] rawBytes = new byte[16];
                int byteCount = block == null ? 0 : currentProgram.getMemory().getBytes(mapped, rawBytes);
                StringBuilder hex = new StringBuilder();
                for (int b = 0; b < byteCount; b++) hex.append(String.format("%02x", rawBytes[b] & 0xff));
                out.println("BYTES " + hex);
                if (block != null && !block.isExecute()) {
                    byte[] table = new byte[256];
                    int tableCount = currentProgram.getMemory().getBytes(mapped, table);
                    ByteBuffer qwords = ByteBuffer.wrap(table).order(ByteOrder.LITTLE_ENDIAN);
                    out.print("DATA_QWORDS");
                    for (int offset = 0; offset + 8 <= tableCount; offset += 8)
                        out.print(" " + String.format("%016x", qwords.getLong(offset)));
                    out.println();
                }
                Instruction instruction = currentProgram.getListing().getInstructionAt(mapped);
                out.println("INSTRUCTION " + (instruction == null ? "NONE" : instruction));
                for (Reference ref : currentProgram.getReferenceManager().getReferencesTo(mapped))
                    out.println("TARGET_XREF " + ref.getFromAddress() + " " + ref.getReferenceType());
                if (function == null) {
                    out.println("NO FUNCTION");
                    continue;
                }
                out.println("ENTRY " + function.getEntryPoint() + "  " + function.getName());
                out.println("SIZE " + function.getBody().getNumAddresses());
                out.println("MIN " + function.getBody().getMinAddress() + " MAX " + function.getBody().getMaxAddress());
                for (Reference ref : currentProgram.getReferenceManager().getReferencesTo(function.getEntryPoint()))
                    out.println("XREF " + ref.getFromAddress() + " " + ref.getReferenceType());
                InstructionIterator instructions = currentProgram.getListing().getInstructions(function.getBody(), true);
                while (instructions.hasNext()) {
                    Instruction ins = instructions.next();
                    if (ins.getFlowType().isCall()) {
                        StringBuilder flows = new StringBuilder();
                        for (Address flow : ins.getFlows()) flows.append(" ").append(flow);
                        out.println("CALL " + ins.getAddress() + " " + ins + flows);
                    }
                }
                DecompileResults result = decompiler.decompileFunction(function, 120, monitor);
                if (result.decompileCompleted() && result.getDecompiledFunction() != null)
                    out.println(result.getDecompiledFunction().getC());
                else
                    out.println("DECOMPILE FAILED: " + result.getErrorMessage());
            }
        } finally {
            decompiler.dispose();
        }
    }
}
