use base64::{engine::general_purpose::STANDARD, Engine};
use flate2::{read::GzDecoder, write::GzEncoder, Compression};
use sha2::{Digest, Sha256, Sha512};
use std::{
    error::Error,
    fs::{self, File},
    io::{self, Read, Write},
    net::TcpListener,
    path::{Path, PathBuf},
    process::Command,
    time::Duration,
};
use sysinfo::System;
use walkdir::WalkDir;

type Result<T> = std::result::Result<T, Box<dyn Error>>;

fn ok(label: &str, detail: impl std::fmt::Display) {
    println!("[OK] {label}: {detail}");
}
fn warn(label: &str, detail: impl std::fmt::Display) {
    println!("[WARN] {label}: {detail}");
}

pub fn doctor() -> Result<()> {
    println!("OPENALL DOCTOR\n");
    ok("OS", std::env::consts::OS);
    ok("Architecture", std::env::consts::ARCH);
    ok("Rust runtime", "native executable");
    for tool in ["git", "curl"] {
        let found = Command::new(tool)
            .arg("--version")
            .output()
            .map(|o| o.status.success())
            .unwrap_or(false);
        if found {
            ok(tool, "available");
        } else {
            warn(tool, "not found (optional)");
        }
    }
    let home = std::env::var("HOME").unwrap_or_default();
    if !home.is_empty() && Path::new(&home).exists() {
        ok("Home directory", home);
    } else {
        warn("Home directory", "not detected");
    }
    let cwd = std::env::current_dir()?;
    if fs::metadata(&cwd)
        .map(|m| !m.permissions().readonly())
        .unwrap_or(false)
    {
        ok("Current directory", format!("writable ({})", cwd.display()));
    } else {
        warn("Current directory", "not writable");
    }
    if let Ok(prefix) = std::env::var("PREFIX") {
        ok("Termux PREFIX", prefix);
    }
    println!("\nDiagnostic completed. Optional tools may be absent without affecting OpenAll.");
    Ok(())
}

pub fn sysinfo() -> Result<()> {
    let mut s = System::new_all();
    s.refresh_all();
    println!("OPENALL SYSTEM INFO");
    ok(
        "OS",
        System::long_os_version().unwrap_or_else(|| std::env::consts::OS.into()),
    );
    ok(
        "Kernel",
        System::kernel_version().unwrap_or_else(|| "unknown".into()),
    );
    ok("Architecture", std::env::consts::ARCH);
    ok(
        "Hostname",
        System::host_name().unwrap_or_else(|| "unknown".into()),
    );
    ok("CPU cores", s.cpus().len());
    ok("Memory total", format_bytes(s.total_memory()));
    ok("Memory available", format_bytes(s.available_memory()));
    Ok(())
}

fn format_bytes(n: u64) -> String {
    let mut v = n as f64;
    let units = ["B", "KB", "MB", "GB", "TB"];
    let mut i = 0;
    while v >= 1024.0 && i < units.len() - 1 {
        v /= 1024.0;
        i += 1;
    }
    format!("{v:.1} {}", units[i])
}

pub fn find(name: &str, root: &str) -> Result<()> {
    let mut count = 0;
    for entry in WalkDir::new(root)
        .follow_links(false)
        .into_iter()
        .filter_map(|e| e.ok())
    {
        if entry
            .file_name()
            .to_string_lossy()
            .to_lowercase()
            .contains(&name.to_lowercase())
        {
            println!("{}", entry.path().display());
            count += 1;
        }
    }
    println!("{count} match(es).");
    Ok(())
}
pub fn search(pattern: &str, root: &str) -> Result<()> {
    let mut count = 0;
    for entry in WalkDir::new(root)
        .follow_links(false)
        .into_iter()
        .filter_map(|e| e.ok())
    {
        if !entry.file_type().is_file() {
            continue;
        }
        if let Ok(meta) = entry.metadata() {
            if meta.len() > 2 * 1024 * 1024 {
                continue;
            }
        }
        if let Ok(content) = fs::read_to_string(entry.path()) {
            for (i, line) in content.lines().enumerate() {
                if line.contains(pattern) {
                    println!("{}:{}: {}", entry.path().display(), i + 1, line);
                    count += 1;
                }
            }
        }
    }
    println!("{count} matching line(s).");
    Ok(())
}

