// Applies known prototypes (name<TAB>C prototype per line) as user-defined signatures.
import ghidra.app.script.GhidraScript;
import ghidra.app.util.parser.FunctionSignatureParser;
import ghidra.app.cmd.function.ApplyFunctionSignatureCmd;
import ghidra.program.model.data.FunctionDefinitionDataType;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import java.nio.file.*;
import java.util.*;

public class ApplyProtos extends GhidraScript {
    @Override
    public void run() throws Exception {
        Map<String, Function> byName = new HashMap<>();
        for (Function f : currentProgram.getFunctionManager().getFunctions(true)) byName.put(f.getName(), f);
        FunctionSignatureParser p = new FunctionSignatureParser(currentProgram.getDataTypeManager(), null);
        int ok = 0, bad = 0;
        for (String line : Files.readAllLines(Paths.get(getScriptArgs()[0]))) {
            String[] kv = line.split("\t");
            if (kv.length < 2) continue;
            Function f = byName.get(kv[0]);
            if (f == null) { bad++; continue; }
            try {
                FunctionDefinitionDataType sig = p.parse(f.getSignature(), kv[1]);
                if (new ApplyFunctionSignatureCmd(f.getEntryPoint(), sig, SourceType.USER_DEFINED).applyTo(currentProgram, monitor)) ok++; else bad++;
            } catch (Exception e) { bad++; }
        }
        println("ApplyProtos: " + ok + " applied, " + bad + " failed");
    }
}
