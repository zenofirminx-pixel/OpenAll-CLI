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
@Composable fun ImportGameScreen(){Column(Modifier.fillMaxSize().background(Bg).padding(20.dp),verticalArrangement=Arrangement.spacedBy(16.dp)){TopBar();Text("Importer un jeu",color=Color.White,fontSize=26.sp,fontWeight=FontWeight.Bold);Box(Modifier.fillMaxWidth().height(220.dp).clip(RoundedCornerShape(20.dp)).background(CardBg).border(2.dp,Violet,RoundedCornerShape(20.dp)),contentAlignment=Alignment.Center){Column(horizontalAlignment=Alignment.CenterHorizontally){Text("📁",fontSize=54.sp);Text("Choisir un dossier",color=Color.White);Text("ISO • CSO • PBP",color=Blue)}};XButton("Scanner le dossier");SettingRow("Dossier PSP","/PSP/GAME")}}