pub fn ports() -> Result<()> {
    #[cfg(target_os = "linux")]
    {
        for f in [
            "/proc/net/tcp",
            "/proc/net/tcp6",
            "/proc/net/udp",
            "/proc/net/udp6",
        ] {
            if let Ok(data) = fs::read_to_string(f) {
                println!("\n{f}");
                for line in data.lines().skip(1) {
                    let cols: Vec<&str> = line.split_whitespace().collect();
                    if cols.len() > 3 {
                        let port = cols[1].rsplit(':').next().unwrap_or("?");
                        let state = cols[3];
                        if state == "0A" {
                            if let Ok(p) = u16::from_str_radix(port, 16) {
                                println!("LISTEN  {p}");
                            }
                        }
                    }
                }
            }
        }
        println!("Note: process ownership and UDP details vary by platform.");
    }
    #[cfg(not(target_os = "linux"))]
    {
        let cmd = if cfg!(target_os = "windows") {
            "netstat"
        } else {
            "lsof"
        };
        let args: &[&str] = if cfg!(target_os = "windows") {
            &["-ano"]
        } else {
            &["-nP", "-iTCP", "-sTCP:LISTEN"]
        };
        let status = Command::new(cmd).args(args).status();
        if status.is_err() {
            warn(
                "Ports",
                "Install netstat/lsof to inspect ports on this platform",
            );
        }
    }
    Ok(())
}

pub fn processes() -> Result<()> {
    let mut sys = System::new_all();
    sys.refresh_all();
    println!("{:<8} {:<10} NAME", "PID", "CPU%");
    for (pid, p) in sys.processes() {
        println!(
            "{:<8} {:<10.1} {}",
            pid,
            p.cpu_usage(),
            p.name().to_string_lossy()
        );
    }
    Ok(())
}

pub fn hash(algorithm: &str, file: &str) -> Result<()> {
    let mut f = File::open(file)?;
    let mut buf = [0u8; 65536];
    match algorithm.to_lowercase().as_str() {
        "sha256" => {
            let mut h = Sha256::new();
            loop {
                let n = f.read(&mut buf)?;
                if n == 0 {
                    break;
                }
                h.update(&buf[..n]);
            }
            println!("{:x}  {}", h.finalize(), file);
        }
        "sha512" => {
            let mut h = Sha512::new();
            loop {
                let n = f.read(&mut buf)?;
                if n == 0 {
                    break;
                }
                h.update(&buf[..n]);
            }
            println!("{:x}  {}", h.finalize(), file);
        }
        _ => return Err("algorithm must be sha256 or sha512".into()),
    }
    Ok(())
}

