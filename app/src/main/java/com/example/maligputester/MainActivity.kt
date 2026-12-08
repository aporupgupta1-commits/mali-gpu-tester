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
            text = "Android Vulkan Loader দিয়ে GPU শনাক্ত ও Compute পরীক্ষা করুন।"
            textSize = 16f
            setPadding(0, 18, 0, 20)
        }

        val detectButton = Button(this).apply {
            text = "GPU শনাক্ত করুন"
            setOnClickListener {
                resultView.text = "পরীক্ষা চলছে..."
                resultView.text = NativeVulkan.getGpuInfo()
            }
        }

        val computeButton = Button(this).apply {
            text = "Vulkan Compute Test চালান"
            setOnClickListener {
                resultView.text = "GPU compute পরীক্ষা চলছে..."
                resultView.text = NativeVulkan.runComputeTest()
            }
        }

        resultView = TextView(this).apply {
            text = "পরীক্ষা শুরু করতে একটি বোতামে চাপ দিন।"
            textSize = 15f
            setPadding(0, 22, 0, 10)
            typeface = Typeface.MONOSPACE
        }

        root.addView(title)
        root.addView(intro)
        root.addView(detectButton)
        root.addView(computeButton)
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
    external fun runComputeTest(): String
}
