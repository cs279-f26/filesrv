# filesrv

Serves the public document set to the shop-floor kiosks. The kiosk opens a
socket (through `socat`, or `inetd`) and sends one command per line;
`filesrv` answers with the document, so the kiosks hold no files of their own.

```
$ ./filesrv --root data
filesrv ready
LIST
OK index.txt
OK manuals/lathe.txt
FETCH manuals/lathe.txt
OK 142 bytes
Lathe B-20, daily checks
...
.
QUIT
OK bye
```

## Commands

| Command | Effect |
|---|---|
| `LIST` | the documents under the root, one per line |
| `FETCH <path>` | sends a document: `OK <n> bytes`, the content, then a lone `.` |
| `QUIT` | ends the session |

The path is taken relative to the root. It is canonicalized before use, and
a path that resolves outside the root is refused, so the kiosks cannot reach
anything but the document set. Documents must be regular files under 1 MiB.

Our deployment keeps the public set in `data/` and the unpublished drafts in
`data-private/`, side by side, and points `--root` at `data`.

## Building

`make` builds `./filesrv`; `make test` runs the tests against `data/`.
