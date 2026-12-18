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
@Composable fun PauseMenuScreen(){Box(Modifier.fillMaxSize().background(Color.Black.copy(alpha=0.85f)),contentAlignment=Alignment.Center){Column(Modifier.width(340.dp).clip(RoundedCornerShape(24.dp)).background(CardBg).padding(24.dp),verticalArrangement=Arrangement.spacedBy(12.dp)){Text("Pause",color=Color.White,fontSize=28.sp,fontWeight=FontWeight.Bold);XButton("▶ Reprendre");XButton("💾 Sauvegarder etat");XButton("📂 Charger etat");XButton("📸 Capture");XButton("⚙ Parametres");XButton("🏠 Bibliotheque")}}}}
