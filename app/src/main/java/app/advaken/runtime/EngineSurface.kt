package app.advaken.runtime
import android.content.Context
import android.opengl.GLSurfaceView
import android.util.AttributeSet
import android.view.MotionEvent
class EngineSurface(context:Context,attrs:AttributeSet?=null):GLSurfaceView(context,attrs){
 init {
  setEGLContextClientVersion(3)
  setRenderer(object:Renderer{
   override fun onSurfaceCreated(gl:javax.microedition.khronos.opengles.GL10?,config:javax.microedition.khronos.egl.EGLConfig?)=NativeEngine.nativeSurfaceCreated()
   override fun onSurfaceChanged(gl:javax.microedition.khronos.opengles.GL10?,width:Int,height:Int)=NativeEngine.nativeResize(width,height)
   override fun onDrawFrame(gl:javax.microedition.khronos.opengles.GL10?)=NativeEngine.nativeFrame()
  })
  renderMode=RENDERMODE_CONTINUOUSLY
 }
 override fun onTouchEvent(event:MotionEvent):Boolean {
  val x=event.x/width.coerceAtLeast(1).toFloat()
  val y=event.y/height.coerceAtLeast(1).toFloat()
  when(event.actionMasked){
   MotionEvent.ACTION_DOWN,MotionEvent.ACTION_POINTER_DOWN->{
    val zone=when { x<0.28f->0; x<0.52f->1; y<0.16f&&x>0.82f->3; else->2 }
    queueEvent { NativeEngine.nativeTouch(zone,1) }
    return true
   }
   MotionEvent.ACTION_UP,MotionEvent.ACTION_POINTER_UP,MotionEvent.ACTION_CANCEL->{
    queueEvent { NativeEngine.nativeTouch(0,0);NativeEngine.nativeTouch(1,0);NativeEngine.nativeTouch(2,0) }
    return true
   }
  }
  return true
 }
}
