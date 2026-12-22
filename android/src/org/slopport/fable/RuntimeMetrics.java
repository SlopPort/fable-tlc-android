package org.slopport.fable;
import android.os.Debug;
import android.os.Process;
import org.json.*;
import java.io.*;
import java.util.Arrays;

/** Bounded samples; snapshots are explicit, never collected on every frame. */
public final class RuntimeMetrics {
 private final long[] intervals=new long[256],work=new long[256];
 private long intervalCount,workCount;
 private long frames,lastFrame,wallWork,cpuWork,payloadBytes,rgbaBytes,loads,loadWall,loadCpu;
 private final long started=System.nanoTime(),cpuStarted=Process.getElapsedCpuTime();
 public synchronized void frame(long time,long duration,long cpu){
  if(lastFrame!=0&&time>lastFrame){intervals[(int)(intervalCount++%256)]=time-lastFrame;}
  lastFrame=time;work[(int)(workCount++%256)]=duration;frames++;wallWork+=duration;cpuWork+=cpu;
 }
 public synchronized void pause(){lastFrame=0;}
 public synchronized void load(long bytes,long rgba,long wall,long cpu){payloadBytes+=bytes;rgbaBytes+=rgba;loads++;loadWall+=wall;loadCpu+=cpu;}
 private JSONObject distribution(long[] ring,long count)throws JSONException{
  int n=(int)Math.min(count,256);long[] sorted=Arrays.copyOf(ring,n);Arrays.sort(sorted);
  JSONObject result=new JSONObject().put("samples",n);
  if(n>0){result.put("median_ms",sorted[(n-1)/2]/1e6).put("p95_ms",sorted[(int)Math.ceil(n*0.95)-1]/1e6).put("p99_ms",sorted[(int)Math.ceil(n*0.99)-1]/1e6);}
  return result;
 }
 private long rssKb(){
  try(BufferedReader in=new BufferedReader(new FileReader("/proc/self/status"))){String line;while((line=in.readLine())!=null)if(line.startsWith("VmRSS:"))return Long.parseLong(line.trim().split("\\s+")[1]);}catch(Exception ignored){}
  return -1;
 }
 public synchronized JSONObject snapshot()throws JSONException{
  long elapsed=System.nanoTime()-started,cpuMillis=Process.getElapsedCpuTime()-cpuStarted;
  Debug.MemoryInfo memory=new Debug.MemoryInfo();Debug.getMemoryInfo(memory);
  Runtime runtime=Runtime.getRuntime();
  return new JSONObject().put("schema",1).put("frames",frames).put("intervals",distribution(intervals,intervalCount)).put("work",distribution(work,workCount))
   .put("work_wall_ns",wallWork).put("work_thread_cpu_ns",cpuWork).put("window_wall_ns",elapsed).put("process_cpu_ms",cpuMillis).put("process_cpu_one_core_percent",elapsed>0?cpuMillis*1e8/elapsed:0)
   .put("pss_kb",memory.getTotalPss()).put("rss_kb",rssKb()).put("java_heap_used_bytes",runtime.totalMemory()-runtime.freeMemory()).put("native_heap_allocated_bytes",Debug.getNativeHeapAllocatedSize())
   .put("texture_loads",loads).put("texture_payload_bytes",payloadBytes).put("decoded_rgba_bytes",rgbaBytes).put("load_wall_ns",loadWall).put("load_thread_cpu_ns",loadCpu);
 }
}
