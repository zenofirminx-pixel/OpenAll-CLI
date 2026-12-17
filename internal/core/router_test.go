package core

import (
	"bytes"
	"context"
	"testing"

	"github.com/openall/openall-cli/internal/config"
)

type testCommand struct{}

func (testCommand) Name() string                                      { return "sample" }
func (testCommand) Summary() string                                   { return "sample command" }
func (testCommand) Usage() string                                     { return "openall sample" }
func (testCommand) Run(context.Context, []string, *Environment) error { return nil }

func TestRouterRegisterAndLookup(t *testing.T) {
	router := NewRouter()
	if err := router.Register(testCommand{}); err != nil {
		t.Fatal(err)
	}
	if _, ok := router.Lookup("sample"); !ok {
		t.Fatal("registered command not found")
	}
	if err := router.Register(testCommand{}); err == nil {
		t.Fatal("expected duplicate registration error")
	}
}

func TestAppNoArgumentsShowsHelp(t *testing.T) {
	var out bytes.Buffer
	app := NewApp("0.1.0", "test", "today", config.Default(), nil, &out, &bytes.Buffer{})
	if err := app.Register(testCommand{}); err != nil {
		t.Fatal(err)
	}
	if err := app.Run(context.Background(), nil); err != nil {
		t.Fatal(err)
	}
	if !bytes.Contains(out.Bytes(), []byte("Available commands")) {
		t.Fatalf("expected help output, got %q", out.String())
	}
}
