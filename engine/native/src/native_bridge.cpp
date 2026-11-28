#include <jni.h>
#include <android/log.h>
#include <GLES3/gl3.h>
#include <cmath>
#include <algorithm>

#define LOGI(...) __android_log_print(ANDROID_LOG_INFO,"Advaken",__VA_ARGS__)
static GLuint program=0, vao=0, vbo=0;
static GLint colorLoc=-1;
static int width=1,height=1;
static float playerX=0.0f,playerY=-0.72f,velY=0.0f;
static bool left=false,right=false,jump=false;
static float lastTime=0.0f;
static const char* VS="#version 300 es\nlayout(location=0) in vec2 aPos; uniform vec2 uOffset; uniform vec2 uScale; void main(){gl_Position=vec4(aPos*uScale+uOffset,0.0,1.0);}";
static const char* FS="#version 300 es\nprecision mediump float; uniform vec4 uColor; out vec4 frag; void main(){frag=uColor;}";
static GLuint compile(GLenum type,const char* src){GLuint s=glCreateShader(type);glShaderSource(s,1,&src,nullptr);glCompileShader(s);GLint ok=0;glGetShaderiv(s,GL_COMPILE_STATUS,&ok);if(!ok){char log[1024];glGetShaderInfoLog(s,1024,nullptr,log);LOGI("shader compile: %s",log);}return s;}
static void init(){
 GLuint vs=compile(GL_VERTEX_SHADER,VS),fs=compile(GL_FRAGMENT_SHADER,FS);
 program=glCreateProgram();glAttachShader(program,vs);glAttachShader(program,fs);glLinkProgram(program);
 GLint ok=0;glGetProgramiv(program,GL_LINK_STATUS,&ok);if(!ok){char log[1024];glGetProgramInfoLog(program,1024,nullptr,log);LOGI("shader link: %s",log);}
 glDeleteShader(vs);glDeleteShader(fs);
 colorLoc=glGetUniformLocation(program,"uColor");
 float verts[]={-1,-1,1,-1,1,1,-1,-1,1,1,-1,1};
 glGenVertexArrays(1,&vao);glGenBuffers(1,&vbo);glBindVertexArray(vao);glBindBuffer(GL_ARRAY_BUFFER,vbo);glBufferData(GL_ARRAY_BUFFER,sizeof(verts),verts,GL_STATIC_DRAW);glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);glEnableVertexAttribArray(0);
}
static void rect(float x,float y,float w,float h,float r,float g,float b,float a=1){
 glUseProgram(program);glUniform2f(glGetUniformLocation(program,"uOffset"),x,y);glUniform2f(glGetUniformLocation(program,"uScale"),w,h);glUniform4f(colorLoc,r,g,b,a);glBindVertexArray(vao);glDrawArrays(GL_TRIANGLES,0,6);
}
static void reset(){playerX=0;playerY=-0.72f;velY=0;}
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeSurfaceCreated(JNIEnv*,jobject){init();glClearColor(0.055f,0.075f,0.12f,1.f);reset();}
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeResize(JNIEnv*,jobject,jint w,jint h){width=w;height=h;glViewport(0,0,w,h);}
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeTouch(JNIEnv*,jobject,jint zone,jint pressed){if(zone==0)left=pressed!=0;else if(zone==1)right=pressed!=0;else if(zone==2&&pressed){if(std::abs(playerY+0.72f)<0.03f||playerY< -0.72f)velY=2.15f;}else if(zone==3&&pressed)reset();}
extern "C" JNIEXPORT void JNICALL Java_app_advaken_runtime_NativeEngine_nativeFrame(JNIEnv*,jobject){
 glClear(GL_COLOR_BUFFER_BIT);if(!program)return;
 float dt=1.0f/60.0f;
 if(left)playerX-=1.45f*dt;if(right)playerX+=1.45f*dt;playerX=std::max(-0.92f,std::min(0.92f,playerX));
 float previousY=playerY;velY-=3.4f*dt;playerY+=velY*dt;
 if(velY<=0.0f){const float platforms[][3]={{-0.55f,-0.28f,0.22f},{0.38f,0.05f,0.25f},{-0.10f,0.35f,0.32f}};for(const auto&p:platforms){float top=p[1]+0.035f+0.10f;if(previousY>=top&&playerY<=top&&std::abs(playerX-p[0])<p[2]+0.07f){playerY=top;velY=0;}}}
 if(playerY< -0.72f){playerY=-0.72f;velY=0;}
 // Background grid
 for(int i=0;i<11;i++){float x=-1.0f+i*0.2f;rect(x,-0.02f,0.002f,0.98f,0.12f,0.17f,0.24f);}
 for(int i=0;i<9;i++){float y=-0.8f+i*0.2f;rect(0,y,1.0f,0.002f,0.12f,0.17f,0.24f);}
 // Demo platforms
 rect(-0.55f,-0.28f,0.22f,0.035f,0.22f,0.62f,0.75f);
 rect(0.38f,0.05f,0.25f,0.035f,0.22f,0.62f,0.75f);
 rect(-0.10f,0.35f,0.32f,0.035f,0.22f,0.62f,0.75f);
 rect(0,-0.89f,1.0f,0.10f,0.22f,0.29f,0.38f);
 // Player + subtle accent
 rect(playerX,playerY,0.075f,0.10f,0.28f,0.75f,1.0f);
 rect(playerX,playerY+0.055f,0.035f,0.012f,0.85f,0.94f,1.0f);
}
