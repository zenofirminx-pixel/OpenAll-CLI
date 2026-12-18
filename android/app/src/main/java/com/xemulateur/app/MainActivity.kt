package com.xemulateur.app

import android.content.Intent
import android.net.Uri
import android.os.Bundle
import androidx.activity.ComponentActivity
import androidx.activity.compose.setContent
import androidx.activity.result.contract.ActivityResultContracts
import androidx.compose.foundation.background
import androidx.compose.foundation.clickable
import androidx.compose.foundation.layout.*
import androidx.compose.foundation.lazy.LazyColumn
import androidx.compose.foundation.lazy.items
import androidx.compose.foundation.shape.RoundedCornerShape
import androidx.compose.material3.*
import androidx.compose.runtime.*
import androidx.compose.ui.Alignment
import androidx.compose.ui.Modifier
import androidx.compose.ui.graphics.Color
import androidx.compose.ui.unit.dp
import androidx.compose.ui.unit.sp

class MainActivity : ComponentActivity() {
    private val imported = mutableStateListOf<Uri>()
    private val picker = registerForActivityResult(ActivityResultContracts.OpenDocument()) { uri ->
        uri ?: return@registerForActivityResult
        val displayName = contentResolver.query(uri, null, null, null, null)?.use { cursor ->
            val column = cursor.getColumnIndex(android.provider.OpenableColumns.DISPLAY_NAME)
            if (column >= 0 && cursor.moveToFirst()) cursor.getString(column) else null
        }.orEmpty()
        if (!displayName.substringAfterLast('.', "").lowercase().let { it in setOf("iso", "cso", "pbp") }) return@registerForActivityResult
        try {
            contentResolver.takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION)
            if (!imported.contains(uri)) {
                imported.add(uri)
                getSharedPreferences("library", MODE_PRIVATE).edit()
                    .putString("uris", imported.joinToString("\n") { it.toString() }).apply()
            }
        } catch (_: SecurityException) { }
    }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        val saved = getSharedPreferences("library", MODE_PRIVATE).getString("uris", "").orEmpty()
        imported.addAll(saved.lines().filter { it.isNotBlank() }.mapNotNull {
            runCatching { Uri.parse(it) }.getOrNull()
        })
        setContent {
            MaterialTheme(colorScheme = darkColorScheme(
                primary = Color(0xFF9B80FF), background = Color(0xFF0B0B12),
                surface = Color(0xFF171724), onSurface = Color.White
            )) {
                Column(Modifier.fillMaxSize().background(Color(0xFF0B0B12)).padding(20.dp)) {
                    Row(verticalAlignment = Alignment.CenterVertically) {
                        Text("✦", color = Color(0xFF9B80FF), fontSize = 34.sp)
                        Spacer(Modifier.width(12.dp))
                        Column {
                            Text("X-EMULATEUR", color = Color.White, fontSize = 21.sp)
                            Text("ÉDITION ANDROID · V4", color = Color(0xFF38BDF8), fontSize = 11.sp)
                        }
                    }
                    Spacer(Modifier.height(28.dp))
                    Text("Bibliothèque", color = Color.White, fontSize = 27.sp)
                    Text("Importez vos fichiers PSP personnels.", color = Color.LightGray)
                    Spacer(Modifier.height(18.dp))
                    Button(onClick = { picker.launch(arrayOf("*/*")) }, modifier = Modifier.fillMaxWidth()) {
                        Text("＋  Importer ISO / CSO / PBP")
                    }
                    Spacer(Modifier.height(14.dp))
                    if (imported.isEmpty()) {
                        Box(Modifier.fillMaxWidth().weight(1f), contentAlignment = Alignment.Center) {
                            Text("Aucun jeu importé\n\nVotre bibliothèque apparaîtra ici.",
                                color = Color.Gray)
                        }
                    } else {
                        LazyColumn(Modifier.weight(1f), verticalArrangement = Arrangement.spacedBy(10.dp)) {
                            items(imported) { uri ->
                                val name = remember(uri) {
                                    contentResolver.query(uri, null, null, null, null)?.use { c ->
                                        val i = c.getColumnIndex(android.provider.OpenableColumns.DISPLAY_NAME)
                                        if (i >= 0 && c.moveToFirst()) c.getString(i) else uri.lastPathSegment
                                    } ?: uri.lastPathSegment ?: "Fichier PSP"
                                }
                                Column(Modifier.fillMaxWidth().background(Color(0xFF171724), RoundedCornerShape(14.dp))
                                    .clickable { }.padding(16.dp)) {
                                    Text(name ?: "Fichier PSP", color = Color.White)
                                    Text(uri.toString(), color = Color(0xFF38BDF8), fontSize = 10.sp, maxLines = 1)
                                    Text("Importé · Exécution non disponible", color = Color.Gray, fontSize = 11.sp)
                                }
                            }
                        }
                    }
                    Text("Moteur PSP non intégré dans cette version. Aucun jeu, BIOS ou firmware n'est fourni.",
                        color = Color.Gray, fontSize = 11.sp)
                }
            }
        }
    }
}
