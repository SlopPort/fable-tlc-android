// Repair this task's incorrectly aligned exploratory function in the owned DB.
// @category SlopPort
import ghidra.app.script.GhidraScript;
import ghidra.program.model.listing.Function;
public class RepairCameraEntry extends GhidraScript {
 public void run() throws Exception {
  Function exploratory=getFunctionAt(toAddr(0x75c8d0));
  if(exploratory!=null){if(!exploratory.getName().equals("SlopPort_0075C8D0"))throw new IllegalStateException("Unexpected function owner");currentProgram.getFunctionManager().removeFunction(exploratory.getEntryPoint());}
  if(getFunctionAt(toAddr(0x75c670))==null){clearListing(toAddr(0x75c670),toAddr(0x75c93b));disassemble(toAddr(0x75c670));if(createFunction(toAddr(0x75c670),"SlopPort_0075C670")==null)throw new IllegalStateException("Camera entry repair failed");}
  println("SLOPPORT_CAMERA_ENTRY_REPAIRED");
 }
}
