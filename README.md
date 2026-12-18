# CENT Network — native CENT coin (experimental testnet)

CENT Network is an independent C++20 blockchain prototype with a native account-based coin called **CENT**. It is not a token on another chain. The executable is `cent`; native currency symbol is `CENT`; addresses use the `CNT1` prefix.

> **Experimental testnet only. CENT currently has no established market value. Do not use it for real funds or expose node/RPC ports to the public internet. The implementation has not been independently audited.**

## Monetary rules

- 1 CENT = 100,000,000 base units.
- Initial block subsidy: 100 CENT.
- Subsidy halves every 2,100,000 blocks.
- No premine or genesis allocation.
- Rewards are issued only to the address named in a valid block's coinbase.
- The theoretical scheduled issuance is below the hard accounting ceiling `MAX_MONEY` (2,000,000,000 CENT).
- Transfers are signed with secp256k1 ECDSA; each account has a sequential nonce.
- Fees are currently zero; this is a testnet policy, not a finalized economic design.

## Build and test

Requires C++20, CMake 3.20+, OpenSSL development headers, and POSIX sockets.

```sh
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
```

## Start a local chain

```sh
export CENT_DATA_DIR="$PWD/.cent"
./build/cent init
```

Create an encrypted wallet. Choose a password of at least 12 characters and keep the wallet file and password safe:

```sh
./build/cent wallet create ./miner.wallet
./build/cent wallet address ./miner.wallet
```

Mine testnet blocks to that wallet:

```sh
./build/cent mine start 1 ./miner.wallet
./build/cent status
./build/cent wallet balance ./miner.wallet
```

The initial reward is 100 CENT. This is locally mined testnet issuance, not externally redeemable currency.

## Send CENT

```sh
./build/cent send ./miner.wallet CNT1_RECIPIENT_ADDRESS 12.50000000
./build/cent mine start 1 ./miner.wallet
./build/cent wallet balance ./miner.wallet
./build/cent balance CNT1_RECIPIENT_ADDRESS
```

Amounts are decimal CENT values with up to 8 fractional digits. Signed payments enter the local mempool and are confirmed when included in a mined block.

## Node and read-only RPC

```sh
./build/cent node start 8333
./build/cent rpc start 8332
```

RPC binds to loopback only. P2P currently implements a minimal chain snapshot synchronization protocol. It does not yet implement peer discovery, gossip, fork choice by cumulative work, reorgs, robust network framing, or production network hardening.

## Data layout

`$CENT_DATA_DIR/blocks.dat` stores the validated block sequence. `$CENT_DATA_DIR/mempool.dat` stores locally queued signed transfers. Wallet files are separately encrypted with AES-256-GCM and PBKDF2-HMAC-SHA256.

## Current limitations

This is a development/testnet milestone, not a production cryptocurrency launch. It has no audited consensus, difficulty retargeting, mature peer network, fee market, hardware-wallet support, seed phrase/recovery flow, or independent cryptographic review. Losing the wallet file or password can make funds inaccessible. Never use valuable funds.
