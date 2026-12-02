// Decompiles every function and writes OUT/c/<name>.c plus OUT/sigs.txt (name, param count, signature).
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.*;
import ghidra.program.model.listing.*;
import java.io.*;
import java.nio.file.*;

public class ExportDecomp extends GhidraScript {
    @Override
    public void run() throws Exception {
        String out = getScriptArgs().length > 0 ? getScriptArgs()[0] : "ghidra_out";
        Files.createDirectories(Paths.get(out, "c"));
        DecompInterface d = new DecompInterface();
        d.openProgram(currentProgram);
        PrintWriter sigs = new PrintWriter(new FileWriter(out + "/sigs.txt"));
        int n = 0, ok = 0;
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) {
            if (monitor.isCancelled()) break;
            n++;
            DecompileResults r = d.decompileFunction(f, 60, monitor);
            Function hf = f;
            sigs.println(f.getName() + "\t" + f.getEntryPoint() + "\t" + f.getParameterCount() + "\t" + f.getSignature().getPrototypeString());
            if (r != null && r.decompileCompleted()) {
                Files.write(Paths.get(out, "c", f.getName() + ".c"), r.getDecompiledFunction().getC().getBytes());
                ok++;
            }
        }
        sigs.close();
        println("ExportDecomp: " + ok + " / " + n + " decompiled");
    }
}
