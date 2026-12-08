package com.example.maligputester

import android.app.Activity
import android.os.Bundle
import android.graphics.Typeface
import android.view.Gravity
import android.widget.Button
import android.widget.LinearLayout
import android.widget.ScrollView
import android.widget.TextView

class MainActivity : Activity() {
    private lateinit var resultView: TextView

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)

        val root = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(28, 36, 28, 28)
            gravity = Gravity.TOP
        }

        val title = TextView(this).apply {
            text = "Mali GPU Tester"
            textSize = 26f
            typeface = Typeface.DEFAULT_BOLD
        }

        val intro = TextView(this).apply {
            text = "এই অ্যাপ Android-এর নিজস্ব Vulkan Loader দিয়ে ফোনের GPU শনাক্ত করবে।"
            textSize = 16f
            setPadding(0, 18, 0, 20)
        }

        val button = Button(this).apply {
            text = "GPU পরীক্ষা শুরু করুন"
            setOnClickListener {
                resultView.text = "পরীক্ষা চলছে..."
                resultView.text = NativeVulkan.getGpuInfo()
            }
        }

        resultView = TextView(this).apply {
            text = "পরীক্ষা শুরু করতে উপরের বোতামে চাপ দিন।"
            textSize = 15f
            setPadding(0, 22, 0, 10)
            typeface = Typeface.MONOSPACE
        }

        root.addView(title)
        root.addView(intro)
        root.addView(button)
        root.addView(resultView)

        val scroll = ScrollView(this)
        scroll.addView(root)
        setContentView(scroll)
    }
}

object NativeVulkan {
    init {
        System.loadLibrary("gpucheck")
    }

    external fun getGpuInfo(): String
}
