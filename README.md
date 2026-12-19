# libishstub

This library provides a workaround to run certain programs in [iSH](https://github.com/ish-app/ish).
It implements some missing syscalls as stubs, i.e. calls that do nothing, to prevent
programs from crashing with `Bad system call`.
The syscalls return -1 indicating failure, so the program will hopefully recognise
that the syscall is bogus. The stubbed syscalls are mostly esoteric enough that they
shouldn't break the program's execution.

## Why?

Because iSH doesn't include these stubbed syscalls yet. If you're tired of using this
library, contribute to [iSH](https://github.com/ish-app/ish) and stub (or implement, if
you're feeling ambitious) the syscalls there.

## Usage

Ensure you have `make` and `gcc`:
```
$ apk add build-base
```

Get the source, compile, and install with
```
$ git clone https://github.com/tjcaul/libishstub.git
$ cd libishstub
$ make
$ make install
```

If any program reports `Bad system call` and exits, use this library with
```
$ ishstub <command>
```

Alternatively, if you face issues with `ishstub`, you can use
the library directly:
```
$ LD_PRELOAD=/usr/local/lib/libishstub.so <command>
```

You'll probably want to alias the program to do that automatically, for example by
adding the following to a shell startup script like `.profile`:

```
alias <program>='ishstub <program>'
```

To log syscalls intercepted by the library, use it
in debug mode:
```
$ ishstub -d <command>
```
or
```
$ LD_PRELOAD=/usr/local/lib/libishstub.debug.so <command>
```


To uninstall the library, run
```
$ make uninstall
```

## Status

Unless the program relies heavily on the stubbed syscalls, its speed shouldn't be
affected much. Any slowness is probably due to iSH's nature as an emulator.

| Application | Syscalls needed | Works with libishstub |
|---|---|:-:|
| ffmpeg | 275 | Yes |
| sftp | 215, 216 | Yes |
| w3m | 215, 216 | Yes |
| nethack | 215, 216 | Yes |
| gdb | 215, 216 | Yes |

## Not working?

If you see `Bad system call` on any command at all,
try running it with `ishstub <command>` as described above.
If you still see `Bad system call`, please open an issue on
this repository or send an email to `tyson AT tjcaul DOT ca`.

Please include the exact command that's causing the issue.

Please also include the output of the following commands,
where `<program>` is the name of the program you're having
issues with *without* the arguments and `<command>` is the whole
command *with* arguments:
```
$ dmesg | grep '<program>'
$ cat /proc/ish/version
$ apk query --match owner $(which <program>)
$ ishstub -d <command>
```
