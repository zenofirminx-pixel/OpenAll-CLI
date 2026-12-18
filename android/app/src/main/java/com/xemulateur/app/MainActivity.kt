package com.xemulateur.app

import android.content.Intent
import android.net.Uri
import android.os.Bundle
import android.provider.OpenableColumns
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.foundation.background
import androidx.compose.foundation.border
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.grid.GridCells
import androidx.compose.foundation.lazy.grid.LazyVerticalGrid
import androidx.compose.foundation.lazy.grid.items
import androidx.compose.foundation.rememberScrollState
import androidx.compose.foundation.shape.CircleShape
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.foundation.verticalScroll
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Brush
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.text.font.FontWeight
import androidx.compose.ui.text.style.TextOverflow
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

private val Navy = Color(0xFF020B1B)
private val Panel = Color(0xFF0B1830)
private val Panel2 = Color(0xFF102342)
private val Blue = Color(0xFF087BFF)
private val Cyan = Color(0xFF14B8FF)
private val Muted = Color(0xFF9FB1CC)
private data class Game(val uri: Uri, val name: String, val format: String, val size: String)

class MainActivity : ComponentActivity() {
    private val games = mutableStateListOf<Game>()
    private val picker = registerForActivityResult(ActivityResultContracts.OpenDocument()) { uri ->
        uri ?: return@registerForActivityResult
        runCatching {
            contentResolver.takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION)
            val name = contentResolver.query(uri, null, null, null, null)?.use { c ->
                val i = c.getColumnIndex(OpenableColumns.DISPLAY_NAME)
                if (i >= 0 && c.moveToFirst()) c.getString(i) else null
            } ?: "Jeu PSP"
            val ext = name.substringAfterLast('.', "").uppercase()
            if (ext !in setOf("ISO", "CSO", "PBP")) return@registerForActivityResult
            if (games.none { it.uri == uri }) games.add(Game(uri, name, ext, "Fichier importé"))
            saveLibrary()
        }
    }
    private fun saveLibrary() {
        getSharedPreferences("xpsp_library", MODE_PRIVATE).edit()
            .putString("uris", games.joinToString("\n") { it.uri.toString() }).apply()
    }
    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        getSharedPreferences("xpsp_library", MODE_PRIVATE).getString("uris", "").orEmpty()
            .lines().filter { it.isNotBlank() }.forEach { raw ->
                runCatching {
                    val uri = Uri.parse(raw)
                    val name = contentResolver.query(uri, null, null, null, null)?.use { c ->
                        val i = c.getColumnIndex(OpenableColumns.DISPLAY_NAME)
                        if (i >= 0 && c.moveToFirst()) c.getString(i) else "Jeu PSP"
                    } ?: "Jeu PSP"
                    games.add(Game(uri, name, name.substringAfterLast('.', "ISO").uppercase(), "Importé"))
                }
            }
        setContent { XpspApp(games, onImport = { picker.launch(arrayOf("*/*")) }, onRemove = { games.remove(it); saveLibrary() }) }
    }
}

