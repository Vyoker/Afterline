package com.afterline.game

import android.app.Activity
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.os.Bundle
import android.os.Handler
import android.os.Looper
import android.view.Gravity
import android.view.View
import android.widget.Button
import android.widget.FrameLayout
import android.widget.LinearLayout
import android.widget.TextView

class MainActivity : Activity() {
    private lateinit var gameView: GameView
    private lateinit var statusView: TextView
    private lateinit var messageView: TextView
    private var sprintOn = false
    private val handler = Handler(Looper.getMainLooper())
    private val ticker = object : Runnable {
        override fun run() {
            refreshHud()
            handler.postDelayed(this, 200L)
        }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        gameView = GameView(this)

        val root = FrameLayout(this)
        root.addView(gameView, FrameLayout.LayoutParams(-1, -1))

        statusView = TextView(this).apply {
            setTextColor(Color.WHITE)
            textSize = 13f
            typeface = Typeface.MONOSPACE
            setPadding(28, 18, 28, 18)
            background = panelBackground()
        }
        root.addView(statusView, FrameLayout.LayoutParams(-2, -2, Gravity.TOP or Gravity.START).apply {
            leftMargin = 24; topMargin = 24
        })

        val title = TextView(this).apply {
            text = "AFTERLINE  v0.2.0"
            setTextColor(Color.WHITE)
            textSize = 17f
            typeface = Typeface.create(Typeface.DEFAULT, Typeface.BOLD)
            setShadowLayer(6f, 0f, 2f, Color.BLACK)
        }
        root.addView(title, FrameLayout.LayoutParams(-2, -2, Gravity.TOP or Gravity.CENTER_HORIZONTAL).apply {
            topMargin = 22
        })

        messageView = TextView(this).apply {
            setTextColor(Color.rgb(255, 225, 160))
            textSize = 15f
            gravity = Gravity.CENTER
            setPadding(36, 14, 36, 14)
            background = panelBackground()
            visibility = View.GONE
        }
        root.addView(messageView, FrameLayout.LayoutParams(-2, -2, Gravity.BOTTOM or Gravity.CENTER_HORIZONTAL).apply {
            bottomMargin = 36
        })

        val buttons = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
        }
        val restart = gameButton("ULANG") { NativeBridge.nativeReset() }
        val sprint = gameButton("LARI") {
            sprintOn = !sprintOn
            NativeBridge.nativeSetSprint(sprintOn)
            (it as Button).text = if (sprintOn) "LARI: ON" else "LARI"
        }
        val attack = gameButton("SERANG") { NativeBridge.nativeAttack() }
        buttons.addView(restart)
        buttons.addView(sprint)
        buttons.addView(attack)
        root.addView(buttons, FrameLayout.LayoutParams(-2, -2, Gravity.BOTTOM or Gravity.END).apply {
            rightMargin = 24; bottomMargin = 28
        })

        val hint = TextView(this).apply {
            text = "Geser sisi kiri: bergerak"
            setTextColor(Color.argb(200, 255, 255, 255))
            textSize = 12f
            setShadowLayer(5f, 0f, 2f, Color.BLACK)
        }
        root.addView(hint, FrameLayout.LayoutParams(-2, -2, Gravity.BOTTOM or Gravity.START).apply {
            leftMargin = 28; bottomMargin = 30
        })

        setContentView(root)
        refreshHud()
    }

    private fun panelBackground(): GradientDrawable = GradientDrawable().apply {
        setColor(Color.argb(165, 8, 12, 9))
        cornerRadius = 18f
        setStroke(2, Color.argb(120, 255, 255, 255))
    }

    private fun gameButton(label: String, onClick: (View) -> Unit): Button =
        Button(this).apply {
            text = label
            setTextColor(Color.WHITE)
            textSize = 14f
            typeface = Typeface.create(Typeface.DEFAULT, Typeface.BOLD)
            background = GradientDrawable().apply {
                setColor(Color.argb(185, 24, 34, 24))
                cornerRadius = 42f
                setStroke(2, Color.argb(150, 255, 255, 255))
            }
            setPadding(34, 20, 34, 20)
            layoutParams = LinearLayout.LayoutParams(-2, -2).apply { leftMargin = 16 }
            setOnClickListener(onClick)
        }

    private fun bar(value: Int): String {
        val filled = (value.coerceIn(0, 100) / 10)
        return "█".repeat(filled) + "░".repeat(10 - filled)
    }

    private fun refreshHud() {
        val parts = NativeBridge.nativeState().split("|")
        if (parts.size < 9) return
        val hp = parts[0].toIntOrNull() ?: 0
        val hunger = parts[1].toIntOrNull() ?: 0
        val thirst = parts[2].toIntOrNull() ?: 0
        val fatigue = parts[3].toIntOrNull() ?: 0
        statusView.text = buildString {
            append("VYOKER  Lv.1  Mekanik\n")
            append("HP     ${bar(hp)} $hp\n")
            append("Lapar  ${bar(hunger)} $hunger%\n")
            append("Haus   ${bar(thirst)} $thirst%\n")
            append("Lelah  ${bar(fatigue)} $fatigue%\n")
            append("Kampung  ${parts[6]}  Infected: ${parts[4]}  Tumbang: ${parts[5]}")
        }
        val message = parts[8]
        if (message.isBlank()) {
            messageView.visibility = View.GONE
        } else {
            messageView.text = message
            messageView.visibility = View.VISIBLE
        }
    }

    override fun onResume() {
        super.onResume()
        if (::gameView.isInitialized) gameView.onResume()
        handler.post(ticker)
    }

    override fun onPause() {
        handler.removeCallbacks(ticker)
        if (::gameView.isInitialized) gameView.onPause()
        super.onPause()
    }
}
