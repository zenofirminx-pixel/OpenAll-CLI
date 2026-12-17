package core

import (
	"context"
	"fmt"
	"io"
	"sort"
	"strings"

	"github.com/openall/openall-cli/internal/config"
)

// Command is the extension point for built-in and future commands.
type Command interface {
	Name() string
	Summary() string
	Usage() string
	Run(context.Context, []string, *Environment) error
}

// Environment contains the dependencies commands need. It avoids global state
// and makes commands straightforward to test.
type Environment struct {
	In      io.Reader
	Out     io.Writer
	Err     io.Writer
	Config  config.Config
	Version string
	Commit  string
	Date    string
	Router  *Router
}

// Router dispatches top-level commands and nested command groups.
type Router struct {
	commands map[string]Command
}

func NewRouter() *Router {
	return &Router{commands: make(map[string]Command)}
}

func (r *Router) Register(command Command) error {
	if command == nil {
		return fmt.Errorf("cannot register a nil command")
	}
	name := strings.TrimSpace(command.Name())
	if name == "" || strings.ContainsAny(name, " \t\r\n") {
		return fmt.Errorf("invalid command name %q", command.Name())
	}
	if _, exists := r.commands[name]; exists {
		return fmt.Errorf("command %q is already registered", name)
	}
	r.commands[name] = command
	return nil
}

func (r *Router) Lookup(name string) (Command, bool) {
	command, ok := r.commands[name]
	return command, ok
}

func (r *Router) Names() []string {
	names := make([]string, 0, len(r.commands))
	for name := range r.commands {
		names = append(names, name)
	}
	sort.Strings(names)
	return names
}

func (r *Router) Help(w io.Writer) {
	fmt.Fprintln(w, "Usage: openall <command> [arguments]")
	fmt.Fprintln(w, "\nAvailable commands:")
	for _, name := range r.Names() {
		command := r.commands[name]
		fmt.Fprintf(w, "  %-12s %s\n", name, command.Summary())
	}
	fmt.Fprintln(w, "\nRun 'openall help <command>' for command details.")
}

func (r *Router) Dispatch(ctx context.Context, args []string, env *Environment) error {
	if len(args) == 0 {
		r.Help(env.Out)
		return nil
	}
	command, ok := r.Lookup(args[0])
	if !ok {
		return UsageError(fmt.Sprintf("unknown command %q; run 'openall help' to see available commands", args[0]))
	}
	return command.Run(ctx, args[1:], env)
}
