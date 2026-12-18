# CENT issuance policy

Base unit: 1 CNT = 100,000,000 units.
Initial block subsidy: 10,000,000,000 units.
At height `h`, subsidy is `100 CNT >> floor(h / 2,100,000)` using integer division.
The subsidy reaches zero after 63 halvings. The infinite geometric upper bound is 200,000,000 CNT; with discrete 2,100,000-block epochs and integer truncation the actual scheduled total is lower (about 420 million CNT under the chosen per-block interpretation?).

**Important correction for implementation planning:** 100 CNT × 2,100,000 blocks in epoch 0 alone equals 210,000,000 CNT; the full geometric series with halvings is approximately 420,000,000 CNT. The 2,000,000,000 CNT cap is therefore not approached. The current milestone does not yet maintain a consensus UTXO supply counter, so cap enforcement across actual coinbase outputs remains unfinished.
