// Ghidra headless post-script: one TSV row per function.
// Columns: address, size, section, name, comma-separated callee addresses.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
import ghidra.program.model.mem.MemoryBlock;
import java.io.PrintWriter;
import java.util.stream.Collectors;

public class ExportFunctions extends GhidraScript {
    @Override
    public void run() throws Exception {
        try (PrintWriter out = new PrintWriter(getScriptArgs()[0], "UTF-8")) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
                MemoryBlock block = currentProgram.getMemory().getBlock(f.getEntryPoint());
                String callees = f.getCalledFunctions(monitor).stream()
                    .map(c -> c.getEntryPoint().toString())
                    .collect(Collectors.joining(","));
                out.println(f.getEntryPoint() + "\t" + f.getBody().getNumAddresses() + "\t"
                    + (block == null ? "?" : block.getName()) + "\t" + f.getName() + "\t" + callees);
            }
        }
    }
}
