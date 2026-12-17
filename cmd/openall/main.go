package main

import (
	"context"
	"fmt"
	"os"

	"github.com/openall/openall-cli/internal/commands"
	"github.com/openall/openall-cli/internal/config"
	"github.com/openall/openall-cli/internal/core"
)

var (
	version   = "0.1.0"
	commit    = "unknown"
	buildDate = "unknown"
)

func main() {
	cfg, err := config.Load()
	if err != nil {
		fmt.Fprintf(os.Stderr, "openall: configuration error: %v\n", err)
		os.Exit(1)
	}

	app := core.NewApp(version, commit, buildDate, cfg, os.Stdin, os.Stdout, os.Stderr)
	commands.Register(app)

	if err := app.Run(context.Background(), os.Args[1:]); err != nil {
		fmt.Fprintln(os.Stderr, "openall:", err)
		os.Exit(core.ExitCode(err))
	}
}
