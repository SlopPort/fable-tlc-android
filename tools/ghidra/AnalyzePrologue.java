// AI-authored bounded analysis in a project-owned database. No target execution.
// @category SlopPort
import ghidra.app.script.GhidraScript;
import ghidra.app.decompiler.DecompInterface;
import ghidra.app.decompiler.DecompileResults;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

public class AnalyzePrologue extends GhidraScript {
 public void run() throws Exception {
  String[] args=getScriptArgs();
  DecompInterface decompiler=new DecompInterface();
  try {
   for(String value:args) {
    Address address=toAddr(value);
    disassemble(address);
    Function function=getFunctionAt(address);
    if(function==null)function=createFunction(address,"SlopPort_"+value.replace("0x",""));
    if(function==null)throw new IllegalStateException("Could not create function at "+value);
   }
   if(!decompiler.openProgram(currentProgram))throw new IllegalStateException(decompiler.getLastMessage());
   for(String value:args) {
    Function function=getFunctionAt(toAddr(value));
    DecompileResults result=decompiler.decompileFunction(function,30,monitor);
    if(!result.decompileCompleted())throw new IllegalStateException(result.getErrorMessage());
    println("SLOPPORT_FUNCTION "+value+" "+function.getBody().getNumAddresses());
    println(result.getDecompiledFunction().getC());
   }
  } finally {decompiler.dispose();}
 }
}
