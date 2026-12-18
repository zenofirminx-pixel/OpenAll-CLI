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
@Composable fun ControlsSettingsScreen(){Column(Modifier.fillMaxSize().background(Bg).padding(20.dp),verticalArrangement=Arrangement.spacedBy(12.dp)){Text("Controles",color=Color.White,fontSize=26.sp,fontWeight=FontWeight.Bold);SettingRow("Opacite boutons","70%");SettingRow("Taille boutons","100%");SettingRow("Manette Bluetooth","Connectee");SettingRow("Vibration","Activee");Box(Modifier.fillMaxWidth().height(200.dp).clip(RoundedCornerShape(20.dp)).background(CardBg),contentAlignment=Alignment.Center){Text("△ ○ ✕ □   ◉",color=Color.White,fontSize=34.sp)};XButton("Deplacer les boutons")}}
