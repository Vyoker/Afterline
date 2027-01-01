package com.afterline.game

import android.content.Context
import android.graphics.BitmapFactory
import android.opengl.GLSurfaceView
import android.os.SystemClock
import android.view.MotionEvent
import javax.microedition.khronos.egl.EGLConfig
import javax.microedition.khronos.opengles.GL10

internal class GameView(context: Context) : GLSurfaceView(context) {
    init {
        setEGLContextClientVersion(3)
        setRenderer(GameRenderer(context.applicationContext))
        renderMode = RENDERMODE_CONTINUOUSLY
        preserveEGLContextOnPause = true
    }

    override fun onTouchEvent(event: MotionEvent): Boolean {
        val action = when (event.actionMasked) {
            MotionEvent.ACTION_DOWN, MotionEvent.ACTION_POINTER_DOWN -> 0
            MotionEvent.ACTION_MOVE -> 1
            MotionEvent.ACTION_UP, MotionEvent.ACTION_POINTER_UP,
            MotionEvent.ACTION_CANCEL -> 2
            else -> return super.onTouchEvent(event)
        }
        val index = if (action == 1) 0 else event.actionIndex
        NativeBridge.nativeTouch(action, event.getX(index), event.getY(index))
        return true
    }

    private class GameRenderer(private val appContext: Context) : Renderer {
        private var lastFrameNanos = 0L
        override fun onSurfaceCreated(gl: GL10?, config: EGLConfig?) {
            NativeBridge.nativeInit(0, 0)
            // Muat atlas sprite; bila gagal, engine tetap jalan prosedural.
            try {
                appContext.assets.open("sprites/atlas.png").use { stream ->
                    val bitmap = BitmapFactory.decodeStream(stream)
                    if (bitmap != null) {
                        val pixels = IntArray(bitmap.width * bitmap.height)
                        bitmap.getPixels(pixels, 0, bitmap.width, 0, 0, bitmap.width, bitmap.height)
                        NativeBridge.nativeSetAtlas(pixels, bitmap.width, bitmap.height)
                        bitmap.recycle()
                    }
                }
            } catch (e: Exception) {
                // Atlas tidak tersedia: fallback prosedural di engine.
            }
            lastFrameNanos = SystemClock.elapsedRealtimeNanos()
        }
        override fun onSurfaceChanged(gl: GL10?, width: Int, height: Int) {
            NativeBridge.nativeResize(width, height)
        }
        override fun onDrawFrame(gl: GL10?) {
            val now = SystemClock.elapsedRealtimeNanos()
            val delta = if (lastFrameNanos == 0L) 0f else ((now - lastFrameNanos) / 1_000_000_000f).coerceAtMost(0.1f)
            lastFrameNanos = now
            NativeBridge.nativeRender(delta)
        }
    }
}
