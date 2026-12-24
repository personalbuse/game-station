// @category GameStation
// Focused disassembly using ELF unwind boundaries. No global auto-analysis.
import java.nio.file.*;
import java.util.*;
import ghidra.app.script.GhidraScript;
import ghidra.app.cmd.disassemble.DisassembleCommand;
import ghidra.app.decompiler.DecompInterface;
import ghidra.program.model.address.*;
import ghidra.program.model.listing.*;
import ghidra.program.model.symbol.SourceType;

public class StationCandidates extends GhidraScript {
    private record Candidate(String id, long start, long end, int priority) {}
    @Override
    public void run() throws Exception {
        Path output = Path.of(getScriptArgs()[1]);
        String mode = getScriptArgs()[2];
        Address base = currentProgram.getImageBase();
        Map<String,Candidate> selected = new LinkedHashMap<>();
        for (String row : Files.readAllLines(Path.of(getScriptArgs()[0]))) {
            if (!row.contains("src/")) continue;
            String[] fields = row.split("\t");
            String source = fields[4];
            int priority;
            if (source.contains("src/device/rdp.rs")) priority = 0;
            else if (source.contains("src/device/")) priority = 1;
            else if (source.contains("src/ui/video.rs") || source.contains("src/ui/audio.rs")
                    || source.contains("src/ui/input.rs") || source.contains("src/ui/storage.rs")) priority = 2;
            else if (mode.equals("all")) priority = 3;
            else continue;
            long start = Long.parseLong(fields[0], 16);
            long end = Long.parseLong(fields[1], 16);
            Candidate previous = selected.get(fields[0]);
            if (previous == null || priority < previous.priority())
                selected.put(fields[0], new Candidate(fields[0],start,end,priority));
        }
        List<Candidate> ordered = new ArrayList<>(selected.values());
        ordered.sort(Comparator.comparingInt(Candidate::priority).thenComparingLong(Candidate::start));
        println("Selected " + ordered.size() + " candidates, image base " + base);
        Path inventory = output.resolve("focused-inventory.tsv");
        Files.writeString(inventory, "rva\tghidra_entry\tend_rva_exclusive\tstatus\n");
        DecompInterface decompiler = new DecompInterface();
        if (!decompiler.openProgram(currentProgram)) throw new Exception("Unable to open decompiler");
        try {
            for (Candidate candidate : ordered) {
                monitor.checkCancelled();
                Address start = base.add(candidate.start());
                Address end = base.add(candidate.end()-1);
                String status = "error";
                try {
                    AddressSet body = new AddressSet(start,end);
                    new DisassembleCommand(start,body,true).applyTo(currentProgram,monitor);
                    Function f = getFunctionAt(start);
                    if (f == null) {
                        f = currentProgram.getFunctionManager().createFunction(null,start,body,SourceType.DEFAULT);
                    }
                    StringBuilder asm = new StringBuilder();
                    var instructions = currentProgram.getListing().getInstructions(body,true);
                    while (instructions.hasNext()) {
                        var instruction = instructions.next();
                        asm.append(instruction.getAddress()).append("\t").append(instruction).append("\n");
                    }
                    Files.writeString(output.resolve(candidate.id()+".asm"),asm);
                    decompiler.flushCache();
                    var result = decompiler.decompileFunction(f,7,monitor);
                    if (result.decompileCompleted() && result.getDecompiledFunction()!=null) {
                        Files.writeString(output.resolve(candidate.id()+".c"), result.getDecompiledFunction().getC());
                        status = "decompiled";
                    } else {
                        status="failed " + result.getErrorMessage().replaceAll("[\\r\\n\\t]", " ");
                    }
                } catch (Exception ex) {
                    status = "exception " + ex.toString().replaceAll("[\\r\\n\\t]", " ");
                }
                Files.writeString(inventory, candidate.id()+"\t"+start+"\t"
                    + Long.toHexString(candidate.end())+"\t"+status+"\n", StandardOpenOption.APPEND);
                println(candidate.id()+" "+status);
            }
        } finally { decompiler.dispose(); }
    }
}
