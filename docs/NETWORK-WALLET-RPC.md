# Network, wallet, RPC and explorer

- P2P TCP snapshot protocol: `cent node start [port]`; peers request a chain snapshot with `CENT/1 GETCHAIN`. Sync checks block structure, proof of work, contiguous linkage, and CENT ledger rules before appending each new block.
- Encrypted wallet creation: `cent wallet create <file>`. Uses OpenSSL secure random salt/nonce, PBKDF2-HMAC-SHA256 (250,000 iterations), AES-256-GCM and owner-only file permissions.
- Wallet unlock commands: `cent wallet address <file>` and `cent wallet balance <file>`.
- Signed transfers: `cent send <wallet-file> <CNT1-recipient> <amount-CENT>`. Transactions enter a local mempool and are confirmed when mined.
- Mining: `cent mine start [count] <wallet-file>`. The wallet address receives the scheduled native CENT block subsidy.
- Read-only HTTP API: `cent rpc start [port]`, bound to loopback only. Endpoints include `/api/status`, `/api/blocks`, and `/api/address/<CNT1-address>`.
- Static explorer: `explorer/index.html`.

Important limitations: this is an experimental testnet, not a production cryptocurrency. P2P is a basic chain-snapshot protocol, not production gossip/peer discovery/encrypted transport; no cumulative-work fork choice or reorg. RPC is not full JSON-RPC 2.0. Password input is currently visible in the terminal. There is no seed phrase/recovery flow, hardware wallet, audit, or production hardening. Do not expose services to the public internet or use real funds.
