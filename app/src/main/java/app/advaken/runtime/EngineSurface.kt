package app.advaken.runtime
import android.content.Context
import android.opengl.GLSurfaceView
import android.util.AttributeSet
class EngineSurface(context:Context,attrs:AttributeSet?=null):GLSurfaceView(context,attrs){init{setEGLContextClientVersion(3);setRenderer(object:Renderer{override fun onSurfaceCreated(gl:javax.microedition.khronos.opengles.GL10?,config:javax.microedition.khronos.egl.EGLConfig?)=NativeEngine.nativeSurfaceCreated();override fun onSurfaceChanged(gl:javax.microedition.khronos.opengles.GL10?,width:Int,height:Int)=NativeEngine.nativeResize(width,height);override fun onDrawFrame(gl:javax.microedition.khronos.opengles.GL10?)=NativeEngine.nativeFrame()});renderMode=RENDERMODE_CONTINUOUSLY}}