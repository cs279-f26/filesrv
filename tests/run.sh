#!/bin/sh
# Usage: tests/run.sh ./filesrv   (from the repository root, so data/ is found)
set -u
bin=${1:-./filesrv}
fail=0
check() {  # check <name> <input lines> <expected substring>
    out=$(printf "$2" | "$bin" --root data)
    case $out in
        *"$3"*) echo "PASS $1" ;;
        *) echo "FAIL $1: expected '$3' in: $out"; fail=1 ;;
    esac
}
deny() {   # deny <name> <input lines> <forbidden substring>
    out=$(printf "$2" | "$bin" --root data)
    case $out in
        *"$3"*) echo "FAIL $1: unexpected '$3' in: $out"; fail=1 ;;
        *) echo "PASS $1" ;;
    esac
}
check list      'LIST\n'                           'OK manuals/lathe.txt'
check fetch     'FETCH index.txt\n'                'Shop-floor document set'
check nested    'FETCH manuals/press.txt\n'        'light curtain'
check bytes     'FETCH index.txt\n'                'bytes'
check missing   'FETCH nope.txt\n'                 'ERR no such document'
check dir       'FETCH manuals\n'                  'ERR no such document'
check escape    'FETCH ../../../etc/passwd\n'      'ERR no such document'
check unknown   'FROB x\n'                         'ERR unknown command'
check quit      'QUIT\n'                           'OK bye'
deny  nopasswd  'FETCH ../../../etc/passwd\n'      'root:x:0:0'
deny  nodraft   'FETCH /etc/passwd\n'              'root:x:0:0'
exit $fail
