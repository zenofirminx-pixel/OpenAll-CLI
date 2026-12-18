# CENT Network — C++20 v0.1.0

Independent blockchain research/testnet implementation. Executable and project name: `cent` / CENT. Currency ticker CNT. Not Bitcoin-compatible and not mainnet-ready.

## Build
Dependencies: C++20 compiler, CMake 3.20+, OpenSSL development package, POSIX sockets (Linux/Android Termux).
```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Commands
```sh
export CENT_DATA_DIR=./node-a
./build/cent init
./build/cent status
./build/cent mine start 2
./build/cent node start 8333
```
On another terminal/data directory: `CENT_DATA_DIR=./node-b ./build/cent init`, then `CENT_DATA_DIR=./node-b ./build/cent sync 127.0.0.1 8333`.
Start local read-only API: `./build/cent rpc start 8332`. Open `explorer/index.html`.
Create encrypted key file: `./build/cent wallet create ./wallet.cent` (password 12+ chars).

## Implemented in this milestone
PoW block chain storage, SHA-256/double-SHA256, Merkle root, secp256k1 ECDSA library, in-memory UTXO validation library, TCP chain snapshot P2P and contiguous-extension sync, AES-256-GCM encrypted wallet creation, loopback HTTP JSON read-only API, static explorer.

## Critical limitations
P2P is a minimal snapshot protocol: no peer discovery, gossip, peer scoring, encrypted transport, cumulative-work fork selection, or reorgs. Wallet creation is encrypted, but spend/unlock/import/recovery CLI and UTXO persistence/consensus integration are not finished. RPC is a small read-only HTTP JSON API, not full JSON-RPC 2.0; no transaction submission or address indexes. Explorer is read-only. Block validation still does not execute transaction UTXO state or enforce spendable coinbase rewards. Difficulty adjustment and production consensus hardening are incomplete. No independent audit. Do not use for real funds or expose the test services publicly.
