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
@Composable fun LibraryScreen(){Column(Modifier.fillMaxSize().background(Bg)){TopBar();SearchBar();Tabs();Box(Modifier.weight(1f)){GameGrid()};BottomNav()}}