fn add_path_to_zip<W: Write + io::Seek>(
    zip: &mut zip::ZipWriter<W>,
    path: &Path,
    base: &Path,
) -> Result<()> {
    let opts = zip::write::SimpleFileOptions::default()
        .compression_method(zip::CompressionMethod::Deflated);
    if path.is_file() {
        let name = path
            .strip_prefix(base)?
            .to_string_lossy()
            .replace('\\', "/");
        zip.start_file(name, opts)?;
        let mut f = File::open(path)?;
        io::copy(&mut f, zip)?;
    } else if path.is_dir() {
        for e in WalkDir::new(path).into_iter().filter_map(|e| e.ok()) {
            if e.file_type().is_file() {
                let name = e
                    .path()
                    .strip_prefix(base)?
                    .to_string_lossy()
                    .replace('\\', "/");
                zip.start_file(name, opts)?;
                let mut f = File::open(e.path())?;
                io::copy(&mut f, zip)?;
            }
        }
    }
    Ok(())
}
pub fn zip_files(output: &str, inputs: &[String]) -> Result<()> {
    if inputs.is_empty() {
        return Err("provide at least one input path".into());
    }
    let out = File::create(output)?;
    let mut z = zip::ZipWriter::new(out);
    for p in inputs {
        let path = Path::new(p);
        if !path.exists() {
            return Err(format!("not found: {p}").into());
        }
        let base = path.parent().unwrap_or(Path::new("."));
        add_path_to_zip(&mut z, path, base)?;
    }
    z.finish()?;
    ok("Archive created", output);
    Ok(())
}
pub fn unzip_file(archive: &str, dest: &str) -> Result<()> {
    fs::create_dir_all(dest)?;
    let f = File::open(archive)?;
    let mut z = zip::ZipArchive::new(f)?;
    for i in 0..z.len() {
        let mut item = z.by_index(i)?;
        let Some(enclosed) = item.enclosed_name() else {
            continue;
        };
        let out = Path::new(dest).join(enclosed);
        if item.is_dir() {
            fs::create_dir_all(&out)?;
        } else {
            if let Some(p) = out.parent() {
                fs::create_dir_all(p)?;
            }
            let mut f = File::create(out)?;
            io::copy(&mut item, &mut f)?;
        }
    }
    ok("Extracted", dest);
    Ok(())
}
pub fn targz_files(output: &str, inputs: &[String]) -> Result<()> {
    if inputs.is_empty() {
        return Err("provide at least one input path".into());
    }
    let f = File::create(output)?;
    let enc = GzEncoder::new(f, Compression::default());
    let mut tar = tar::Builder::new(enc);
    for p in inputs {
        let path = Path::new(p);
        if !path.exists() {
            return Err(format!("not found: {p}").into());
        }
        tar.append_path(path)?;
    }
    tar.finish()?;
    ok("Archive created", output);
    Ok(())
}
pub fn untargz_file(archive: &str, dest: &str) -> Result<()> {
    fs::create_dir_all(dest)?;
    let f = File::open(archive)?;
    let dec = GzDecoder::new(f);
    let mut ar = tar::Archive::new(dec);
    ar.unpack(dest)?;
    ok("Extracted", dest);
    Ok(())
}

pub fn serve(root: &str, port: u16) -> Result<()> {
    let root = fs::canonicalize(root)?;
    let server = tiny_http::Server::http(("0.0.0.0", port)).map_err(|e| format!("{e}"))?;
    println!(
        "Serving {} at http://0.0.0.0:{port} (Ctrl+C to stop)",
        root.display()
    );
    for request in server.incoming_requests() {
        let rel = request.url().trim_start_matches('/');
        let rel = rel.split('?').next().unwrap_or("");
        let path = if rel.is_empty() {
            root.join("index.html")
        } else {
            root.join(rel)
        };
        let canonical = fs::canonicalize(&path).ok();
        let response = if let Some(p) = canonical.filter(|p| p.starts_with(&root) && p.is_file()) {
            match File::open(p) {
                Ok(f) => tiny_http::Response::from_file(f),
                Err(_) => tiny_http::Response::from_string("Not found").with_status_code(404),
            }
        } else {
            tiny_http::Response::from_string("Not found").with_status_code(404)
        };
        let _ = request.respond(response);
    }
    Ok(())
}

pub fn download(url: &str, output: Option<&str>) -> Result<()> {
    if !(url.starts_with("https://") || url.starts_with("http://")) {
        return Err("only http:// and https:// URLs are accepted".into());
    }
    let response = ureq::get(url).timeout(Duration::from_secs(60)).call()?;
    let filename = output
        .map(PathBuf::from)
        .or_else(|| {
            url.split('/')
                .last()
                .filter(|s| !s.is_empty())
                .map(PathBuf::from)
        })
        .unwrap_or_else(|| PathBuf::from("download.bin"));
    let mut file = File::create(&filename)?;
    let mut reader = response.into_reader();
    let n = io::copy(&mut reader, &mut file)?;
    ok(
        "Downloaded",
        format!("{} ({} bytes)", filename.display(), n),
    );
    Ok(())
}
pub fn json_format(file: &str) -> Result<()> {
    let value: serde_json::Value = serde_json::from_slice(&fs::read(file)?)?;
    println!("{}", serde_json::to_string_pretty(&value)?);
    Ok(())
}
pub fn json_validate(file: &str) -> Result<()> {
    let _: serde_json::Value = serde_json::from_slice(&fs::read(file)?)?;
    ok("JSON", "valid");
    Ok(())
}
pub fn base64_encode(text: &str) -> Result<()> {
    println!("{}", STANDARD.encode(text.as_bytes()));
    Ok(())
}
pub fn base64_decode(text: &str) -> Result<()> {
    let b = STANDARD.decode(text)?;
    println!("{}", String::from_utf8(b)?);
    Ok(())
}

