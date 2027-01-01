package com.afterline.game

internal object NativeBridge {
    init { System.loadLibrary("afterline") }
    external fun nativeInit(width: Int, height: Int)
    external fun nativeSetAtlas(pixels: IntArray, width: Int, height: Int)
    external fun nativeResize(width: Int, height: Int)
    external fun nativeRender(deltaSeconds: Float)
    external fun nativeShutdown()
    external fun nativeTouch(action: Int, x: Float, y: Float)
    external fun nativeAttack()
    external fun nativeSetSprint(sprint: Boolean)
    external fun nativeReset()
    external fun nativeState(): String
}
