// Ghidra headless post-script: one TSV row per instruction in [start, end).
// Columns: address, length, comma-separated reference and flow targets.
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Instruction;
import ghidra.program.model.symbol.Reference;
import java.io.PrintWriter;
import java.util.LinkedHashSet;

public class ExportRefs extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        Address end = toAddr(args[2]);
        try (PrintWriter out = new PrintWriter(args[0], "UTF-8")) {
            for (Instruction i : currentProgram.getListing().getInstructions(toAddr(args[1]), true)) {
                if (i.getAddress().compareTo(end) >= 0) break;
                LinkedHashSet<String> targets = new LinkedHashSet<>();
                for (Reference r : i.getReferencesFrom())
                    if (r.getToAddress().isMemoryAddress()) targets.add(r.getToAddress().toString());
                for (Address a : i.getFlows()) targets.add(a.toString());
                out.println(i.getAddress() + "\t" + i.getLength() + "\t" + String.join(",", targets));
            }
        }
    }
}
