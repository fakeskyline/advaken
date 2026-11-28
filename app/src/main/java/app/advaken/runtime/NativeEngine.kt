package app.advaken.runtime
object NativeEngine {
 init { System.loadLibrary("advaken") }
 external fun nativeSurfaceCreated()
 external fun nativeResize(width:Int,height:Int)
 external fun nativeFrame()
 external fun nativeTouch(zone:Int,pressed:Int)
}
