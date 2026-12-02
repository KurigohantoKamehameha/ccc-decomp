// Creates functions (and disassembles them) from funcs.txt lines: "name ADDRHEX".
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.symbol.SourceType;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import java.io.*;
import java.nio.file.*;

public class ImportFuncs extends GhidraScript {
    @Override
    public void run() throws Exception {
        String path = getScriptArgs().length > 0 ? getScriptArgs()[0] : "funcs.txt";
        int n = 0;
        for (String line : Files.readAllLines(Paths.get(path))) {
            String[] p = line.trim().split("\\s+");
            if (p.length < 2) continue;
            Address a = toAddr(Long.parseLong(p[1], 16));
            new DisassembleCommand(a, null, true).applyTo(currentProgram, monitor);
            if (getFunctionAt(a) == null) createFunction(a, p[0]);
            else getFunctionAt(a).setName(p[0], SourceType.USER_DEFINED);
            n++;
        }
        println("ImportFuncs: " + n + " functions");
    }
}
