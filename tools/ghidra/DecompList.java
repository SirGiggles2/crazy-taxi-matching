// Ghidra headless script: name every function from a functions.txt, then decompile chosen ones.
// functions.txt lines: "F <hex addr> <size> <name>" (the shcmatch / ct2-us format).
// Args: <functions.txt> <out dir> <name+name+...|ALL> (+ because Windows batch splits commas)
// Writes <out dir>/<name>.c with Ghidra's pseudo-C for each chosen function.
// Run through tools/ghidra/decomp.py, which sets up the raw SH4 import.
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileOptions;
import ghidra.app.decompiler.DecompileResults;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.address.AddressSet;
import ghidra.program.model.listing.Function;
import ghidra.program.model.symbol.SourceType;
import java.io.File;
import java.io.PrintWriter;
import java.nio.file.Files;
import java.util.*;

public class DecompList extends GhidraScript {
    @Override
    public void run() throws Exception {
        String[] a = getScriptArgs();
        if (a.length < 3) { printerr("args: <functions.txt> <out dir> <names|ALL>"); return; }
        File outDir = new File(a[1]);
        outDir.mkdirs();
        Set<String> want = new HashSet<>(Arrays.asList(a[2].split("[+,]")));
        boolean all = want.contains("ALL");

        // Pass 1: create every listed function with its exact body size and name.
        Map<String, Address> byName = new LinkedHashMap<>();
        int made = 0;
        for (String line : Files.readAllLines(new File(a[0]).toPath())) {
            String[] p = line.trim().split("\\s+");
            if (p.length < 4 || !p[0].equals("F")) continue;
            Address ad = toAddr(Long.parseLong(p[1], 16));
            long size = Long.parseLong(p[2]);
            if (size <= 0) continue;
            disassemble(ad);
            Function f = getFunctionAt(ad);
            if (f == null) {
                AddressSet body = new AddressSet(ad, ad.add(size - 1));
                try {
                    f = currentProgram.getFunctionManager().createFunction(p[3], ad, body, SourceType.USER_DEFINED);
                } catch (Exception e) {
                    f = createFunction(ad, p[3]);
                }
            }
            if (f != null) {
                f.setName(p[3], SourceType.USER_DEFINED);
                made++;
            }
            byName.put(p[3], ad);
        }
        println("functions named: " + made);

        // Pass 2: decompile the chosen ones.
        DecompInterface di = new DecompInterface();
        di.setOptions(new DecompileOptions());
        di.openProgram(currentProgram);
        for (Map.Entry<String, Address> e : byName.entrySet()) {
            if (!all && !want.contains(e.getKey())) continue;
            Function f = getFunctionAt(e.getValue());
            if (f == null) { printerr("no function: " + e.getKey()); continue; }
            DecompileResults r = di.decompileFunction(f, 60, monitor);
            String c = r.decompileCompleted() ? r.getDecompiledFunction().getC() : ("// FAILED: " + r.getErrorMessage());
            try (PrintWriter w = new PrintWriter(new File(outDir, e.getKey() + ".c"), "UTF-8")) {
                w.print("// " + e.getKey() + " @ " + e.getValue() + "\n" + c);
            }
        }
        di.dispose();
    }
}
