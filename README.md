# OpenAll CLI v0.2.0

OpenAll is a fast, cross-platform command-line toolbox written in **Rust**. It is designed for developers, system administrators and everyday users.

## Why Rust?
Rust produces native, optimized executables with low runtime overhead and strong memory-safety guarantees. It is a good fit for a portable CLI. Cross-compilation still requires the appropriate target toolchain, especially for Android.

## Requirements
- Rust 1.80+ (to build from source)
- Internet connection only for `download`, `network`, and `update`
- Some OS-specific tools may be needed for detailed port inspection.

## Build
```sh
cargo build --release
./target/release/openall --help
```
On Windows the executable is `target/release/openall.exe`.

## Commands

| Command | Purpose |
|---|---|
| `openall doctor` | Real environment checks |
| `openall sysinfo` | OS, kernel, CPU count and memory |
| `openall find NAME [PATH]` | Find paths by name |
| `openall search TEXT [PATH]` | Search text in readable files (skips files >2 MiB) |
| `openall ports` | Show listening TCP ports where supported |
| `openall process` | List running processes |
| `openall hash sha256 FILE` | SHA-256 checksum |
| `openall hash sha512 FILE` | SHA-512 checksum |
| `openall archive zip OUT FILE...` | Create ZIP |
| `openall archive unzip FILE.zip -d DIR` | Safely extract ZIP entries |
| `openall archive targz OUT FILE...` | Create TAR.GZ |
| `openall archive untargz FILE.tar.gz -d DIR` | Extract TAR.GZ |
| `openall serve [PATH] -p PORT` | Serve static files on localhost/network |
| `openall download URL -o FILE` | Download HTTP(S) file |
| `openall json format FILE` | Pretty-print JSON |
| `openall json validate FILE` | Validate JSON |
| `openall base64 encode TEXT` | Encode Base64 |
| `openall base64 decode TEXT` | Decode Base64 |
| `openall network` | Test outbound TCP connectivity |
| `openall clean --temp` | Remove only OpenAll's own temp cache; asks first |
| `openall clean --temp --yes` | Same cleanup without prompt |
| `openall project init NAME` | Create generic starter project |
| `openall project init NAME --template rust` | Create Rust starter |
| `openall project init NAME --template web` | Create HTML starter |
| `openall update` | Check latest GitHub release |

## Examples
```sh
openall doctor
openall sysinfo
openall find Cargo.toml .
openall search TODO src
openall hash sha256 release.zip
openall archive zip backup.zip src README.md
openall serve public --port 8080
openall json validate package.json
openall project init my-app --template rust
```

## Safety and limitations
- `clean` only removes the dedicated `openall-cache` directory under the OS temporary directory. It never performs broad cache or system cleanup.
- ZIP extraction rejects paths that escape the destination directory.
- The static server confines requested paths to its selected root.
- `ports` is best-effort and platform-dependent; Linux/Android reads `/proc/net`.
- `network` checks outbound TCP reachability; a firewall can block the test endpoints.
- `update` checks the latest release but does not silently replace the running executable.
- `download` accepts HTTP(S) only. Verify downloaded files before executing them.
- Search skips files larger than 2 MiB and ignores unreadable/binary files.
- No telemetry, background service, or automatic file deletion.

## Platform support
The source is portable across Linux, Windows, macOS and Android/Termux, but each target must be built with a matching Rust target and linker. Android 32-bit ARM requires a valid Android NDK/Clang setup; do not label a generic Linux ARM build as an Android binary.

## License
MIT
