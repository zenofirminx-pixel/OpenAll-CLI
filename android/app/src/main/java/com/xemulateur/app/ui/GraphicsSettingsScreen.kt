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
@Composable fun GraphicsSettingsScreen(){Column(Modifier.fillMaxSize().background(Bg).padding(20.dp),verticalArrangement=Arrangement.spacedBy(12.dp)){Text("Parametres graphiques",color=Color.White,fontSize=26.sp,fontWeight=FontWeight.Bold);SettingRow("Profil","Puissance Max");SettingRow("Backend","Vulkan");SettingRow("Resolution","x4 - 1920x1088");SettingRow("FPS","60");SettingRow("JIT","Active");SettingRow("Cache shader","Active");SettingRow("Filtrage anisotropique","x16");SettingRow("Frameskip","Auto")}}
