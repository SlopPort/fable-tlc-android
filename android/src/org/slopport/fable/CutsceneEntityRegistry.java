package org.slopport.fable;
import java.util.*;

/** Managed script wrappers retained by explicit leases. Registry refresh first
 * releases entries with no external owners, then updates remaining pose caches.
 * Host callbacks must not mutate this registry while an operation is running.
 */
public final class CutsceneEntityRegistry<K> {
 /** Factory initializes the binding/pose; a cache hit only refreshes metadata. */
 public interface Factory<K> {CutsceneEntityState create(K key);void discard(K key,CutsceneEntityState state);}
 private static final class Entry {final CutsceneEntityState state;int leases;Entry(CutsceneEntityState state){this.state=state;}}
 private final Factory<K> factory;private final LinkedHashMap<K,Entry> entries=new LinkedHashMap<>();private boolean operating;
 public CutsceneEntityRegistry(Factory<K> factory){if(factory==null)throw new IllegalArgumentException("Missing wrapper factory");this.factory=factory;}
 public final class Lease implements AutoCloseable {
  private Entry entry;private Lease(Entry entry){this.entry=entry;}
  public CutsceneEntityState state(){synchronized(CutsceneEntityRegistry.this){if(entry==null)throw new IllegalStateException("Closed wrapper lease");return entry.state;}}
  @Override public void close(){synchronized(CutsceneEntityRegistry.this){if(operating)throw new IllegalStateException("Registry callback mutation");if(entry!=null){--entry.leases;entry=null;}}}
 }
 public synchronized Lease acquire(K key){
  if(operating)throw new IllegalStateException("Reentrant wrapper registry");if(key==null)throw new IllegalArgumentException("Missing wrapper identity");operating=true;
  try{
   Entry entry=entries.get(key);
   if(entry==null){if(entries.size()>=4096)throw new IllegalStateException("Wrapper registry capacity");CutsceneEntityState state=factory.create(key);if(state==null)throw new IllegalStateException("Missing created wrapper");entry=new Entry(state);entries.put(key,entry);}
   else entry.state.refreshMetadataOnly();
   if(entry.leases==Integer.MAX_VALUE)throw new IllegalStateException("Wrapper lease count limit");++entry.leases;return new Lease(entry);
  }finally{operating=false;}
 }
 public synchronized int size(){return entries.size();}
 public synchronized void refresh(){
  if(operating)throw new IllegalStateException("Reentrant wrapper registry");operating=true;
  try{
   Iterator<Map.Entry<K,Entry>> iterator=entries.entrySet().iterator();while(iterator.hasNext()){Map.Entry<K,Entry> item=iterator.next();if(item.getValue().leases==0){iterator.remove();factory.discard(item.getKey(),item.getValue().state);}}
   for(Entry entry:entries.values())entry.state.refresh();
  }finally{operating=false;}
 }
}
