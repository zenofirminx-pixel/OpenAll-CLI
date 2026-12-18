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
@Composable fun SplashScreen(){Box(Modifier.fillMaxSize().background(Bg),contentAlignment=Alignment.Center){Column(horizontalAlignment=Alignment.CenterHorizontally){XLogo(110);Spacer(Modifier.height(20.dp));Text("X EMULATEUR",color=Color.White,fontSize=32.sp,fontWeight=FontWeight.Bold,letterSpacing=4.sp);Text("PSP ULTRA - VULKAN - 4K",color=Blue);Spacer(Modifier.height(30.dp));CircularProgressIndicator(color=Violet)}}}
