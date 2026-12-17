# OpenAll CLI

**OpenAll CLI** is an extensible, cross-platform command-line toolkit written in Go.
This repository contains the functional v0.1.0 core: command routing, built-in
commands, configuration loading, diagnostics, and a GitHub Actions release pipeline.

- **Command:** `openall`
- **Language:** Go
- **License:** MIT
- **Network:** no network connection is required
- **Telemetry:** none

## Requirements

- Go 1.22 or newer
- Linux, Android/Termux, macOS, or Windows

## Build and run

```sh
go test ./...
go build -o openall ./cmd/openall
./openall help
./openall version
./openall system info
./openall doctor
```

On Windows, the output executable is `openall.exe`.

## Commands

| Command | Description |
| --- | --- |
| `openall help` | List available commands |
| `openall help <command>` | Show command usage |
| `openall version` | Show version and build metadata |
| `openall system info` | Show OS, architecture, Go runtime, and CPU count |
| `openall doctor` | Check local runtime and configuration state |

Running `openall` without arguments displays the help screen.

Unknown commands and invalid arguments return a non-zero exit status.
`doctor` does not create or modify configuration files.

## Configuration

OpenAll reads an optional JSON file from the platform's standard user
configuration directory:

- Linux: `$XDG_CONFIG_HOME/openall/config.json` or `~/.config/openall/config.json`
- macOS: `~/Library/Application Support/openall/config.json`
- Windows: the directory returned by `os.UserConfigDir()`, under `openall`
- Android/Termux: the directory returned by Go's `os.UserConfigDir()`

Example:

```json
{
  "color": true
}
```

If the file does not exist, built-in defaults are used. The initial release
does not need a configuration file to run.

## Extending OpenAll

Implement `core.Command` and register the implementation with the app:

```go
type Example struct{}

func (Example) Name() string    { return "example" }
func (Example) Summary() string { return "An example extension." }
func (Example) Usage() string   { return "openall example" }
func (Example) Run(ctx context.Context, args []string, env *core.Environment) error {
    fmt.Fprintln(env.Out, "Hello from an extension")
    return nil
}
```

Register it with `app.Register(Example{})`. Commands receive a context,
arguments, and an `Environment` containing input/output streams, configuration,
build metadata, and the router. This is the initial in-process extension API;
a dynamic third-party plugin loader is intentionally out of scope for v0.1.0.

## Cross-compilation

The release workflow builds these targets with `CGO_ENABLED=0`:

| Platform | GOOS | GOARCH |
| --- | --- | --- |
| Linux x86-64 | `linux` | `amd64` |
| Linux ARM64 | `linux` | `arm64` |
| Android ARM64 (Termux) | `android` | `arm64` |
| Termux ARMv7 (32-bit Android userspace) | `linux` | `arm` (`GOARM=7`) |
| Windows x86-64 | `windows` | `amd64` |
| Windows ARM64 | `windows` | `arm64` |
| macOS Intel | `darwin` | `amd64` |
| macOS Apple Silicon | `darwin` | `arm64` |

CI cross-compilation confirms that the source builds for the listed Go targets.
It does **not** claim that the binaries have been executed on physical devices.
For Termux, Linux-target binaries are used because Termux provides a Linux
userspace on the Android kernel. The Android/ARMv7 Go target requires an
external-linking toolchain, so the CI matrix builds the compatible Linux/ARMv7
Termux executable instead.

## GitHub Actions releases

Push a version tag to trigger tests, formatting checks, cross-compilation, and
a GitHub Release containing the generated executables:

```sh
git tag v0.1.0
git push origin v0.1.0
```

Release binaries include version, commit, and UTC build-time metadata.

## Security and privacy

OpenAll does not collect personal data, use telemetry, or make network requests.
The initial commands are read-only. The doctor command reports configuration
state but does not create, delete, or rewrite files.

## License

MIT. See [LICENSE](LICENSE).
