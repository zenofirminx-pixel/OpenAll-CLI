package commands

import (
	"context"
	"fmt"

	"github.com/openall/openall-cli/internal/core"
)

type Help struct{}

func (Help) Name() string    { return "help" }
func (Help) Summary() string { return "Show help for OpenAll commands." }
func (Help) Usage() string   { return "openall help [command]" }

func (Help) Run(_ context.Context, args []string, env *core.Environment) error {
	if len(args) > 1 {
		return core.UsageError("usage: openall help [command]")
	}
	if len(args) == 0 {
		env.Router.Help(env.Out)
		return nil
	}
	command, ok := env.Router.Lookup(args[0])
	if !ok {
		return core.UsageError(fmt.Sprintf("no help available for unknown command %q", args[0]))
	}
	fmt.Fprintf(env.Out, "%s\n\n%s\n", command.Usage(), command.Summary())
	return nil
}
