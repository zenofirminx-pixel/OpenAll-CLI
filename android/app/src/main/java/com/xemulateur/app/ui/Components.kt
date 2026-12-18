package com.xemulateur.app.ui
import androidx.compose.foundation.*
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.grid.*
import androidx.compose.foundation.shape.*
import androidx.compose.material3.*
import androidx.compose.runtime.Composable
import androidx.compose.ui.*
import androidx.compose.ui.draw.clip
import androidx.compose.ui.graphics.*
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.unit.*
val Bg=Color(0xFF0B0B12);val CardBg=Color(0xFF171724);val Violet=Color(0xFF8B5CF6);val Blue=Color(0xFF38BDF8)
@Composable fun XLogo(size:Int=42){Box(Modifier.size(size.dp).clip(RoundedCornerShape(12.dp)).background(Brush.linearGradient(listOf(Violet,Blue))),contentAlignment=Alignment.Center){Text("X",color=Color.White,fontSize=(size/2).sp,fontWeight=FontWeight.Bold)}}
@Composable fun TopBar(){Row(Modifier.fillMaxWidth().padding(16.dp),verticalAlignment=Alignment.CenterVertically){XLogo();Spacer(Modifier.width(12.dp));Column{Text("X EMULATEUR",color=Color.White,fontWeight=FontWeight.Bold,fontSize=20.sp);Text("PSP - Vulkan - 60 FPS",color=Blue,fontSize=12.sp)};Spacer(Modifier.weight(1f));Text("⚙",color=Color.White,fontSize=24.sp)}}
@Composable fun SearchBar(){Box(Modifier.fillMaxWidth().padding(horizontal=16.dp).clip(RoundedCornerShape(16.dp)).background(CardBg).padding(14.dp)){Text("🔍  Rechercher un jeu PSP...",color=Color.Gray)}}
@Composable fun Tabs(){Row(Modifier.padding(16.dp),horizontalArrangement=Arrangement.spacedBy(10.dp)){listOf("Récents","Favoris","Tous").forEachIndexed{i,t->Box(Modifier.clip(RoundedCornerShape(20.dp)).background(if(i==0)Violet else CardBg).padding(horizontal=16.dp,vertical=8.dp)){Text(t,color=Color.White)}}}}
data class Game(val title:String,val fps:String,val size:String)
val demoGames=listOf(Game("God of War","60 FPS","1.6 Go"),Game("Tekken 6","60 FPS","1.2 Go"),Game("Naruto","30 FPS","900 Mo"),Game("GTA Vice City","30 FPS","1.4 Go"),Game("Dragon Ball","60 FPS","1.1 Go"),Game("FIFA","60 FPS","800 Mo"),Game("Monster Hunter","30 FPS","1.7 Go"),Game("Final Fantasy","30 FPS","1.5 Go"),Game("Racing PSP","60 FPS","700 Mo"))
@Composable fun GameCard(g:Game){Column(Modifier.clip(RoundedCornerShape(16.dp)).background(CardBg).padding(8.dp)){Box(Modifier.fillMaxWidth().aspectRatio(0.75f).clip(RoundedCornerShape(12.dp)).background(Brush.verticalGradient(listOf(Violet,Blue))),contentAlignment=Alignment.Center){Text("PSP",color=Color.White,fontWeight=FontWeight.Bold)};Spacer(Modifier.height(8.dp));Text(g.title,color=Color.White,fontWeight=FontWeight.Bold,maxLines=1);Text(g.fps+" • "+g.size,color=Blue,fontSize=12.sp)}}
@Composable fun GameGrid(){LazyVerticalGrid(columns=GridCells.Fixed(3),contentPadding=PaddingValues(16.dp),horizontalArrangement=Arrangement.spacedBy(12.dp),verticalArrangement=Arrangement.spacedBy(12.dp)){items(demoGames){GameCard(it)}}}
@Composable fun BottomNav(){Row(Modifier.fillMaxWidth().background(CardBg).padding(14.dp),horizontalArrangement=Arrangement.SpaceAround){listOf("🏠 Accueil","🎮 Jeux","💾 Saves","⚙ Paramètres").forEach{Text(it,color=Color.White,fontSize=12.sp)}}}
@Composable fun XButton(t:String){Button(onClick={},modifier=Modifier.fillMaxWidth().height(54.dp),shape=RoundedCornerShape(16.dp),colors=ButtonDefaults.buttonColors(containerColor=Violet)){Text(t,color=Color.White,fontWeight=FontWeight.Bold)}}
@Composable fun SettingRow(t:String,v:String){Row(Modifier.fillMaxWidth().clip(RoundedCornerShape(14.dp)).background(CardBg).padding(16.dp)){Text(t,color=Color.White);Spacer(Modifier.weight(1f));Text(v,color=Blue)}}
