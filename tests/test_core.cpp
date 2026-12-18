#include "cent/blockchain/block.hpp"
#include "cent/blockchain/merkle.hpp"
#include "cent/consensus/economics.hpp"
#include "cent/cryptography/hash.hpp"
#include "cent/cryptography/secp256k1.hpp"
#include "cent/transactions/transaction.hpp"
#include <cassert>
#include <iostream>
using namespace cent;
int main(){
 assert(hex_encode(sha256({'a','b','c'}))=="ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad");
 assert(hash256_hex("")=="5df6e0e2761359d30a8275058e299fcc0381534545f55cf43e41983f5d4c9456");
 assert(block_subsidy(0)==100*COIN);
 assert(block_subsidy(HALVING_INTERVAL)==50*COIN);
 assert(block_subsidy(2*HALVING_INTERVAL)==25*COIN);
 assert(block_subsidy(63*HALVING_INTERVAL)==0);
 assert(MAX_MONEY==200000000000000000LL);
 auto a=hash256_hex("a"), b=hash256_hex("b");
 assert(merkle_root({a})==a);
 assert(merkle_root({a,b})==hash256_hex(a+b));
 Block x; x.header.height=0; x.header.previous_hash=std::string(64,'0'); x.header.timestamp=1; x.header.pow_bits=8;
 x.transactions={"genesis test"}; x.header.merkle_root=merkle_root({hash256_hex(x.transactions[0])});
 mine_block(x.header); std::string error;
 assert(check_proof_of_work(x.header));
 assert(validate_block_structure(x,error));
 x.header.merkle_root=std::string(64,'0');
 assert(!validate_block_structure(x,error));

 auto keys=generate_keypair();
 auto addr=address_from_public_key(keys.public_key_hex);
 assert(addr.rfind("CNT1",0)==0);
 UtxoSet coins; coins.emplace(OutPoint{std::string(64,'a'),0},Coin{5*COIN,addr});
 Transaction tx; tx.inputs.push_back(TxInput{OutPoint{std::string(64,'a'),0},"",""});
 tx.outputs.push_back(TxOutput{4*COIN,"CNT1"+std::string(40,'b')});
 assert(sign_transaction_input(tx,0,keys.private_key_hex));
 Amount fee=0; std::string txerr;
 assert(validate_transaction(tx,coins,fee,txerr)); assert(fee==COIN);
 assert(apply_transaction(tx,coins,txerr)); assert(coins.size()==1);
 assert(!validate_transaction(tx,coins,fee,txerr));
 std::cout<<"All core tests passed\n";
}
