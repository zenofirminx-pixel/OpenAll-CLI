package commands

import (
	"context"
	"fmt"
	"runtime"

	"github.com/openall/openall-cli/internal/core"
)

type System struct{}

func (System) Name() string    { return "system" }
func (System) Summary() string { return "Display system and runtime information." }
func (System) Usage() string   { return "openall system info" }

func (System) Run(_ context.Context, args []string, env *core.Environment) error {
	if len(args) != 1 || args[0] != "info" {
		return core.UsageError("usage: openall system info")
	}
	fmt.Fprintln(env.Out, "OpenAll system information")
	fmt.Fprintf(env.Out, "Operating system: %s\n", runtime.GOOS)
	fmt.Fprintf(env.Out, "Architecture:     %s\n", runtime.GOARCH)
	fmt.Fprintf(env.Out, "Go runtime:       %s\n", runtime.Version())
	fmt.Fprintf(env.Out, "Logical CPUs:     %d\n", runtime.NumCPU())
	return nil
}
