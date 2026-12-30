package com.afterline.game

import android.app.Activity
import android.os.Bundle

class MainActivity : Activity() {
    private lateinit var gameView: GameView
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        gameView = GameView(this)
        setContentView(gameView)
    }
    override fun onResume() {
        super.onResume()
        if (::gameView.isInitialized) gameView.onResume()
    }
    override fun onPause() {
        if (::gameView.isInitialized) gameView.onPause()
        super.onPause()
    }
}
