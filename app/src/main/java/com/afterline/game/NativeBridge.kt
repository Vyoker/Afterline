package com.afterline.game

internal object NativeBridge {
    init { System.loadLibrary("afterline") }
    external fun nativeInit(width: Int, height: Int)
    external fun nativeResize(width: Int, height: Int)
    external fun nativeRender(deltaSeconds: Float)
    external fun nativeShutdown()
}
