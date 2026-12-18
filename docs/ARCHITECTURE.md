# Architecture and implementation boundaries

- `cryptography/hash`: OpenSSL EVP digest wrapper.
- `blockchain/merkle`: deterministic binary Merkle reduction over 32-byte hexadecimal transaction IDs; duplicates the final leaf for odd levels.
- `blockchain/block`: deterministic header encoding, double-SHA-256 identifier, proof-of-work and structural validation.
- `consensus/economics`: integer-only subsidy schedule.
- `storage/chain_store`: append-only local text database with load-time proof-of-work and parent-link validation.
- `main`: thin CLI.

## Genesis
The genesis transaction text is fixed in `src/main.cpp`; timestamp is fixed; nonce is mined once from those fields and the network's bootstrap target. The network magic is `0x434E5431` (`CNT1`).

## Why this is not a full node
A secure cryptocurrency requires much more than hashing blocks. Transaction authorization, UTXO state transitions, peer protocol framing, DoS limits, chain selection, persistent indexes, wallet encryption and extensive adversarial testing are not present in 0.1.0. These are subsequent milestones, not hidden behind stub APIs.
