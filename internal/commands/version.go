package commands

import (
	"context"
	"fmt"

	"github.com/openall/openall-cli/internal/core"
)

type Version struct{}

func (Version) Name() string    { return "version" }
func (Version) Summary() string { return "Print version and build information." }
func (Version) Usage() string   { return "openall version" }

func (Version) Run(_ context.Context, args []string, env *core.Environment) error {
	if len(args) != 0 {
		return core.UsageError("usage: openall version")
	}
	fmt.Fprintf(env.Out, "OpenAll CLI %s\nCommit: %s\nBuilt: %s\n", env.Version, env.Commit, env.Date)
	return nil
}
