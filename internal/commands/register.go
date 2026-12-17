package commands

import (
	"fmt"

	"github.com/openall/openall-cli/internal/core"
)

// Register installs all commands shipped by the initial release.
func Register(app *core.App) {
	for _, command := range []core.Command{
		Help{}, Version{}, System{}, Doctor{},
	} {
		if err := app.Register(command); err != nil {
			// These are static built-ins. A duplicate indicates a programming
			// error and should be visible immediately during startup.
			panic(fmt.Sprintf("register built-in command: %v", err))
		}
	}
}
