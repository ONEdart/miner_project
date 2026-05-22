#!/usr/bin/env bash
#!/usr/bin/env bash
# Usage: run.sh --server HOST:PORT --wallet FILE
ARGS=$(getopt -o h --long server:,wallet: -n 'run.sh' -- "$@")
eval set -- "$ARGS"

while true; do
  case "$1" in
    --server) SERVER="$2"; shift 2 ;;
    --wallet) WALLET="$2"; shift 2 ;;
    --) shift; break ;;
    *) echo "Unknown option"; exit 1 ;;
  esac
done

if [ -z "$SERVER" ] || [ -z "$WALLET" ]; then
  echo "Usage: $0 --server HOST:PORT --wallet FILE"
  exit 1
fi

exec bin/miner --server "$SERVER" --wallet "$WALLET"
