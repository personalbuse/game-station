// @category GameStation
import ghidra.app.script.GhidraScript;
public class StationAnalyzers extends GhidraScript {
    public void run() throws Exception {
        for (var e : getCurrentAnalysisOptionsAndValues(currentProgram).entrySet()) 
            if (e.getValue().equals("true") || e.getValue().equals("false"))
                println("OPTION: " + e.getKey() + " = " + e.getValue());
    }
}
