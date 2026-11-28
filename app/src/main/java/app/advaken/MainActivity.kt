package app.advaken
import android.app.Activity
import android.os.Bundle
import app.advaken.runtime.EngineSurface
class MainActivity:Activity(){private lateinit var surface:EngineSurface;override fun onCreate(savedInstanceState:Bundle?){super.onCreate(savedInstanceState);surface=EngineSurface(this);setContentView(surface)};override fun onResume(){super.onResume();if(::surface.isInitialized)surface.onResume()};override fun onPause(){if(::surface.isInitialized)surface.onPause();super.onPause()}}