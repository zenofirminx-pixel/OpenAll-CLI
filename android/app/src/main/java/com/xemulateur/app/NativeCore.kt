package com.xemulateur.app
object NativeCore{init{System.loadLibrary("xemulateur")};external fun loadGame(path:String):Boolean;external fun start();external fun pause()}
