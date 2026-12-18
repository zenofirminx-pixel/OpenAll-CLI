#pragma once
#include "cent/storage/chain_store.hpp"
namespace cent { bool p2p_serve(ChainStore&,unsigned short,std::string&); bool p2p_sync(ChainStore&,const std::string&,unsigned short,std::string&); }
