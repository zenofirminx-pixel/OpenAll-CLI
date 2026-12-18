#pragma once
#include "cent/core/types.hpp"
#include <compare>
#include <map>
#include <string>
#include <vector>
namespace cent {
struct OutPoint { std::string txid; std::uint32_t index{}; auto operator<=>(const OutPoint&) const = default; };
struct TxInput { OutPoint previous; std::string public_key_hex; std::string signature_hex; };
struct TxOutput { Amount amount{}; std::string address; };
struct Transaction { std::uint32_t version{1}; std::vector<TxInput> inputs; std::vector<TxOutput> outputs; };
struct Coin { Amount amount{}; std::string address; };
using UtxoSet = std::map<OutPoint,Coin>;
std::string transaction_signing_hash(const Transaction& tx);
std::string transaction_id(const Transaction& tx);
bool sign_transaction_input(Transaction& tx, std::size_t input_index, const std::string& private_key_hex);
bool validate_transaction(const Transaction& tx, const UtxoSet& utxos, Amount& fee, std::string& error);
bool apply_transaction(const Transaction& tx, UtxoSet& utxos, std::string& error);
}
