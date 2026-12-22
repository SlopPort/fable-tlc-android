package org.slopport.fable;

import android.app.Activity;
import android.app.AlertDialog;
import android.net.Uri;
import android.opengl.GLES20;
import android.opengl.GLSurfaceView;
import android.os.Bundle;
import android.os.ParcelFileDescriptor;
import android.system.Os;
import android.widget.*;
import java.io.File;
import java.io.IOException;
import java.nio.*;
import java.util.List;
import java.util.concurrent.*;
import javax.microedition.khronos.egl.EGLConfig;
import javax.microedition.khronos.opengles.GL10;

/** Retail texture checkpoint, not a reconstructed game scene. */
public final class TextureActivity extends Activity {
    private final ExecutorService worker=Executors.newSingleThreadExecutor();
    private TextView status;
    private Button select;
    private GLSurfaceView surface;
    private Quad renderer;
    private Uri sourceUri;
    private List<TextureBank.Entry> entries;
    private final RuntimeMetrics metrics=new RuntimeMetrics();
    public org.json.JSONObject metricsSnapshot()throws org.json.JSONException{
        return metrics.snapshot().put("interval_kind","on_demand_draw").put("work_kind","GL_CPU_submission").put("gl_contexts",renderer.contexts).put("gl_uploads",renderer.uploads).put("gl_draws",renderer.completedDraws);
    }
    private void ui(Runnable action){runOnUiThread(()->{if(!isDestroyed())action.run();});}
    private ParcelFileDescriptor open() throws IOException {
        if("file".equals(sourceUri.getScheme()))return ParcelFileDescriptor.open(new File(sourceUri.getPath()),ParcelFileDescriptor.MODE_READ_ONLY);
        ParcelFileDescriptor fd=getContentResolver().openFileDescriptor(sourceUri,"r");
        if(fd==null)throw new IOException("Nie można otworzyć archiwum");return fd;
    }
    private static TextureBank.Source source(final ParcelFileDescriptor fd) {
        return new TextureBank.Source(){
            public long size()throws IOException{try{return Os.fstat(fd.getFileDescriptor()).st_size;}catch(Exception e){throw new IOException("Cannot stat archive",e);}}
            public void read(long offset,byte[] into)throws IOException{
                try{int done=0;while(done<into.length){int n=Os.pread(fd.getFileDescriptor(),into,done,into.length-done,offset+done);if(n<=0)throw new IOException("Truncated archive");done+=n;}}
                catch(Exception e){throw new IOException("Cannot read archive",e);}
            }
        };
    }
    @Override public void onCreate(Bundle saved){
        super.onCreate(saved);sourceUri=getIntent().getData();
        LinearLayout layout=new LinearLayout(this);layout.setOrientation(1);layout.setPadding(12,12,12,12);
        status=new TextView(this);status.setText("Wczytywanie tekstur Fable...\nPodgląd zasobów; rozgrywka jeszcze niedostępna.");layout.addView(status);
        select=new Button(this);select.setText("Wybierz teksturę");select.setEnabled(false);layout.addView(select);
        surface=new GLSurfaceView(this);surface.setEGLContextClientVersion(2);surface.setEGLConfigChooser(8,8,8,8,0,0);surface.setPreserveEGLContextOnPause(false);
        renderer=new Quad(message->ui(()->status.setText(message)),metrics);surface.setRenderer(renderer);surface.setRenderMode(GLSurfaceView.RENDERMODE_WHEN_DIRTY);
        layout.addView(surface,new LinearLayout.LayoutParams(-1,0,1));setContentView(layout);
        select.setOnClickListener(v->{String[] names=new String[entries.size()];for(int i=0;i<names.length;i++)names[i]=entries.get(i).name;new AlertDialog.Builder(this).setTitle("Tekstury z plików Windows").setItems(names,(dialog,index)->load(entries.get(index))).show();});
        if(sourceUri==null){status.setText("Brak archiwum");return;}
        String requested=saved!=null?saved.getString("entry"):getIntent().getStringExtra("entry");
        worker.execute(()->{
            try(ParcelFileDescriptor fd=open()){
                entries=NativeTextureBank.AVAILABLE?NativeTextureBank.index(fd.getFd()):TextureBank.index(source(fd));
                if(entries.isEmpty())throw new IOException("Brak tekstur GBANK");
                TextureBank.Entry chosen=entries.get(0);
                for(TextureBank.Entry e:entries)if(e.name.equals(requested!=null?requested:"FRONTEND_BACKDROP_01")){chosen=e;break;}
                TextureBank.Entry first=chosen;ui(()->{select.setEnabled(true);load(first);});
            }catch(Exception e){ui(()->status.setText("Błąd indeksu: "+e.getMessage()));}
        });
    }
    private String selected;
    private void load(TextureBank.Entry entry){
        selected=entry.name;select.setEnabled(false);status.setText("Wczytywanie: "+entry.name);
        worker.execute(()->{
            long begin=System.nanoTime(),cpu=android.os.Debug.threadCpuTimeNanos();
            try(ParcelFileDescriptor fd=open()){
                TextureBank.Image image=NativeTextureBank.AVAILABLE?NativeTextureBank.load(fd.getFd(),entry,512):TextureBank.load(source(fd),entry,512);
                ByteBuffer rgba=ByteBuffer.allocateDirect(image.rgba.length).order(ByteOrder.nativeOrder());rgba.put(image.rgba).position(0);
                metrics.load(image.bytesRead,image.rgba.length,System.nanoTime()-begin,android.os.Debug.threadCpuTimeNanos()-cpu);
                long millis=(System.nanoTime()-begin)/1000000;
                String label=entry.name+"\n"+image.width+"×"+image.height+" | mip "+image.mip+" | odczyt "+image.bytesRead+" B | wczytanie i dekodowanie "+millis+" ms\n"+(NativeTextureBank.AVAILABLE?"C++ / ":"Java / ")+"OpenGL ES 2 / podgląd tekstury, bez rozgrywki";
                ui(()->{renderer.set(new Pixels(image.width,image.height,(float)entry.frameWidth/entry.frameHeight,(float)entry.frameWidth/entry.width,(float)entry.frameHeight/entry.height,rgba,label));surface.requestRender();status.setText(label);select.setEnabled(true);});
            }catch(Exception e){ui(()->{status.setText("Tekstura niedostępna: "+e.getMessage());select.setEnabled(true);});}
        });
    }
    @Override public void onSaveInstanceState(Bundle state){super.onSaveInstanceState(state);state.putString("entry",selected);}
    @Override public void onPause(){surface.onPause();metrics.pause();super.onPause();}
    @Override public void onResume(){super.onResume();surface.onResume();surface.requestRender();}
    @Override public void onDestroy(){worker.shutdownNow();super.onDestroy();}
    private static final class Pixels {
        final int width,height;final float aspect,uMax,vMax;final ByteBuffer rgba;final String label;
        Pixels(int w,int h,float a,float u,float v,ByteBuffer b,String l){width=w;height=h;aspect=a;uMax=u;vMax=v;rgba=b;label=l;}
    }
    private interface Error {void show(String message);}
    private static final class Quad implements GLSurfaceView.Renderer {
        private final Error error;
        private final FloatBuffer vertices=ByteBuffer.allocateDirect(16*4).order(ByteOrder.nativeOrder()).asFloatBuffer();
        private volatile Pixels pending;
        private Pixels uploaded;
        private volatile int completedDraws;
        private volatile int contexts,uploads;
        private final RuntimeMetrics metrics;
        private int program,texture,position,uv,width=1,height=1;
        Quad(Error error,RuntimeMetrics metrics){this.error=error;this.metrics=metrics;}
        void set(Pixels pixels){pending=pixels;}
        private int shader(int kind,String text){
            int s=GLES20.glCreateShader(kind);GLES20.glShaderSource(s,text);GLES20.glCompileShader(s);int[] ok={0};GLES20.glGetShaderiv(s,GLES20.GL_COMPILE_STATUS,ok,0);
            if(ok[0]==0)throw new IllegalStateException(GLES20.glGetShaderInfoLog(s));return s;
        }
        @Override public void onSurfaceCreated(GL10 unused,EGLConfig config){
            contexts++;
            try{
                int vs=shader(GLES20.GL_VERTEX_SHADER,"attribute vec2 p;attribute vec2 u;varying vec2 v;void main(){v=u;gl_Position=vec4(p,0.0,1.0);}");
                int fs=shader(GLES20.GL_FRAGMENT_SHADER,"precision mediump float;varying vec2 v;uniform sampler2D t;void main(){gl_FragColor=texture2D(t,v);}");
                program=GLES20.glCreateProgram();GLES20.glAttachShader(program,vs);GLES20.glAttachShader(program,fs);GLES20.glLinkProgram(program);GLES20.glDeleteShader(vs);GLES20.glDeleteShader(fs);
                int[] ok={0};GLES20.glGetProgramiv(program,GLES20.GL_LINK_STATUS,ok,0);if(ok[0]==0)throw new IllegalStateException(GLES20.glGetProgramInfoLog(program));
                position=GLES20.glGetAttribLocation(program,"p");uv=GLES20.glGetAttribLocation(program,"u");GLES20.glUseProgram(program);GLES20.glUniform1i(GLES20.glGetUniformLocation(program,"t"),0);
                int[] ids={0};GLES20.glGenTextures(1,ids,0);texture=ids[0];GLES20.glBindTexture(GLES20.GL_TEXTURE_2D,texture);
                GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_MIN_FILTER,GLES20.GL_LINEAR);GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_MAG_FILTER,GLES20.GL_LINEAR);
                GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_WRAP_S,GLES20.GL_CLAMP_TO_EDGE);GLES20.glTexParameteri(GLES20.GL_TEXTURE_2D,GLES20.GL_TEXTURE_WRAP_T,GLES20.GL_CLAMP_TO_EDGE);
                GLES20.glDisable(GLES20.GL_DEPTH_TEST);GLES20.glEnable(GLES20.GL_BLEND);GLES20.glBlendFunc(GLES20.GL_SRC_ALPHA,GLES20.GL_ONE_MINUS_SRC_ALPHA);uploaded=null;
            }catch(Exception e){program=0;error.show("Błąd OpenGL: "+e.getMessage());}
        }
        @Override public void onSurfaceChanged(GL10 unused,int w,int h){width=w;height=h;GLES20.glViewport(0,0,w,h);}
        @Override public void onDrawFrame(GL10 unused){
            long begin=System.nanoTime(),cpu=android.os.Debug.threadCpuTimeNanos();
            GLES20.glClearColor(0.025f,0.025f,0.03f,1);GLES20.glClear(GLES20.GL_COLOR_BUFFER_BIT);
            Pixels image=pending;if(program==0||image==null)return;
            GLES20.glUseProgram(program);GLES20.glActiveTexture(GLES20.GL_TEXTURE0);GLES20.glBindTexture(GLES20.GL_TEXTURE_2D,texture);
            if(uploaded!=image){image.rgba.position(0);GLES20.glTexImage2D(GLES20.GL_TEXTURE_2D,0,GLES20.GL_RGBA,image.width,image.height,0,GLES20.GL_RGBA,GLES20.GL_UNSIGNED_BYTE,image.rgba);uploaded=image;
                int failure=GLES20.glGetError();if(failure!=GLES20.GL_NO_ERROR){error.show("Błąd wysyłania tekstury GL: "+failure);return;}uploads++;}
            float screen=(float)width/Math.max(1,height),x=1,y=1;if(screen>image.aspect)x=image.aspect/screen;else y=screen/image.aspect;
            vertices.position(0);vertices.put(-x).put(-y).put(0).put(image.vMax);vertices.put(x).put(-y).put(image.uMax).put(image.vMax);vertices.put(-x).put(y).put(0).put(0);vertices.put(x).put(y).put(image.uMax).put(0);
            vertices.position(0);GLES20.glVertexAttribPointer(position,2,GLES20.GL_FLOAT,false,16,vertices);GLES20.glEnableVertexAttribArray(position);
            vertices.position(2);GLES20.glVertexAttribPointer(uv,2,GLES20.GL_FLOAT,false,16,vertices);GLES20.glEnableVertexAttribArray(uv);GLES20.glDrawArrays(GLES20.GL_TRIANGLE_STRIP,0,4);
            int failure=GLES20.glGetError();
            if(failure==GLES20.GL_NO_ERROR){completedDraws++;metrics.frame(begin,System.nanoTime()-begin,android.os.Debug.threadCpuTimeNanos()-cpu);}else error.show("Błąd rysowania GL: "+failure);
        }
    }
}
