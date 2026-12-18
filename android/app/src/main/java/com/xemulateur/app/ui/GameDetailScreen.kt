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
@Composable fun GameDetailScreen(){Column(Modifier.fillMaxSize().background(Bg).padding(20.dp),verticalArrangement=Arrangement.spacedBy(14.dp)){Box(Modifier.fillMaxWidth().height(320.dp).clip(RoundedCornerShape(24.dp)).background(Brush.verticalGradient(listOf(Violet,Blue))),contentAlignment=Alignment.Center){Text("PSP",color=Color.White,fontSize=42.sp,fontWeight=FontWeight.Bold)};Text("God of War - Chains of Olympus",color=Color.White,fontSize=24.sp,fontWeight=FontWeight.Bold);Text("Compatibilité élevée • 60 FPS • 1.6 Go",color=Blue);XButton("▶  JOUER");Row(horizontalArrangement=Arrangement.spacedBy(12.dp)){Box(Modifier.weight(1f)){XButton("💾 Sauvegardes")};Box(Modifier.weight(1f)){XButton("⚙ Graphiques")}}}}
