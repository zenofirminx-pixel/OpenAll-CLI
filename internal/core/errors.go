package core

import (
	"errors"
	"fmt"
)

// AppError carries a stable process exit code and a user-facing message.
type AppError struct {
	Code    int
	Message string
	Cause   error
}

func (e *AppError) Error() string {
	if e.Cause == nil {
		return e.Message
	}
	return fmt.Sprintf("%s: %v", e.Message, e.Cause)
}

func (e *AppError) Unwrap() error { return e.Cause }

// ExitCode returns an AppError's exit code, or 1 for unexpected errors.
func ExitCode(err error) int {
	var appErr *AppError
	if errors.As(err, &appErr) && appErr.Code > 0 {
		return appErr.Code
	}
	return 1
}

func UsageError(message string) error {
	return &AppError{Code: 2, Message: message}
}
