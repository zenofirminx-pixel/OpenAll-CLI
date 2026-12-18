# Network, wallet, RPC and explorer milestone

- P2P TCP test protocol: `cent node start [port]`; peers request a chain snapshot with `CENT/1 GETCHAIN`. `cent sync host [port]` checks each block's structure/PoW and contiguous linkage before append.
- Encrypted wallet creation: `cent wallet create <file>`. Uses OpenSSL secure random salt/nonce, PBKDF2-HMAC-SHA256 (250,000 iterations), AES-256-GCM and owner-only file permissions. Password input echo is not suppressed.
- Read-only HTTP JSON API: `cent rpc start [port]`, bound to loopback only. Endpoints `/api/status` and `/api/blocks`.
- Static explorer: `explorer/index.html`.

Important incomplete items: this P2P milestone is a basic chain-snapshot protocol, not production gossip/peer discovery/encrypted transport; no cumulative-work fork choice or reorg; RPC is not full JSON-RPC 2.0 and has no tx submission; explorer is read-only; wallet creation is encrypted but spend/unlock/import/restore CLI and UTXO integration are not complete. Do not expose services to the public internet or use real funds.
