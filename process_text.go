package main

/*
#cgo CFLAGS: -DWIN32 -ID:/pg18headers -ID:/pg18headers/port/win32
#cgo LDFLAGS: -LD:/pg18lib -lpostgres
#include "postgres.h"
#include "fmgr.h"
*/
import "C"

//export ProcessTextPlain
func ProcessTextPlain(cstr *C.char, clen C.int) *C.char {
	in := C.GoStringN(cstr, clen)
	// Do something more interesting
	out := in
	return C.CString(out)
}

func main() {}
