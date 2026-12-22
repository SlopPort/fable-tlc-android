package org.slopport.fable;
import java.util.HashMap;
import java.util.TreeSet;

/** Incoming script resources and RegisterActor names are independent collections.
 * Resource availability belongs to the controller host, never to actor visibility.
 * World matching and controller ownership are supplied by the host.
 */
public final class CutsceneActors<T> {
 public interface Host<T> {T hero();T world(String name);}
 public interface Resource<T> {boolean available();T actor();}
 private final Host<T> host;
 private final HashMap<String,Resource<T>> bindings=new HashMap<>();
 private final TreeSet<String> registered=new TreeSet<>();
 public CutsceneActors(Host<T> host){if(host==null)throw new IllegalArgumentException("Missing actor host");this.host=host;}
 private static String name(String value){
  if(value==null)return "";
  if(value.length()>256)throw new IllegalArgumentException("Actor name limit");
  for(int i=0;i<value.length();i++)if(value.charAt(i)<32||value.charAt(i)>126)throw new IllegalArgumentException("Actor name must be ASCII");
  return value;
 }
 public synchronized void bind(String alias,Resource<T> resource){
  alias=name(alias);if(resource==null)throw new IllegalArgumentException("Missing actor resource");
  if(!bindings.containsKey(alias)&&bindings.size()>=4096)throw new IllegalStateException("Actor binding limit");
  bindings.put(alias,resource);
 }
 public synchronized T resolve(String query){
  query=name(query);if("HERO".equals(query))return host.hero();
  Resource<T> resource=bindings.get(query);
  // The original checks the resource twice before obtaining its actor.
  if(resource!=null&&resource.available()&&resource.available())return resource.actor();
  return host.world(query);
 }
 /** Retains names for RemoveExtras; does not create, rename or bind an actor. */
 public synchronized void registerActor(String query){
  query=name(query);if(query.isEmpty())return;
  if(!registered.contains(query)&&registered.size()>=4096)throw new IllegalStateException("Registered actor limit");
  registered.add(query);
 }
 public synchronized String[] registeredNames(){return registered.toArray(new String[registered.size()]);}
}