pub fn network() -> Result<()> {
    let hosts = ["1.1.1.1:443", "8.8.8.8:53"];
    let mut good = false;
    for h in hosts {
        match std::net::TcpStream::connect_timeout(&h.parse()?, Duration::from_secs(3)) {
            Ok(_) => {
                ok("Connectivity", format!("reachable {h}"));
                good = true;
                break;
            }
            Err(e) => warn("Connectivity", format!("{h}: {e}")),
        }
    }
    if !good {
        return Err(
            "no test endpoint could be reached (network may be offline or filtered)".into(),
        );
    }
    Ok(())
}

pub fn clean(temp: bool, yes: bool) -> Result<()> {
    if !temp {
        return Err("safe cleanup requires --temp; OpenAll never deletes arbitrary paths".into());
    }
    let root = std::env::temp_dir().join("openall-cache");
    if !root.exists() {
        println!("Nothing to clean: {}", root.display());
        return Ok(());
    }
    let size = WalkDir::new(&root)
        .into_iter()
        .filter_map(|e| e.ok())
        .filter_map(|e| e.metadata().ok())
        .filter(|m| m.is_file())
        .map(|m| m.len())
        .sum::<u64>();
    println!(
        "Target: {}\nPotentially recoverable: {}",
        root.display(),
        format_bytes(size)
    );
    if !yes {
        print!("Delete this OpenAll-specific temporary directory? [y/N] ");
        io::stdout().flush()?;
        let mut a = String::new();
        io::stdin().read_line(&mut a)?;
        if !matches!(a.trim().to_lowercase().as_str(), "y" | "yes") {
            println!("Cancelled.");
            return Ok(());
        }
    }
    fs::remove_dir_all(&root)?;
    ok("Cleaned", format_bytes(size));
    Ok(())
}

pub fn project_init(name: &str, template: &str) -> Result<()> {
    if name.is_empty() || name.contains('/') || name.contains('\\') || name == "." || name == ".." {
        return Err("project name must be a simple folder name".into());
    }
    let root = Path::new(name);
    if root.exists() {
        return Err("destination already exists".into());
    }
    fs::create_dir_all(root.join("src"))?;
    let (readme,main)=match template {
        "rust" => ("# Rust project\n\nCreated with OpenAll.\n","fn main() { println!(\"Hello from your project!\"); }\n"),
        "web" => ("# Web project\n\nOpen index.html in a browser.\n","<!doctype html><html><head><meta charset=\"utf-8\"><title>My app</title></head><body><h1>Hello from OpenAll</h1></body></html>\n"),
        "generic" => ("# Project\n\nCreated with OpenAll CLI.\n","Project started with OpenAll.\n"),
        _ => return Err("template must be generic, rust, or web".into())
    };
    fs::write(root.join("README.md"), readme)?;
    let target = if template == "web" {
        root.join("index.html")
    } else {
        root.join(if template == "rust" {
            "src/main.rs"
        } else {
            "NOTES.txt"
        })
    };
    fs::write(target, main)?;
    ok("Project created", root.display());
    Ok(())
}

pub fn update() -> Result<()> {
    let url = "https://api.github.com/repos/zenofirminx-pixel/OpenAll-CLI/releases/latest";
    let response = ureq::get(url).set("User-Agent", "OpenAll-CLI").call()?;
    let json: serde_json::Value = response.into_json()?;
    let latest = json["tag_name"].as_str().unwrap_or("unknown");
    println!("Installed version: v{}", env!("CARGO_PKG_VERSION"));
    println!("Latest published version: {latest}");
    if latest.trim_start_matches('v') == env!("CARGO_PKG_VERSION") {
        ok("Update", "already up to date");
    } else {
        println!("A newer release may be available. Download it from the GitHub Releases page and replace this executable after verifying the asset for your OS/architecture.");
    }
    Ok(())
}
