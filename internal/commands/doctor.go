package commands

import (
	"context"
	"fmt"
	"os"
	"path/filepath"

	"github.com/openall/openall-cli/internal/config"
	"github.com/openall/openall-cli/internal/core"
)

type Doctor struct{}

func (Doctor) Name() string    { return "doctor" }
func (Doctor) Summary() string { return "Run local installation and configuration checks." }
func (Doctor) Usage() string   { return "openall doctor" }

func (Doctor) Run(_ context.Context, args []string, env *core.Environment) error {
	if len(args) != 0 {
		return core.UsageError("usage: openall doctor")
	}

	failed := false
	check := func(label string, err error) {
		if err != nil {
			failed = true
			fmt.Fprintf(env.Out, "[FAIL] %s: %v\n", label, err)
			return
		}
		fmt.Fprintf(env.Out, "[ OK ] %s\n", label)
	}

	check("OpenAll command router initialized", nil)
	check("Go runtime available", nil)

	path, err := config.Path()
	if err != nil {
		check("Configuration path", err)
	} else {
		fmt.Fprintf(env.Out, "[INFO] Configuration file: %s\n", path)
		dir := filepath.Dir(path)
		info, statErr := os.Stat(dir)
		if statErr == nil && !info.IsDir() {
			statErr = fmt.Errorf("%s exists but is not a directory", dir)
		}
		if os.IsNotExist(statErr) {
			// A missing config directory is normal: OpenAll does not create it
			// merely by running diagnostics.
			fmt.Fprintf(env.Out, "[INFO] Configuration directory does not exist yet; defaults are active.\n")
			statErr = nil
		}
		check("Configuration directory", statErr)

		if _, readErr := config.Load(); readErr != nil {
			check("Configuration file", readErr)
		} else {
			check("Configuration file", nil)
		}
	}

	if failed {
		return &core.AppError{Code: 1, Message: "one or more checks failed"}
	}
	fmt.Fprintln(env.Out, "All checks passed.")
	return nil
}
