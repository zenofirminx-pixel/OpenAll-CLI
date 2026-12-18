package com.xemulateur.app.ui
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.shape.*
import androidx.compose.material3.*
import androidx.compose.runtime.Composable
import androidx.compose.ui.*
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.*
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.*
@Composable fun InGameScreen(){Box(Modifier.fillMaxSize().background(Color.Black)){Text("JEU PSP PLEIN ECRAN",color=Color.White,modifier=Modifier.align(Alignment.Center));Text("L",color=Color.White,modifier=Modifier.align(Alignment.TopStart).padding(20.dp));Text("R",color=Color.White,modifier=Modifier.align(Alignment.TopEnd).padding(20.dp));Text("◉ Joystick",color=Blue,modifier=Modifier.align(Alignment.BottomStart).padding(28.dp));Column(Modifier.align(Alignment.CenterEnd).padding(24.dp),horizontalAlignment=Alignment.CenterHorizontally){Text("△",color=Color(0xFF4ADE80),fontSize=36.sp);Row{Text("□  ",color=Color(0xFFF472B6),fontSize=36.sp);Text("○",color=Color(0xFFF87171),fontSize=36.sp)};Text("✕",color=Blue,fontSize=36.sp)};Text("SELECT    START",color=Color.Gray,modifier=Modifier.align(Alignment.BottomCenter).padding(16.dp))}}
