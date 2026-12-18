# CENT transactions

A payment records sender address, recipient address, amount in base units, account nonce, public key, and ECDSA signature. The signature covers a domain-separated digest of all fields except the signature itself. The sender address must be derived from the included public key, the nonce must be exactly the next account nonce, and the sender must have sufficient confirmed balance.

Transactions are queued in the local `mempool.dat` file and included after a miner constructs a block. Every block's coinbase must equal the scheduled subsidy for that height. Nodes replay every block and reject invalid signatures, incorrect nonces, insufficient balances, invalid coinbase rewards, and arithmetic overflow.

The current implementation has zero fees and a basic local mempool. It is not yet a fully decentralized production transaction network.
