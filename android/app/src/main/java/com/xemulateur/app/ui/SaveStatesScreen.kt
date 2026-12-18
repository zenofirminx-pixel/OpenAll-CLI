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
@Composable fun SaveStatesScreen(){Column(Modifier.fillMaxSize().background(Bg).padding(20.dp),verticalArrangement=Arrangement.spacedBy(12.dp)){Text("Sauvegardes & Cheats",color=Color.White,fontSize=26.sp,fontWeight=FontWeight.Bold);Tabs();SettingRow("Slot 1","18/12/2026 09:30");SettingRow("Slot 2","Vide");SettingRow("Slot 3","Vide");SettingRow("Cheat: Vie infinie","OFF");SettingRow("Cheat: Argent max","OFF")}}
