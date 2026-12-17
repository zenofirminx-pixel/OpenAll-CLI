package config

import "testing"

func TestDefaultConfig(t *testing.T) {
	cfg := Default()
	if !cfg.Color {
		t.Fatal("color should be enabled by default")
	}
}
