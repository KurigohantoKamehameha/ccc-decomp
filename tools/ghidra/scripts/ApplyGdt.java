import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.function.ApplyFunctionDataTypesCmd;
import ghidra.program.model.data.DataTypeManager;
import ghidra.program.model.data.FileDataTypeManager;
import ghidra.program.model.symbol.SourceType;
import java.io.File;
import java.util.*;

public class ApplyGdt extends GhidraScript {
    @Override
    public void run() throws Exception {
        File f = new File(getScriptArgs()[0]);
        if (!f.exists()) { println("ApplyGdt: no archive at " + f); return; }
        FileDataTypeManager dtm = FileDataTypeManager.openFileArchive(f, false);
        try {
            List<DataTypeManager> list = new ArrayList<>();
            list.add(dtm);
            ApplyFunctionDataTypesCmd cmd = new ApplyFunctionDataTypesCmd(list, currentProgram.getMemory(), SourceType.IMPORTED, false, false);
            boolean ok = cmd.applyTo(currentProgram, monitor);
            println("ApplyGdt: " + (ok ? "applied " : "failed ") + f.getName() + " (" + dtm.getDataTypeCount(true) + " types)");
        } finally {
            dtm.close();
        }
    }
}
