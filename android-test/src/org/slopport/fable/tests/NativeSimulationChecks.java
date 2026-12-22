package org.slopport.fable.tests;
import org.slopport.fable.NativeSimulation;
import org.json.*;
import java.util.Arrays;

final class NativeSimulationChecks {
 private int checks;
 private void require(boolean ok,String name){if(!ok)throw new AssertionError(name);checks++;}
 private void near(double a,double b,double epsilon,String name){require(Math.abs(a-b)<=epsilon,name+": "+a+" vs "+b);}
 private void reject(Runnable action,String name){boolean rejected=false;try{action.run();}catch(IllegalStateException expected){rejected=true;}require(rejected,name);}
 private void valid(double[] state){require(state.length==11,"Snapshot shape");for(double v:state)require(!Double.isNaN(v)&&!Double.isInfinite(v),"Finite snapshot");require(state[4]>=0&&state[4]<1,"Interpolation alpha bounds");require(state[5]>=0&&state[5]<=8,"Bounded work per frame");}
 private double[] schedule(int fps){
  try(NativeSimulation sim=new NativeSimulation()){
   double[] state=null;
   for(int frame=0;frame<=fps*10;frame++){state=sim.frame(frame*1000000000L/fps);valid(state);require(state[6]==0&&state[7]==0,"No time discarded in ordinary frames");}
   require(state[0]==600,"600 ticks after ten seconds at "+fps+" FPS");near(state[1],30,0.001,"Analytic X");near(state[2],-15,0.001,"Analytic Y");near(state[3],7.5,0.001,"Analytic Z");
   return state;
  }
 }
 JSONObject run()throws Exception {
  JSONArray rates=new JSONArray();double[] reference=schedule(60);
  for(int fps:new int[]{30,60,120,144}){
   double[] state=schedule(fps);for(int i=0;i<4;i++)require(Double.doubleToLongBits(state[i])==Double.doubleToLongBits(reference[i]),"Exact state independent of FPS");
   rates.put(new JSONObject().put("fps",fps).put("ticks",state[0]).put("position",new JSONArray(Arrays.copyOfRange(state,1,4))));
  }
  try(NativeSimulation sim=new NativeSimulation()){
   double[] state=sim.frame(0);long time=0;int frame=0;
   while(time<10000000000L){time=Math.min(10000000000L,time+(frame++%3==0?41000000:frame%2==0?9000000:17000000));state=sim.frame(time);valid(state);}
   for(int i=0;i<4;i++)require(state[i]==reference[i],"Jitter preserves exact final state");require(state[6]==0&&state[7]==0,"Jitter does not discard time");
  }
  try(NativeSimulation sim=new NativeSimulation()){
   double[] state=null;for(int n=0;n<=150;n++)state=sim.frame(n*1000000000L/30);
   for(int n=1;n<=300;n++)state=sim.frame(5000000000L+n*1000000000L/60);
   for(int i=0;i<4;i++)require(state[i]==reference[i],"Switching 30 to 60 FPS preserves state");
  }
  try(NativeSimulation sim=new NativeSimulation()){
   require(sim.frame(0)[0]==0,"First timestamp anchors without advancing");require(sim.frame(16666666)[0]==0,"No premature rounded tick");
   double[] state=sim.frame(16666667);require(state[0]==1,"First exact rational tick boundary");
   near(state[8],state[1]*state[4],1e-8,"Interpolated presentation separate from current state");
   require(sim.frame(16666667)[0]==1,"Duplicate timestamp no movement");
   reject(()->sim.frame(16666666),"Backward timestamp rejected");reject(()->sim.frame(-1),"Negative timestamp rejected");
   require(sim.frame(33333334)[0]==2,"Invalid timestamp does not mutate clock");
   sim.resetClock();state=sim.frame(60000000000L);require(state[0]==2&&state[5]==0&&state[6]==0&&state[7]==0,"Pause removes elapsed wall time");
   near(state[8],state[1],0,"Resume interpolation does not jump backwards");
   require(sim.frame(60016666667L)[0]==3,"Resume advances normal fixed step");
  }
  try(NativeSimulation sim=new NativeSimulation()){
   sim.frame(0);double[] state=sim.frame(1000000000L);valid(state);
   require(state[0]==8&&state[5]==8&&state[6]==7&&state[7]==750000000,"Overload caps work and reports discarded time");
   state=sim.frame(1016666667L);require(state[0]==9&&state[5]==1&&state[6]==7,"No accumulating catch-up spiral");
  }
  NativeSimulation closed=new NativeSimulation();closed.close();closed.close();reject(()->closed.frame(0),"Use after close rejected");reject(()->closed.resetClock(),"Reset after close rejected");
  try(NativeSimulation first=new NativeSimulation();NativeSimulation second=new NativeSimulation()){
   first.frame(0);first.frame(100000000);require(second.frame(0)[0]==0,"Independent native sessions");
  }
  return new JSONObject().put("status","pass").put("checks",checks).put("fixed_hz",60).put("duration_seconds",10).put("schedules",rates).put("jitter_match",true).put("switch_match",true).put("pause_checked",true).put("overload_checked",true);
 }
}
