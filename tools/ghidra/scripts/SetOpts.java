import ghidra.app.script.GhidraScript;
public class SetOpts extends GhidraScript {
    @Override
    public void run() throws Exception {
        setAnalysisOption(currentProgram, "Decompiler Parameter ID", "true");
        println("SetOpts: Decompiler Parameter ID on");
    }
}
