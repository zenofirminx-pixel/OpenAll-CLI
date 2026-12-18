# CENT monetary policy (experimental testnet)

- Native asset: CENT (ticker CENT; address prefix `CNT1`).
- Base unit: 1 CENT = 100,000,000 base units.
- Initial subsidy: 100 CENT per block.
- Halving interval: 2,100,000 blocks.
- Subsidy at height `h`: `100 CENT >> floor(h / 2,100,000)` using integer base units.
- Genesis block has no allocation; there is no premine in this implementation.
- Block rewards are credited to the miner address in the coinbase transaction.
- Account transfers are signed with secp256k1 and use monotonically increasing account nonces.
- Current transaction fee: zero.
- Accounting ceiling: `MAX_MONEY = 2,000,000,000 CENT`.

The scheduled subsidy series is below the accounting ceiling. The supply shown by `cent status` is reconstructed by replaying the chain. This is a testnet policy and may change before any mainnet launch. CENT has no guaranteed or established market value.
