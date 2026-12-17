package core

import (
	"context"
	"io"

	"github.com/openall/openall-cli/internal/config"
)

// App owns the command router and the runtime environment.
type App struct {
	router *Router
	env    *Environment
}

func NewApp(version, commit, date string, cfg config.Config, in io.Reader, out, errOut io.Writer) *App {
	router := NewRouter()
	env := &Environment{
		In: in, Out: out, Err: errOut, Config: cfg,
		Version: version, Commit: commit, Date: date, Router: router,
	}
	return &App{router: router, env: env}
}

func (a *App) Register(command Command) error { return a.router.Register(command) }

func (a *App) Run(ctx context.Context, args []string) error {
	return a.router.Dispatch(ctx, args, a.env)
}