@Composable private fun XpspApp(games: List<Game>, onImport: () -> Unit, onRemove: (Game) -> Unit) {
    var page by remember { mutableStateOf("Accueil") }
    var selected by remember { mutableStateOf<Game?>(null) }
    var query by remember { mutableStateOf("") }
    var version by remember { mutableStateOf("1.0.0") }
    MaterialTheme(colorScheme = darkColorScheme(primary = Blue, background = Navy, surface = Panel)) {
        Column(Modifier.fillMaxSize().background(Brush.verticalGradient(listOf(Color(0xFF061A39), Navy, Color(0xFF010611))))) {
            Row(Modifier.fillMaxWidth().padding(horizontal = 18.dp, vertical = 14.dp), verticalAlignment = Alignment.CenterVertically) {
                Box(Modifier.size(42.dp).background(Brush.linearGradient(listOf(Blue, Color(0xFF06152D))), RoundedCornerShape(13.dp)).border(1.dp, Cyan, RoundedCornerShape(13.dp)), contentAlignment = Alignment.Center) {
                    Text("X", fontSize = 29.sp, fontWeight = FontWeight.Black, color = Color.White)
                }
                Spacer(Modifier.width(11.dp))
                Column(Modifier.weight(1f)) {
                    Text("X PSP", color = Color.White, fontSize = 23.sp, fontWeight = FontWeight.ExtraBold, letterSpacing = 1.sp)
                    Text("PlayStation Portable Emulator", color = Muted, fontSize = 10.sp)
                }
                Text("●", color = Cyan, fontSize = 10.sp)
            }
            Box(Modifier.weight(1f)) {
            when (page) {
                "Accueil" -> HomePage(games, query, { query = it }, onImport, { selected = it; page = "Détails" }, { page = "Paramètres" })
                "Bibliothèque" -> LibraryPage(games, query, { query = it }, onImport, { selected = it; page = "Détails" })
                "Favoris" -> SimplePage("Favoris", "Vos jeux favoris apparaîtront ici.", "♡")
                "Paramètres" -> SettingsPage(version, { version = it })
                "Détails" -> selected?.let { GameDetails(it, onRemove = { onRemove(it); selected = null; page = "Bibliothèque" }) }
                "Commandes" -> ControlsPage()
                "À propos" -> SimplePage("À propos", "X PSP est une interface d'émulation PSP en cours de développement. Le moteur PPSSPP n'est pas encore intégré.", "ⓘ")
            }
            }
            NavigationBar(containerColor = Color(0xFF061329), contentColor = Color.White) {
                listOf("Accueil" to "⌂", "Bibliothèque" to "▦", "Favoris" to "♡", "Commandes" to "✣", "Paramètres" to "⚙").forEach { (label, glyph) ->
                    NavigationBarItem(selected = page == label, onClick = { page = label }, icon = { Text(glyph, fontSize = 20.sp) }, label = { Text(label, fontSize = 9.sp) }, colors = NavigationBarItemDefaults.colors(selectedIconColor = Cyan, selectedTextColor = Cyan, indicatorColor = Panel2, unselectedTextColor = Muted))
                }
            }
        }
    }
}
@Composable private fun HomePage(games: List<Game>, query: String, onQuery: (String)->Unit, onImport:()->Unit, onSelect:(Game)->Unit, onSettings:()->Unit) {
    Column(Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(horizontal = 16.dp)) {
        Box(Modifier.fillMaxWidth().background(Brush.horizontalGradient(listOf(Color(0xFF082B60), Color(0xFF07152C))), RoundedCornerShape(22.dp)).border(1.dp, Color(0xFF1455A0), RoundedCornerShape(22.dp)).padding(18.dp)) {
            Column {
                Text("VOTRE UNIVERS PSP", color = Cyan, fontSize = 10.sp, fontWeight = FontWeight.Bold, letterSpacing = 2.sp)
                Text("Jouez à votre\nbibliothèque.", color = Color.White, fontSize = 27.sp, fontWeight = FontWeight.ExtraBold, lineHeight = 31.sp)
                Text("Importez vos fichiers ISO, CSO et PBP.", color = Muted, fontSize = 12.sp)
                Spacer(Modifier.height(15.dp))
                Button(onClick = onImport, colors = ButtonDefaults.buttonColors(containerColor = Blue), shape = RoundedCornerShape(13.dp)) { Text("＋  Importer un jeu") }
            }
        }
        Spacer(Modifier.height(20.dp))
        Row(verticalAlignment = Alignment.CenterVertically) { Text("Jeux récents", color = Color.White, fontSize = 19.sp, fontWeight = FontWeight.Bold); Spacer(Modifier.weight(1f)); Text("Tout voir  ›", color = Cyan, modifier = Modifier.clickable { onSettings() }) }
        Spacer(Modifier.height(12.dp))
        if (games.isEmpty()) EmptyLibrary(onImport)
        else games.take(6).forEach { GameRow(it, onSelect) }
        Spacer(Modifier.height(20.dp))
        Text("FONCTIONNALITÉS", color = Cyan, fontSize = 10.sp, fontWeight = FontWeight.Bold, letterSpacing = 2.sp)
        listOf("🎮" to "Commandes personnalisables", "⚡" to "Profils de performances", "⚙" to "Paramètres graphiques", "☁" to "Sauvegardes et données").forEach { (icon, label) ->
            Row(Modifier.fillMaxWidth().padding(top = 8.dp).background(Panel, RoundedCornerShape(13.dp)).padding(13.dp), verticalAlignment = Alignment.CenterVertically) { Text(icon, fontSize = 20.sp); Spacer(Modifier.width(12.dp)); Text(label, color = Color.White, fontSize = 13.sp) }
        }
        Text("Le moteur d'émulation PSP n'est pas encore intégré.", color = Muted, fontSize = 10.sp, modifier = Modifier.padding(vertical = 14.dp))
    }
}
@Composable private fun LibraryPage(games: List<Game>, query: String, onQuery:(String)->Unit, onImport:()->Unit, onSelect:(Game)->Unit) {
    Column(Modifier.fillMaxSize().padding(16.dp)) {
        Text("Bibliothèque", color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
        Text("${games.size} jeu(x) importé(s)", color = Muted, fontSize = 12.sp)
        Spacer(Modifier.height(14.dp))
        OutlinedTextField(query, onQuery, Modifier.fillMaxWidth(), placeholder = { Text("Rechercher un jeu…", color = Muted) }, singleLine = true, shape = RoundedCornerShape(14.dp), colors = OutlinedTextFieldDefaults.colors(focusedBorderColor = Cyan, unfocusedBorderColor = Panel2, focusedTextColor = Color.White, unfocusedTextColor = Color.White))
        Spacer(Modifier.height(12.dp))
        Button(onClick = onImport, Modifier.fillMaxWidth(), colors = ButtonDefaults.buttonColors(containerColor = Blue)) { Text("＋  Importer ISO / CSO / PBP") }
        Spacer(Modifier.height(12.dp))
        val filtered = games.filter { it.name.contains(query, true) }
        if (filtered.isEmpty()) EmptyLibrary(onImport) else Column(Modifier.verticalScroll(rememberScrollState())) { filtered.forEach { GameRow(it, onSelect) } }
    }
}
@Composable private fun GameRow(game: Game, onSelect:(Game)->Unit) {
    Row(Modifier.fillMaxWidth().padding(vertical = 5.dp).background(Panel, RoundedCornerShape(15.dp)).clickable { onSelect(game) }.padding(12.dp), verticalAlignment = Alignment.CenterVertically) {
        Box(Modifier.size(54.dp).background(Brush.linearGradient(listOf(Color(0xFF1457A8), Color(0xFF07152D))), RoundedCornerShape(10.dp)), contentAlignment = Alignment.Center) { Text("X", color = Color.White, fontSize = 30.sp, fontWeight = FontWeight.Black) }
        Spacer(Modifier.width(12.dp))
        Column(Modifier.weight(1f)) { Text(game.name, color = Color.White, fontWeight = FontWeight.Bold, maxLines = 1, overflow = TextOverflow.Ellipsis); Text("${game.format}  •  ${game.size}", color = Muted, fontSize = 10.sp) }
        Text("›", color = Cyan, fontSize = 25.sp)
    }
}
@Composable private fun EmptyLibrary(onImport:()->Unit) {
    Column(Modifier.fillMaxWidth().padding(vertical = 30.dp), horizontalAlignment = Alignment.CenterHorizontally) {
        Text("🎮", fontSize = 42.sp)
        Text("Votre bibliothèque est vide", color = Color.White, fontWeight = FontWeight.Bold)
        Text("Ajoutez vos fichiers de jeux PSP personnels.", color = Muted, fontSize = 11.sp)
        Spacer(Modifier.height(12.dp))
        OutlinedButton(onClick = onImport) { Text("Importer un jeu", color = Cyan) }
    }
}
@Composable private fun GameDetails(game: Game, onRemove:()->Unit) {
    Column(Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(18.dp)) {
        Text("Détails du jeu", color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
        Box(Modifier.fillMaxWidth().height(170.dp).padding(vertical = 14.dp).background(Brush.linearGradient(listOf(Color(0xFF1557A5), Color(0xFF071329))), RoundedCornerShape(18.dp)), contentAlignment = Alignment.Center) { Text("X PSP", color = Color.White, fontSize = 36.sp, fontWeight = FontWeight.Black) }
        Text(game.name, color = Color.White, fontSize = 21.sp, fontWeight = FontWeight.Bold)
        Text("Format : ${game.format}", color = Muted)
        Text(game.size, color = Muted)
        Spacer(Modifier.height(18.dp))
        Button(onClick = {}, modifier = Modifier.fillMaxWidth(), enabled = false) { Text("▶  Jouer — moteur non intégré") }
        Text("L'exécution sera activée après l'intégration et les tests du moteur PSP.", color = Muted, fontSize = 11.sp, modifier = Modifier.padding(10.dp))
        OutlinedButton(onClick = onRemove, Modifier.fillMaxWidth()) { Text("Retirer de la bibliothèque") }
    }
}
@Composable private fun SettingsPage(version:String, onVersion:(String)->Unit) {
    Column(Modifier.fillMaxSize().verticalScroll(rememberScrollState()).padding(18.dp)) {
        Text("Paramètres", color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
        listOf("Langue" to "Français", "Graphismes" to "Automatique", "Audio" to "Par défaut", "Performances" to "Équilibré", "Commandes" to "Personnaliser", "Gestion des jeux" to "Bibliothèque").forEach { (a,b) ->
            Row(Modifier.fillMaxWidth().padding(vertical = 5.dp).background(Panel, RoundedCornerShape(13.dp)).padding(15.dp), verticalAlignment = Alignment.CenterVertically) { Column(Modifier.weight(1f)) { Text(a, color = Color.White, fontWeight = FontWeight.SemiBold); Text(b, color = Muted, fontSize = 11.sp) }; Text("›", color = Cyan, fontSize = 22.sp) }
        }
        Spacer(Modifier.height(14.dp))
        Text("À propos", color = Color.White, fontWeight = FontWeight.Bold)
        Text("X PSP  •  Version", color = Muted, fontSize = 12.sp)
        OutlinedTextField(version, onVersion, Modifier.fillMaxWidth(), label = { Text("Version de l'application") }, singleLine = true)
    }
}
@Composable private fun ControlsPage() {
    Column(Modifier.fillMaxSize().padding(18.dp)) {
        Text("Commandes", color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
        Text("Disposition virtuelle de la manette PSP", color = Muted, fontSize = 12.sp)
        Spacer(Modifier.height(25.dp))
        Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween) { listOf("L", "R").forEach { ControlKey(it) } }
        Spacer(Modifier.height(30.dp))
        Row(Modifier.fillMaxWidth(), horizontalArrangement = Arrangement.SpaceBetween, verticalAlignment = Alignment.CenterVertically) {
            Column(horizontalAlignment = Alignment.CenterHorizontally) { ControlKey("↑"); Row { ControlKey("←"); ControlKey("↓"); ControlKey("→") } }
            Column(horizontalAlignment = Alignment.CenterHorizontally) { ControlKey("△"); Row { ControlKey("□"); ControlKey("○") }; ControlKey("×") }
        }
        Spacer(Modifier.height(25.dp))
        Text("Les commandes seront actives dans le mode de jeu après intégration du moteur.", color = Muted, fontSize = 11.sp)
    }
}
@Composable private fun ControlKey(label:String) {
    Box(Modifier.padding(4.dp).size(48.dp).background(Panel2, CircleShape).border(1.dp, Color(0xFF315A91), CircleShape), contentAlignment = Alignment.Center) { Text(label, color = Color.White, fontSize = 18.sp, fontWeight = FontWeight.Bold) }
}
@Composable private fun SimplePage(title:String, description:String, icon:String) {
    Column(Modifier.fillMaxSize().padding(22.dp), horizontalAlignment = Alignment.CenterHorizontally, verticalArrangement = Arrangement.Center) {
        Text(icon, color = Cyan, fontSize = 48.sp)
        Text(title, color = Color.White, fontSize = 25.sp, fontWeight = FontWeight.Bold)
        Text(description, color = Muted, fontSize = 12.sp)
    }
}
