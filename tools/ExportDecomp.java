// Ghidra headless post-script: apply recovered names, then decompile [start, end].
// Args: names.tsv output.c start end
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.label.DemanglerCmd;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.nio.file.Paths;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] args = getScriptArgs();
        for (String line : Files.readAllLines(Paths.get(args[0]))) {
            String[] part = line.split("\t");
            Address at = toAddr(part[0]);
            String name = part[1];
            if (name.startsWith("?")) {
                createLabel(at, name, true, SourceType.IMPORTED);
                new DemanglerCmd(at, name).applyTo(currentProgram, monitor);
            } else {
                String plain = name.replaceFirst("^__imp__?", "imp_").replaceFirst("^[_@]", "")
                                   .replaceFirst("@\\d+$", "");
                Function f = getFunctionAt(at);
                if (f != null) f.setName(plain, SourceType.IMPORTED);
                else createLabel(at, plain, true, SourceType.IMPORTED);
            }
        }
        DecompInterface decompiler = new DecompInterface();
        decompiler.openProgram(currentProgram);
        Address end = toAddr(args[3]);
        int done = 0, failed = 0;
        try (PrintWriter out = new PrintWriter(args[1], "UTF-8")) {
            for (Function f : currentProgram.getFunctionManager().getFunctions(toAddr(args[2]), true)) {
                if (f.getEntryPoint().compareTo(end) > 0) break;
                DecompileResults r = decompiler.decompileFunction(f, 60, monitor);
                out.println("//---- " + f.getEntryPoint());
                if (r.decompileCompleted()) { out.println(r.getDecompiledFunction().getC()); done++; }
                else { out.println("// FAILED: " + r.getErrorMessage()); failed++; }
            }
        }
        println("decompiled " + done + " failed " + failed);
    }
}
